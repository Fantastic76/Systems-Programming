// Event handlers and helpers of the main window. Compiled with /clr; the student engine itself
// (src/*.cpp) is native C++ and is reached only through Engine.h.
#include "MainForm.h"
#include "FileCrypto.h"
#include "GenerateForm.h"
#include "KeyForm.h"

#include "Engine.h"

#include <ostream>
#include <streambuf>
#include <string>
#include <vcclr.h>

using namespace System;
using namespace System::ComponentModel;
using namespace System::IO;
using namespace System::Security::Cryptography;
using namespace System::Text;
using namespace System::Windows::Forms;

namespace SD1Gui {

	// Texts used by several menu commands.
	private ref class UiText abstract sealed
	{
	public:
		literal String^ Caption = L"SD1";
		literal String^ StudentFilter =
			L"Student files (*.txt;*.enc)|*.txt;*.enc|Text files (*.txt)|*.txt|Encrypted student files (*.enc)|*.enc|All files (*.*)|*.*";
		literal String^ TextFilter = L"Text files (*.txt)|*.txt|All files (*.*)|*.*";
		literal String^ EncryptedFilter = L"Encrypted student files (*.enc)|*.enc|All files (*.*)|*.*";
	};

	namespace {

		const int PreviewLines = 1000;                          // lines shown per file in the Input and Results tabs
		const int PreviewChars = 2000000;                       // safety limit for files without line breaks
		const long long LargeFileBytes = 100LL * 1024 * 1024;   // ask before benchmarking bigger files
		const long long SlowEraseBytes = 4LL * 1024 * 1024;     // ~70 000 students: one-by-one erase gets slow

		std::wstring ToWide(String^ text)
		{
			if (String::IsNullOrEmpty(text)) return std::wstring();
			pin_ptr<const wchar_t> chars = PtrToStringChars(text);
			return std::wstring(chars, static_cast<std::size_t>(text->Length));
		}

		String^ FromUtf8(const std::string& text)
		{
			if (text.empty()) return String::Empty;
			array<Byte>^ bytes = gcnew array<Byte>(static_cast<int>(text.size()));
			System::Runtime::InteropServices::Marshal::Copy(IntPtr(const_cast<char*>(text.data())), bytes, 0, bytes->Length);
			return Encoding::UTF8->GetString(bytes);
		}

		// std::streambuf that forwards everything the native engine writes to its log stream
		// to the Report tab, one line at a time. It is used on the background thread.
		class FormLogBuf : public std::streambuf
		{
		public:
			explicit FormLogBuf(MainForm^ target) : form(target) {}
			~FormLogBuf() { Forward(); }

		protected:
			int_type overflow(int_type ch) override
			{
				if (!traits_type::eq_int_type(ch, traits_type::eof()))
				{
					pending.push_back(traits_type::to_char_type(ch));
					if (traits_type::to_char_type(ch) == '\n') ForwardLines();
				}
				return traits_type::not_eof(ch);
			}

			std::streamsize xsputn(const char* text, std::streamsize count) override
			{
				pending.append(text, static_cast<std::size_t>(count));
				ForwardLines();
				return count;
			}

			int sync() override             // std::flush: send everything, even an unfinished line
			{
				Forward();
				return 0;
			}

		private:
			// Sends the complete lines and keeps an unfinished last line for later.
			void ForwardLines()
			{
				std::size_t end = pending.rfind('\n');
				if (end == std::string::npos) return;
				String^ text = FromUtf8(pending.substr(0, end + 1));
				pending.erase(0, end + 1);
				form->PostLog(text);
			}

			void Forward()
			{
				if (pending.empty()) return;
				String^ text = FromUtf8(pending);
				pending.clear();
				form->PostLog(text);
			}

			gcroot<MainForm^> form;
			std::string pending;
		};
	}

	// ---------------------------------------------------------------------------------------
	// Setup and state
	// ---------------------------------------------------------------------------------------

	void MainForm::FinishSetup()
	{
		try
		{
			this->Icon = System::Drawing::Icon::ExtractAssociatedIcon(Application::ExecutablePath);
		}
		catch (Exception^)
		{
			// keep the default window icon
		}

		containerBox->SelectedIndex = 0;
		strategyBox->SelectedIndex = 0;
		implBox->SelectedIndex = 0;
		gradeBox->SelectedIndex = 0;
		sortBox->SelectedIndex = 0;

		StringBuilder^ help = gcnew StringBuilder();
		help->AppendLine(L"Open a student file with File > Open student file... (Ctrl+O) or drag a file into this window.");
		help->AppendLine(L"No file yet? Create one with File > Generate test file... (Ctrl+G).");
		help->AppendLine();
		help->AppendLine(L"File format: a header line, then one student per line:");
		help->AppendLine(L"    Name Surname hw1 hw2 ... hw15 exam        (all scores 0-10)");
		help->AppendLine();
		help->AppendLine(L"Then choose the settings above and press Process (F5) or Benchmark (F6).");
		help->AppendLine(L"Encrypted student files (*.enc) are decrypted with the key from the Key menu.");
		inputTextBox->Text = help->ToString();

		UpdateUi();
	}

	// Enables the commands that make sense now and shows the current paths and key state.
	void MainForm::UpdateUi()
	{
		bool busy = worker->IsBusy;
		bool hasInput = !String::IsNullOrEmpty(inputPath);
		bool canRun = !busy && hasInput;

		openMenuItem->Enabled = !busy;
		browseInputButton->Enabled = !busy;
		chooseResultMenuItem->Enabled = canRun;
		browseResultButton->Enabled = canRun;
		generateMenuItem->Enabled = !busy;
		processMenuItem->Enabled = canRun;
		processButton->Enabled = canRun;
		benchmarkMenuItem->Enabled = canRun;
		benchmarkButton->Enabled = canRun;
		enterKeyMenuItem->Enabled = !busy;
		clearKeyMenuItem->Enabled = !busy && key != nullptr;
		encryptMenuItem->Enabled = !busy;
		decryptMenuItem->Enabled = !busy;
		containerBox->Enabled = !busy;
		strategyBox->Enabled = !busy;
		implBox->Enabled = !busy;
		gradeBox->Enabled = !busy;
		sortBox->Enabled = !busy;

		if (hasInput)
		{
			inputPathBox->Text = inputDisplayPath;
			resultPathBox->Text = String::Format(L"{0}     (writes {1} and {2})", resultPath,
				Path::GetFileName(PassedPath()), Path::GetFileName(FailedPath()));
		}
		else
		{
			inputPathBox->Text = String::Empty;
			resultPathBox->Text = String::Empty;
		}

		if (key != nullptr)
			keyStatusLabel->Text = L"Key: set";
		else
			keyStatusLabel->Text = L"Key: not set";

		progressBar->Visible = busy;
		this->UseWaitCursor = busy;
	}

	void MainForm::PostLog(String^ text)
	{
		try
		{
			if (this->IsDisposed || !this->IsHandleCreated) return;
			if (this->InvokeRequired)
				this->BeginInvoke(gcnew Action<String^>(this, &MainForm::AppendLog), gcnew cli::array<Object^>(1) { text });
			else
				AppendLog(text);
		}
		catch (InvalidOperationException^)
		{
			// the window is being closed
		}
	}

	void MainForm::AppendLog(String^ text)
	{
		// the engine writes "\n"; a Windows TextBox needs "\r\n"
		reportTextBox->AppendText(text->Replace(L"\r\n", L"\n")->Replace(L"\n", L"\r\n"));
	}

	// ---------------------------------------------------------------------------------------
	// Input and result files
	// ---------------------------------------------------------------------------------------

	System::Void MainForm::openMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
	{
		OpenInputInteractive();
	}

	void MainForm::OpenInputInteractive()
	{
		if (worker->IsBusy) return;

		openFileDialog->Title = L"Open student file";
		openFileDialog->Filter = UiText::StudentFilter;
		openFileDialog->FilterIndex = 1;
		openFileDialog->FileName = String::Empty;
		if (openFileDialog->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;

		OpenInput(openFileDialog->FileName);
	}

	// Opens a student file. An encrypted file is first decrypted (with the key) into a temporary file.
	void MainForm::OpenInput(String^ path)
	{
		if (worker->IsBusy) return;

		bool encrypted = false;
		try
		{
			encrypted = FileCrypto::IsEncrypted(path);
		}
		catch (Exception^ ex)
		{
			ShowError(String::Format(L"Could not open {0}{1}{1}{2}", path, Environment::NewLine, ex->Message));
			return;
		}

		if (!encrypted)
		{
			SetInput(path, path, false);
			return;
		}

		if (!EnsureKey(false)) return;

		Job^ job = gcnew Job(JobKind::OpenEncrypted);
		job->InPath = path;
		job->Key = key;
		try
		{
			job->OutPath = Path::GetTempFileName();
		}
		catch (Exception^ ex)
		{
			ShowError(L"Could not create a temporary file for the decrypted data: " + ex->Message);
			return;
		}
		StartJob(job, String::Format(L"Decrypting {0}...", Path::GetFileName(path)));
	}

	// Makes 'enginePath' the input file; 'displayPath' is the file name shown to the user.
	void MainForm::SetInput(String^ enginePath, String^ displayPath, bool isTemporary)
	{
		String^ preview;
		try
		{
			preview = ReadPreview(enginePath, displayPath, PreviewLines);
		}
		catch (Exception^ ex)
		{
			if (isTemporary) TryDelete(enginePath);
			ShowError(String::Format(L"Could not read {0}{1}{1}{2}", displayPath, Environment::NewLine, ex->Message));
			return;
		}

		String^ oldTemp = tempInputPath;
		tempInputPath = isTemporary ? enginePath : nullptr;
		if (oldTemp != nullptr && !SameFile(oldTemp, enginePath)) TryDelete(oldTemp);

		inputPath = enginePath;
		inputDisplayPath = displayPath;
		resultPath = Path::Combine(Path::GetDirectoryName(displayPath),
			Path::GetFileNameWithoutExtension(displayPath) + L"_result.txt");

		inputTextBox->Text = preview;
		resultsTextBox->Clear();
		tabControl->SelectedTab = inputTab;

		String^ how = String::Empty;
		if (isTemporary) how = L", decrypted with the key";
		statusLabel->Text = String::Format(L"Opened {0} ({1}{2}).", Path::GetFileName(displayPath),
			FormatSize(FileSize(enginePath)), how);
		UpdateUi();
	}

	System::Void MainForm::chooseResultMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (worker->IsBusy || String::IsNullOrEmpty(inputPath)) return;

		saveFileDialog->Title = L"Choose the result file (<name>_passed and <name>_failed are written next to it)";
		saveFileDialog->Filter = UiText::TextFilter;
		saveFileDialog->FilterIndex = 1;
		saveFileDialog->DefaultExt = L"txt";
		saveFileDialog->OverwritePrompt = false;
		saveFileDialog->InitialDirectory = Path::GetDirectoryName(resultPath);
		saveFileDialog->FileName = Path::GetFileName(resultPath);
		if (saveFileDialog->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;

		resultPath = saveFileDialog->FileName;
		statusLabel->Text = String::Format(L"Results will be written to {0} and {1}.",
			Path::GetFileName(PassedPath()), Path::GetFileName(FailedPath()));
		UpdateUi();
	}

	// <folder>\<result name><suffix><extension>
	String^ MainForm::ResultFileName(String^ suffix)
	{
		String^ extension = Path::GetExtension(resultPath);
		if (String::IsNullOrEmpty(extension)) extension = L".txt";
		return Path::Combine(Path::GetDirectoryName(resultPath),
			Path::GetFileNameWithoutExtension(resultPath) + suffix + extension);
	}

	String^ MainForm::PassedPath() { return ResultFileName(L"_passed"); }
	String^ MainForm::FailedPath() { return ResultFileName(L"_failed"); }

	// Saves the text of the selected tab (input data, results or report).
	System::Void MainForm::saveMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
	{
		TextBox^ box = CurrentTextBox();
		String^ tabName = tabControl->SelectedTab->Text;
		if (box->TextLength == 0)
		{
			MessageBox::Show(this, String::Format(L"The \"{0}\" tab is empty, there is nothing to save yet.", tabName),
				UiText::Caption, MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}

		String^ name = L"input_data.txt";
		if (box == resultsTextBox) name = L"results.txt";
		else if (box == reportTextBox) name = L"report.txt";

		saveFileDialog->Title = String::Format(L"Save the \"{0}\" tab as", tabName);
		saveFileDialog->Filter = UiText::TextFilter;
		saveFileDialog->FilterIndex = 1;
		saveFileDialog->DefaultExt = L"txt";
		saveFileDialog->OverwritePrompt = true;
		saveFileDialog->InitialDirectory = String::IsNullOrEmpty(inputDisplayPath)
			? String::Empty : Path::GetDirectoryName(inputDisplayPath);
		saveFileDialog->FileName = name;
		if (saveFileDialog->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;

		try
		{
			File::WriteAllText(saveFileDialog->FileName, box->Text, gcnew UTF8Encoding(false));
			statusLabel->Text = L"Saved " + saveFileDialog->FileName;
		}
		catch (Exception^ ex)
		{
			ShowError(L"Could not save the file: " + ex->Message);
		}
	}

	System::Void MainForm::generateMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (worker->IsBusy) return;

		long long count = 0;
		GenerateForm^ form = gcnew GenerateForm();
		try
		{
			if (form->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;
			count = form->Count;
		}
		finally
		{
			delete form;
		}

		saveFileDialog->Title = L"Save the generated student file as";
		saveFileDialog->Filter = UiText::TextFilter;
		saveFileDialog->FilterIndex = 1;
		saveFileDialog->DefaultExt = L"txt";
		saveFileDialog->OverwritePrompt = true;
		saveFileDialog->InitialDirectory = String::IsNullOrEmpty(inputDisplayPath)
			? String::Empty : Path::GetDirectoryName(inputDisplayPath);
		saveFileDialog->FileName = String::Format(L"students_{0}.txt", count);
		if (saveFileDialog->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;

		Job^ job = gcnew Job(JobKind::Generate);
		job->OutPath = saveFileDialog->FileName;
		job->Count = count;
		tabControl->SelectedTab = reportTab;
		StartJob(job, String::Format(L"Generating {0:N0} students...", count));
	}

	System::Void MainForm::exitMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
	{
		this->Close();
	}

	// ---------------------------------------------------------------------------------------
	// Processing and benchmark (run on the background thread)
	// ---------------------------------------------------------------------------------------

	System::Void MainForm::processMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
	{
		StartProcess();
	}

	System::Void MainForm::benchmarkMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
	{
		StartBenchmark();
	}

	void MainForm::StartProcess()
	{
		if (worker->IsBusy || String::IsNullOrEmpty(inputPath)) return;

		Job^ job = gcnew Job(JobKind::Process);
		job->InPath = inputPath;
		job->OutPath = PassedPath();
		job->OutPath2 = FailedPath();
		job->ContainerChoice = containerBox->SelectedIndex + 1;
		job->StrategyChoice = strategyBox->SelectedIndex + 1;
		job->ImplChoice = implBox->SelectedIndex + 1;
		job->GradeChoice = gradeBox->SelectedIndex + 1;
		job->SortChoice = sortBox->SelectedIndex + 1;

		if (SameFile(job->OutPath, inputDisplayPath) || SameFile(job->OutPath2, inputDisplayPath))
		{
			ShowError(L"The result files would overwrite the input file. Choose another result file (File > Choose result file...).");
			return;
		}

		bool slowErase = job->StrategyChoice == 2 && job->ImplChoice == 1 && job->ContainerChoice != 2;
		if (slowErase && FileSize(inputPath) > SlowEraseBytes &&
			!Confirm(L"Strategy 2 with manual loops erases the failed students one by one. With vector or deque "
				L"every erase moves the rest of the container, so on a file this large it can run for minutes or "
				L"even hours, and it cannot be stopped.\r\n\r\nRun it anyway?"))
			return;

		tabControl->SelectedTab = reportTab;
		StartJob(job, String::Format(L"Processing {0}...", Path::GetFileName(inputDisplayPath)));
	}

	void MainForm::StartBenchmark()
	{
		if (worker->IsBusy || String::IsNullOrEmpty(inputPath)) return;

		long long size = FileSize(inputPath);
		if (size > LargeFileBytes &&
			!Confirm(String::Format(L"{0} is {1}. The benchmark loads it into a vector, a list and a deque and copies "
				L"the students while dividing them, so it needs several GB of memory and takes a while.{2}{2}"
				L"Run the benchmark anyway?", Path::GetFileName(inputDisplayPath), FormatSize(size), Environment::NewLine)))
			return;

		Job^ job = gcnew Job(JobKind::Benchmark);
		job->InPath = inputPath;
		job->GradeChoice = gradeBox->SelectedIndex + 1;
		job->SortChoice = sortBox->SelectedIndex + 1;
		tabControl->SelectedTab = reportTab;
		StartJob(job, String::Format(L"Benchmarking {0}...", Path::GetFileName(inputDisplayPath)));
	}

	void MainForm::StartJob(Job^ job, String^ status)
	{
		if (worker->IsBusy) return;
		currentJob = job;
		statusLabel->Text = status;
		worker->RunWorkerAsync(job);
		UpdateUi();
	}

	// Background thread.
	System::Void MainForm::worker_DoWork(System::Object^ sender, System::ComponentModel::DoWorkEventArgs^ e)
	{
		Job^ job = safe_cast<Job^>(e->Argument);
		System::Diagnostics::Stopwatch^ watch = System::Diagnostics::Stopwatch::StartNew();

		switch (job->Kind)
		{
		case JobKind::Encrypt:
			FileCrypto::Encrypt(job->InPath, job->OutPath, job->Key);
			break;
		case JobKind::Decrypt:
		case JobKind::OpenEncrypted:
			FileCrypto::Decrypt(job->InPath, job->OutPath, job->Key);
			break;
		default:
			RunEngineJob(job);
			break;
		}

		job->Seconds = watch->Elapsed.TotalSeconds;
		e->Result = job;
	}

	// Background thread: calls the native C++ engine; its log goes to the Report tab line by line.
	void MainForm::RunEngineJob(Job^ job)
	{
		FormLogBuf buffer(this);
		std::ostream out(&buffer);
		std::string error;

		switch (job->Kind)
		{
		case JobKind::Process:
		{
			sd1::Options options;
			options.container = job->ContainerChoice;
			options.strategy = job->StrategyChoice;
			options.impl = job->ImplChoice;
			options.method = job->GradeChoice;
			options.sortOrder = job->SortChoice;
			sd1::Summary summary;
			error = sd1::process(ToWide(job->InPath), ToWide(job->OutPath), ToWide(job->OutPath2), options, out, summary);
			job->Total = static_cast<long long>(summary.total);
			job->Passed = static_cast<long long>(summary.passed);
			job->Failed = static_cast<long long>(summary.failed);
			break;
		}
		case JobKind::Benchmark:
			error = sd1::benchmark(ToWide(job->InPath), job->GradeChoice, job->SortChoice, out);
			break;
		case JobKind::Generate:
			error = sd1::generate(ToWide(job->OutPath), static_cast<std::size_t>(job->Count), out);
			break;
		default:
			break;
		}

		out.flush();
		if (!error.empty())
			job->Error = FromUtf8(error);
	}

	// Window thread, after a background job has finished.
	System::Void MainForm::worker_RunWorkerCompleted(System::Object^ sender, System::ComponentModel::RunWorkerCompletedEventArgs^ e)
	{
		Job^ job = currentJob;
		currentJob = nullptr;
		UpdateUi();
		if (job == nullptr) return;

		String^ error = nullptr;
		if (e->Error != nullptr) error = e->Error->Message;
		else if (job->Error != nullptr) error = job->Error;

		if (error != nullptr)
		{
			if (job->Kind == JobKind::OpenEncrypted) TryDelete(job->OutPath);
			if (dynamic_cast<CryptographicException^>(e->Error) != nullptr)
			{
				key = nullptr;      // most likely a wrong key: ask for it again next time
				UpdateUi();
			}
			AppendLog(String::Format(L"Error: {0}{1}", error, Environment::NewLine));
			statusLabel->Text = L"Failed: " + error;
			ShowError(error);
			return;
		}

		String^ nl = Environment::NewLine;
		switch (job->Kind)
		{
		case JobKind::Process:
			ShowResults(job);
			tabControl->SelectedTab = resultsTab;
			statusLabel->Text = String::Format(L"Done in {0:0.00} s: {1:N0} students, {2:N0} passed, {3:N0} failed.",
				job->Seconds, job->Total, job->Passed, job->Failed);
			break;

		case JobKind::Benchmark:
			statusLabel->Text = String::Format(L"Benchmark finished in {0:0.0} s.", job->Seconds);
			break;

		case JobKind::Generate:
			SetInput(job->OutPath, job->OutPath, false);
			statusLabel->Text = String::Format(L"Generated {0:N0} students in {1:0.00} s: {2}", job->Count, job->Seconds, job->OutPath);
			break;

		case JobKind::Encrypt:
			AppendLog(String::Format(L"{0}Encrypted {1}{0}       -> {2}{0}", nl, job->InPath, job->OutPath));
			statusLabel->Text = L"Encrypted: " + job->OutPath;
			MessageBox::Show(this, String::Format(L"The file was encrypted:{0}{1}{0}{0}Open it with File > Open student file... and the same key.",
				nl, job->OutPath), UiText::Caption, MessageBoxButtons::OK, MessageBoxIcon::Information);
			break;

		case JobKind::Decrypt:
			AppendLog(String::Format(L"{0}Decrypted {1}{0}       -> {2}{0}", nl, job->InPath, job->OutPath));
			statusLabel->Text = L"Decrypted: " + job->OutPath;
			if (MessageBox::Show(this, String::Format(L"The file was decrypted:{0}{1}{0}{0}Open it as the input file?", nl, job->OutPath),
				UiText::Caption, MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::Yes)
				SetInput(job->OutPath, job->OutPath, false);
			break;

		case JobKind::OpenEncrypted:
			AppendLog(String::Format(L"{0}Decrypted {1} for processing ({2:0.00} s).{0}", nl, job->InPath, job->Seconds));
			SetInput(job->OutPath, job->InPath, true);
			break;
		}
	}

	// Shows the beginning of both result files in the Results tab.
	void MainForm::ShowResults(Job^ job)
	{
		StringBuilder^ text = gcnew StringBuilder();
		text->AppendFormat(L"PASSED (final grade >= 5.0): {0:N0} students  ->  {1}", job->Passed, job->OutPath)->AppendLine()->AppendLine();
		try
		{
			text->Append(ReadPreview(job->OutPath, job->OutPath, PreviewLines));
		}
		catch (Exception^ ex)
		{
			text->AppendLine(L"(could not read the file: " + ex->Message + L")");
		}

		text->AppendLine()->AppendFormat(L"FAILED (final grade < 5.0): {0:N0} students  ->  {1}", job->Failed, job->OutPath2)->AppendLine()->AppendLine();
		try
		{
			text->Append(ReadPreview(job->OutPath2, job->OutPath2, PreviewLines));
		}
		catch (Exception^ ex)
		{
			text->AppendLine(L"(could not read the file: " + ex->Message + L")");
		}

		resultsTextBox->Text = text->ToString();
	}

	// ---------------------------------------------------------------------------------------
	// Key menu
	// ---------------------------------------------------------------------------------------

	System::Void MainForm::enterKeyMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
	{
		KeyForm^ form = gcnew KeyForm(true);
		try
		{
			if (form->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;
			key = form->Key;
		}
		finally
		{
			delete form;
		}
		statusLabel->Text = L"Encryption key set (kept in memory until SD1 is closed).";
		UpdateUi();
	}

	System::Void MainForm::clearKeyMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
	{
		key = nullptr;
		statusLabel->Text = L"Encryption key cleared.";
		UpdateUi();
	}

	// Asks for the key if none has been entered yet.
	bool MainForm::EnsureKey(bool confirm)
	{
		if (key != nullptr) return true;

		KeyForm^ form = gcnew KeyForm(confirm);
		try
		{
			if (form->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return false;
			key = form->Key;
		}
		finally
		{
			delete form;
		}
		UpdateUi();
		return true;
	}

	System::Void MainForm::encryptMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (worker->IsBusy) return;

		openFileDialog->Title = L"Choose the student file to encrypt";
		openFileDialog->Filter = UiText::TextFilter;
		openFileDialog->FilterIndex = 1;
		openFileDialog->FileName = String::Empty;
		if (openFileDialog->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;
		String^ source = openFileDialog->FileName;

		try
		{
			if (FileCrypto::IsEncrypted(source))
			{
				MessageBox::Show(this, L"This file is already encrypted.", UiText::Caption, MessageBoxButtons::OK, MessageBoxIcon::Information);
				return;
			}
		}
		catch (Exception^ ex)
		{
			ShowError(ex->Message);
			return;
		}

		saveFileDialog->Title = L"Save the encrypted file as";
		saveFileDialog->Filter = UiText::EncryptedFilter;
		saveFileDialog->FilterIndex = 1;
		saveFileDialog->DefaultExt = L"enc";
		saveFileDialog->OverwritePrompt = true;
		saveFileDialog->InitialDirectory = Path::GetDirectoryName(source);
		saveFileDialog->FileName = Path::GetFileNameWithoutExtension(source) + FileCrypto::Extension;
		if (saveFileDialog->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;
		String^ target = saveFileDialog->FileName;

		if (!EnsureKey(true)) return;

		Job^ job = gcnew Job(JobKind::Encrypt);
		job->InPath = source;
		job->OutPath = target;
		job->Key = key;
		StartJob(job, String::Format(L"Encrypting {0}...", Path::GetFileName(source)));
	}

	System::Void MainForm::decryptMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
	{
		if (worker->IsBusy) return;

		openFileDialog->Title = L"Choose the encrypted file to decrypt";
		openFileDialog->Filter = UiText::EncryptedFilter;
		openFileDialog->FilterIndex = 1;
		openFileDialog->FileName = String::Empty;
		if (openFileDialog->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;
		String^ source = openFileDialog->FileName;

		bool encrypted = false;
		try
		{
			encrypted = FileCrypto::IsEncrypted(source);
		}
		catch (Exception^ ex)
		{
			ShowError(ex->Message);
			return;
		}
		if (!encrypted)
		{
			ShowError(L"This is not an SD1 encrypted file.");
			return;
		}

		saveFileDialog->Title = L"Save the decrypted file as";
		saveFileDialog->Filter = UiText::TextFilter;
		saveFileDialog->FilterIndex = 1;
		saveFileDialog->DefaultExt = L"txt";
		saveFileDialog->OverwritePrompt = true;
		saveFileDialog->InitialDirectory = Path::GetDirectoryName(source);
		saveFileDialog->FileName = Path::GetFileNameWithoutExtension(source) + L"_decrypted.txt";
		if (saveFileDialog->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;
		String^ target = saveFileDialog->FileName;

		if (!EnsureKey(false)) return;

		Job^ job = gcnew Job(JobKind::Decrypt);
		job->InPath = source;
		job->OutPath = target;
		job->Key = key;
		StartJob(job, String::Format(L"Decrypting {0}...", Path::GetFileName(source)));
	}

	// ---------------------------------------------------------------------------------------
	// Help, closing, drag and drop
	// ---------------------------------------------------------------------------------------

	System::Void MainForm::aboutMenuItem_Click(System::Object^ sender, System::EventArgs^ e)
	{
		StringBuilder^ text = gcnew StringBuilder();
		text->AppendLine(L"SD1 – Student sorting and grouping");
		text->AppendLine(L"Version 1.0");
		text->AppendLine();
		text->AppendLine(L"Author: Pablo Del Caño");
		text->AppendLine(L"Publisher: VVK");
		text->AppendLine();
		text->AppendLine(L"Reads a student file (name, surname, 15 homework scores and an exam score), calculates "
			L"the final grade (0.4 × homework average or median + 0.6 × exam), sorts the students and divides "
			L"them into passed (final grade ≥ 5.0) and failed (< 5.0).");
		text->AppendLine();
		text->AppendLine(L"Containers: vector, list, deque. Strategy 1 copies the students into two new containers; "
			L"strategy 2 moves the failed students into a new container and erases them from the original. "
			L"Both can use hand-written loops or <algorithm> functions.");
		text->AppendLine();
		text->AppendLine(L"Student files can be encrypted with AES-256 (Key menu).");
		text->AppendLine();
		text->Append(L"Licensed under the GNU GPL v3.");
		MessageBox::Show(this, text->ToString(), L"About SD1", MessageBoxButtons::OK, MessageBoxIcon::Information);
	}

	System::Void MainForm::MainForm_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e)
	{
		if (worker->IsBusy &&
			!Confirm(L"A task is still running and cannot be interrupted. Its output files may be incomplete.\r\n\r\nClose SD1 anyway?"))
			e->Cancel = true;
	}

	System::Void MainForm::MainForm_FormClosed(System::Object^ sender, System::Windows::Forms::FormClosedEventArgs^ e)
	{
		if (tempInputPath != nullptr) TryDelete(tempInputPath);
	}

	System::Void MainForm::MainForm_DragEnter(System::Object^ sender, System::Windows::Forms::DragEventArgs^ e)
	{
		if (!worker->IsBusy && e->Data->GetDataPresent(DataFormats::FileDrop))
			e->Effect = DragDropEffects::Copy;
		else
			e->Effect = DragDropEffects::None;
	}

	System::Void MainForm::MainForm_DragDrop(System::Object^ sender, System::Windows::Forms::DragEventArgs^ e)
	{
		array<String^>^ files = dynamic_cast<array<String^>^>(e->Data->GetData(DataFormats::FileDrop));
		if (files != nullptr && files->Length > 0 && File::Exists(files[0]))
			OpenInput(files[0]);
	}

	// ---------------------------------------------------------------------------------------
	// Small helpers
	// ---------------------------------------------------------------------------------------

	TextBox^ MainForm::CurrentTextBox()
	{
		if (tabControl->SelectedTab == resultsTab) return resultsTextBox;
		if (tabControl->SelectedTab == reportTab) return reportTextBox;
		return inputTextBox;
	}

	bool MainForm::Confirm(String^ text)
	{
		return MessageBox::Show(this, text, UiText::Caption, MessageBoxButtons::YesNo, MessageBoxIcon::Warning,
			MessageBoxDefaultButton::Button2) == System::Windows::Forms::DialogResult::Yes;
	}

	void MainForm::ShowError(String^ text)
	{
		MessageBox::Show(this, text, UiText::Caption, MessageBoxButtons::OK, MessageBoxIcon::Error);
	}

	// The first 'maxLines' lines of a text file, with a note if the file is longer.
	String^ MainForm::ReadPreview(String^ path, String^ shownName, int maxLines)
	{
		StringBuilder^ text = gcnew StringBuilder();
		StreamReader^ reader = gcnew StreamReader(path, Encoding::UTF8, true);
		try
		{
			int lines = 0;
			String^ line;
			while (lines < maxLines && text->Length < PreviewChars && (line = reader->ReadLine()) != nullptr)
			{
				text->AppendLine(line);
				lines++;
			}
			if (reader->Peek() >= 0)
			{
				text->AppendLine();
				text->AppendFormat(L"... only the first {0:N0} lines are shown here; the whole file is {1}", lines, shownName);
				text->AppendLine();
			}
		}
		finally
		{
			delete reader;
		}
		return text->ToString();
	}

	String^ MainForm::FormatSize(long long bytes)
	{
		if (bytes < 1024 * 1024)
			return String::Format(L"{0:N0} KB", (bytes + 1023) / 1024);
		return String::Format(L"{0:N1} MB", bytes / (1024.0 * 1024.0));
	}

	long long MainForm::FileSize(String^ path)
	{
		try
		{
			return (gcnew FileInfo(path))->Length;
		}
		catch (Exception^)
		{
			return 0;
		}
	}

	bool MainForm::SameFile(String^ a, String^ b)
	{
		if (String::IsNullOrEmpty(a) || String::IsNullOrEmpty(b)) return false;
		try
		{
			return String::Equals(Path::GetFullPath(a), Path::GetFullPath(b), StringComparison::OrdinalIgnoreCase);
		}
		catch (Exception^)
		{
			return false;
		}
	}

	void MainForm::TryDelete(String^ path)
	{
		try
		{
			if (!String::IsNullOrEmpty(path)) File::Delete(path);
		}
		catch (Exception^)
		{
			// best effort
		}
	}
}
