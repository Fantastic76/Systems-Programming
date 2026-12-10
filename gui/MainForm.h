#pragma once
#include "Job.h"

namespace SD1Gui {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	/// <summary>
	/// Main window of SD1 v1.0. The event handlers and helpers are in MainForm.cpp.
	/// </summary>
	public ref class MainForm : public System::Windows::Forms::Form
	{
	public:
		MainForm(void)
		{
			InitializeComponent();
			FinishSetup();
		}

		// Appends text to the Report tab. Safe to call from any thread: the engine writes its log
		// from the background thread.
		void PostLog(String^ text);

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MainForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::MenuStrip^ menuStrip;
	private: System::Windows::Forms::ToolStripMenuItem^ fileMenu;
	private: System::Windows::Forms::ToolStripMenuItem^ openMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ chooseResultMenuItem;
	private: System::Windows::Forms::ToolStripSeparator^ fileSeparator1;
	private: System::Windows::Forms::ToolStripMenuItem^ saveMenuItem;
	private: System::Windows::Forms::ToolStripSeparator^ fileSeparator2;
	private: System::Windows::Forms::ToolStripMenuItem^ generateMenuItem;
	private: System::Windows::Forms::ToolStripSeparator^ fileSeparator3;
	private: System::Windows::Forms::ToolStripMenuItem^ exitMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ runMenu;
	private: System::Windows::Forms::ToolStripMenuItem^ processMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ benchmarkMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ keyMenu;
	private: System::Windows::Forms::ToolStripMenuItem^ enterKeyMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ clearKeyMenuItem;
	private: System::Windows::Forms::ToolStripSeparator^ keySeparator1;
	private: System::Windows::Forms::ToolStripMenuItem^ encryptMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ decryptMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ helpMenu;
	private: System::Windows::Forms::ToolStripMenuItem^ aboutMenuItem;
	private: System::Windows::Forms::GroupBox^ settingsGroup;
	private: System::Windows::Forms::Label^ inputLabel;
	private: System::Windows::Forms::TextBox^ inputPathBox;
	private: System::Windows::Forms::Button^ browseInputButton;
	private: System::Windows::Forms::Label^ resultLabel;
	private: System::Windows::Forms::TextBox^ resultPathBox;
	private: System::Windows::Forms::Button^ browseResultButton;
	private: System::Windows::Forms::Label^ containerLabel;
	private: System::Windows::Forms::ComboBox^ containerBox;
	private: System::Windows::Forms::Label^ strategyLabel;
	private: System::Windows::Forms::ComboBox^ strategyBox;
	private: System::Windows::Forms::Label^ implLabel;
	private: System::Windows::Forms::ComboBox^ implBox;
	private: System::Windows::Forms::Label^ gradeLabel;
	private: System::Windows::Forms::ComboBox^ gradeBox;
	private: System::Windows::Forms::Label^ sortLabel;
	private: System::Windows::Forms::ComboBox^ sortBox;
	private: System::Windows::Forms::Button^ processButton;
	private: System::Windows::Forms::Button^ benchmarkButton;
	private: System::Windows::Forms::TabControl^ tabControl;
	private: System::Windows::Forms::TabPage^ inputTab;
	private: System::Windows::Forms::TextBox^ inputTextBox;
	private: System::Windows::Forms::TabPage^ resultsTab;
	private: System::Windows::Forms::TextBox^ resultsTextBox;
	private: System::Windows::Forms::TabPage^ reportTab;
	private: System::Windows::Forms::TextBox^ reportTextBox;
	private: System::Windows::Forms::StatusStrip^ statusStrip;
	private: System::Windows::Forms::ToolStripStatusLabel^ statusLabel;
	private: System::Windows::Forms::ToolStripStatusLabel^ keyStatusLabel;
	private: System::Windows::Forms::ToolStripProgressBar^ progressBar;
	private: System::Windows::Forms::OpenFileDialog^ openFileDialog;
	private: System::Windows::Forms::SaveFileDialog^ saveFileDialog;
	private: System::ComponentModel::BackgroundWorker^ worker;
	private: System::Windows::Forms::ToolTip^ toolTip;

	private:
		String^ inputPath;          // file the engine reads (a decrypted temporary copy for encrypted input)
		String^ inputDisplayPath;   // file the user opened
		String^ tempInputPath;      // decrypted temporary file; deleted when it is no longer needed
		String^ resultPath;         // result file chosen by the user; <name>_passed / <name>_failed are written
		String^ key;                // encryption key, kept in memory only
		Job^ currentJob;            // job running on the background thread

		void FinishSetup();
		void UpdateUi();
		void AppendLog(String^ text);
		void OpenInputInteractive();
		void OpenInput(String^ path);
		void SetInput(String^ enginePath, String^ displayPath, bool isTemporary);
		String^ ResultFileName(String^ suffix);
		String^ PassedPath();
		String^ FailedPath();
		void StartProcess();
		void StartBenchmark();
		void StartJob(Job^ job, String^ status);
		void RunEngineJob(Job^ job);
		void ShowResults(Job^ job);
		bool EnsureKey(bool confirm);
		bool Confirm(String^ text);
		void ShowError(String^ text);
		TextBox^ CurrentTextBox();
		static String^ ReadPreview(String^ path, String^ shownName, int maxLines);
		static String^ FormatSize(long long bytes);
		static long long FileSize(String^ path);
		static bool SameFile(String^ a, String^ b);
		static void TryDelete(String^ path);

		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			this->menuStrip = (gcnew System::Windows::Forms::MenuStrip());
			this->fileMenu = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->openMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->chooseResultMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->fileSeparator1 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->saveMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->fileSeparator2 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->generateMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->fileSeparator3 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->exitMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->runMenu = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->processMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->benchmarkMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->keyMenu = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->enterKeyMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->clearKeyMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->keySeparator1 = (gcnew System::Windows::Forms::ToolStripSeparator());
			this->encryptMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->decryptMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->helpMenu = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->aboutMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->settingsGroup = (gcnew System::Windows::Forms::GroupBox());
			this->inputLabel = (gcnew System::Windows::Forms::Label());
			this->inputPathBox = (gcnew System::Windows::Forms::TextBox());
			this->browseInputButton = (gcnew System::Windows::Forms::Button());
			this->resultLabel = (gcnew System::Windows::Forms::Label());
			this->resultPathBox = (gcnew System::Windows::Forms::TextBox());
			this->browseResultButton = (gcnew System::Windows::Forms::Button());
			this->containerLabel = (gcnew System::Windows::Forms::Label());
			this->containerBox = (gcnew System::Windows::Forms::ComboBox());
			this->strategyLabel = (gcnew System::Windows::Forms::Label());
			this->strategyBox = (gcnew System::Windows::Forms::ComboBox());
			this->implLabel = (gcnew System::Windows::Forms::Label());
			this->implBox = (gcnew System::Windows::Forms::ComboBox());
			this->gradeLabel = (gcnew System::Windows::Forms::Label());
			this->gradeBox = (gcnew System::Windows::Forms::ComboBox());
			this->sortLabel = (gcnew System::Windows::Forms::Label());
			this->sortBox = (gcnew System::Windows::Forms::ComboBox());
			this->processButton = (gcnew System::Windows::Forms::Button());
			this->benchmarkButton = (gcnew System::Windows::Forms::Button());
			this->tabControl = (gcnew System::Windows::Forms::TabControl());
			this->inputTab = (gcnew System::Windows::Forms::TabPage());
			this->inputTextBox = (gcnew System::Windows::Forms::TextBox());
			this->resultsTab = (gcnew System::Windows::Forms::TabPage());
			this->resultsTextBox = (gcnew System::Windows::Forms::TextBox());
			this->reportTab = (gcnew System::Windows::Forms::TabPage());
			this->reportTextBox = (gcnew System::Windows::Forms::TextBox());
			this->statusStrip = (gcnew System::Windows::Forms::StatusStrip());
			this->statusLabel = (gcnew System::Windows::Forms::ToolStripStatusLabel());
			this->keyStatusLabel = (gcnew System::Windows::Forms::ToolStripStatusLabel());
			this->progressBar = (gcnew System::Windows::Forms::ToolStripProgressBar());
			this->openFileDialog = (gcnew System::Windows::Forms::OpenFileDialog());
			this->saveFileDialog = (gcnew System::Windows::Forms::SaveFileDialog());
			this->worker = (gcnew System::ComponentModel::BackgroundWorker());
			this->toolTip = (gcnew System::Windows::Forms::ToolTip(this->components));
			this->menuStrip->SuspendLayout();
			this->settingsGroup->SuspendLayout();
			this->tabControl->SuspendLayout();
			this->inputTab->SuspendLayout();
			this->resultsTab->SuspendLayout();
			this->reportTab->SuspendLayout();
			this->statusStrip->SuspendLayout();
			this->SuspendLayout();
			//
			// menuStrip
			//
			this->menuStrip->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(4) {
				this->fileMenu, this->runMenu,
					this->keyMenu, this->helpMenu
			});
			this->menuStrip->Location = System::Drawing::Point(0, 0);
			this->menuStrip->Name = L"menuStrip";
			this->menuStrip->Size = System::Drawing::Size(984, 24);
			this->menuStrip->TabIndex = 0;
			//
			// fileMenu
			//
			this->fileMenu->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(8) {
				this->openMenuItem,
					this->chooseResultMenuItem, this->fileSeparator1, this->saveMenuItem, this->fileSeparator2, this->generateMenuItem,
					this->fileSeparator3, this->exitMenuItem
			});
			this->fileMenu->Name = L"fileMenu";
			this->fileMenu->Size = System::Drawing::Size(37, 20);
			this->fileMenu->Text = L"&File";
			//
			// openMenuItem
			//
			this->openMenuItem->Name = L"openMenuItem";
			this->openMenuItem->ShortcutKeys = static_cast<System::Windows::Forms::Keys>((System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::O));
			this->openMenuItem->Size = System::Drawing::Size(262, 22);
			this->openMenuItem->Text = L"&Open student file...";
			this->openMenuItem->Click += gcnew System::EventHandler(this, &MainForm::openMenuItem_Click);
			//
			// chooseResultMenuItem
			//
			this->chooseResultMenuItem->Name = L"chooseResultMenuItem";
			this->chooseResultMenuItem->ShortcutKeys = static_cast<System::Windows::Forms::Keys>((System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::R));
			this->chooseResultMenuItem->Size = System::Drawing::Size(262, 22);
			this->chooseResultMenuItem->Text = L"Choose &result file...";
			this->chooseResultMenuItem->Click += gcnew System::EventHandler(this, &MainForm::chooseResultMenuItem_Click);
			//
			// fileSeparator1
			//
			this->fileSeparator1->Name = L"fileSeparator1";
			this->fileSeparator1->Size = System::Drawing::Size(259, 6);
			//
			// saveMenuItem
			//
			this->saveMenuItem->Name = L"saveMenuItem";
			this->saveMenuItem->ShortcutKeys = static_cast<System::Windows::Forms::Keys>((System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::S));
			this->saveMenuItem->Size = System::Drawing::Size(262, 22);
			this->saveMenuItem->Text = L"&Save displayed data as...";
			this->saveMenuItem->Click += gcnew System::EventHandler(this, &MainForm::saveMenuItem_Click);
			//
			// fileSeparator2
			//
			this->fileSeparator2->Name = L"fileSeparator2";
			this->fileSeparator2->Size = System::Drawing::Size(259, 6);
			//
			// generateMenuItem
			//
			this->generateMenuItem->Name = L"generateMenuItem";
			this->generateMenuItem->ShortcutKeys = static_cast<System::Windows::Forms::Keys>((System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::G));
			this->generateMenuItem->Size = System::Drawing::Size(262, 22);
			this->generateMenuItem->Text = L"&Generate test file...";
			this->generateMenuItem->Click += gcnew System::EventHandler(this, &MainForm::generateMenuItem_Click);
			//
			// fileSeparator3
			//
			this->fileSeparator3->Name = L"fileSeparator3";
			this->fileSeparator3->Size = System::Drawing::Size(259, 6);
			//
			// exitMenuItem
			//
			this->exitMenuItem->Name = L"exitMenuItem";
			this->exitMenuItem->ShortcutKeyDisplayString = L"Alt+F4";
			this->exitMenuItem->Size = System::Drawing::Size(262, 22);
			this->exitMenuItem->Text = L"E&xit";
			this->exitMenuItem->Click += gcnew System::EventHandler(this, &MainForm::exitMenuItem_Click);
			//
			// runMenu
			//
			this->runMenu->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
				this->processMenuItem,
					this->benchmarkMenuItem
			});
			this->runMenu->Name = L"runMenu";
			this->runMenu->Size = System::Drawing::Size(40, 20);
			this->runMenu->Text = L"&Run";
			//
			// processMenuItem
			//
			this->processMenuItem->Name = L"processMenuItem";
			this->processMenuItem->ShortcutKeys = System::Windows::Forms::Keys::F5;
			this->processMenuItem->Size = System::Drawing::Size(250, 22);
			this->processMenuItem->Text = L"&Process file";
			this->processMenuItem->Click += gcnew System::EventHandler(this, &MainForm::processMenuItem_Click);
			//
			// benchmarkMenuItem
			//
			this->benchmarkMenuItem->Name = L"benchmarkMenuItem";
			this->benchmarkMenuItem->ShortcutKeys = System::Windows::Forms::Keys::F6;
			this->benchmarkMenuItem->Size = System::Drawing::Size(250, 22);
			this->benchmarkMenuItem->Text = L"&Benchmark all combinations";
			this->benchmarkMenuItem->Click += gcnew System::EventHandler(this, &MainForm::benchmarkMenuItem_Click);
			//
			// keyMenu
			//
			this->keyMenu->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(5) {
				this->enterKeyMenuItem,
					this->clearKeyMenuItem, this->keySeparator1, this->encryptMenuItem, this->decryptMenuItem
			});
			this->keyMenu->Name = L"keyMenu";
			this->keyMenu->Size = System::Drawing::Size(38, 20);
			this->keyMenu->Text = L"&Key";
			//
			// enterKeyMenuItem
			//
			this->enterKeyMenuItem->Name = L"enterKeyMenuItem";
			this->enterKeyMenuItem->ShortcutKeys = static_cast<System::Windows::Forms::Keys>((System::Windows::Forms::Keys::Control | System::Windows::Forms::Keys::K));
			this->enterKeyMenuItem->Size = System::Drawing::Size(220, 22);
			this->enterKeyMenuItem->Text = L"&Enter key...";
			this->enterKeyMenuItem->Click += gcnew System::EventHandler(this, &MainForm::enterKeyMenuItem_Click);
			//
			// clearKeyMenuItem
			//
			this->clearKeyMenuItem->Name = L"clearKeyMenuItem";
			this->clearKeyMenuItem->Size = System::Drawing::Size(220, 22);
			this->clearKeyMenuItem->Text = L"&Clear key";
			this->clearKeyMenuItem->Click += gcnew System::EventHandler(this, &MainForm::clearKeyMenuItem_Click);
			//
			// keySeparator1
			//
			this->keySeparator1->Name = L"keySeparator1";
			this->keySeparator1->Size = System::Drawing::Size(217, 6);
			//
			// encryptMenuItem
			//
			this->encryptMenuItem->Name = L"encryptMenuItem";
			this->encryptMenuItem->Size = System::Drawing::Size(220, 22);
			this->encryptMenuItem->Text = L"E&ncrypt a file...";
			this->encryptMenuItem->Click += gcnew System::EventHandler(this, &MainForm::encryptMenuItem_Click);
			//
			// decryptMenuItem
			//
			this->decryptMenuItem->Name = L"decryptMenuItem";
			this->decryptMenuItem->Size = System::Drawing::Size(220, 22);
			this->decryptMenuItem->Text = L"&Decrypt a file...";
			this->decryptMenuItem->Click += gcnew System::EventHandler(this, &MainForm::decryptMenuItem_Click);
			//
			// helpMenu
			//
			this->helpMenu->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->aboutMenuItem });
			this->helpMenu->Name = L"helpMenu";
			this->helpMenu->Size = System::Drawing::Size(44, 20);
			this->helpMenu->Text = L"&Help";
			//
			// aboutMenuItem
			//
			this->aboutMenuItem->Name = L"aboutMenuItem";
			this->aboutMenuItem->ShortcutKeys = System::Windows::Forms::Keys::F1;
			this->aboutMenuItem->Size = System::Drawing::Size(180, 22);
			this->aboutMenuItem->Text = L"&About SD1...";
			this->aboutMenuItem->Click += gcnew System::EventHandler(this, &MainForm::aboutMenuItem_Click);
			//
			// settingsGroup
			//
			this->settingsGroup->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->settingsGroup->Controls->Add(this->benchmarkButton);
			this->settingsGroup->Controls->Add(this->processButton);
			this->settingsGroup->Controls->Add(this->sortBox);
			this->settingsGroup->Controls->Add(this->sortLabel);
			this->settingsGroup->Controls->Add(this->gradeBox);
			this->settingsGroup->Controls->Add(this->gradeLabel);
			this->settingsGroup->Controls->Add(this->implBox);
			this->settingsGroup->Controls->Add(this->implLabel);
			this->settingsGroup->Controls->Add(this->strategyBox);
			this->settingsGroup->Controls->Add(this->strategyLabel);
			this->settingsGroup->Controls->Add(this->containerBox);
			this->settingsGroup->Controls->Add(this->containerLabel);
			this->settingsGroup->Controls->Add(this->browseResultButton);
			this->settingsGroup->Controls->Add(this->resultPathBox);
			this->settingsGroup->Controls->Add(this->resultLabel);
			this->settingsGroup->Controls->Add(this->browseInputButton);
			this->settingsGroup->Controls->Add(this->inputPathBox);
			this->settingsGroup->Controls->Add(this->inputLabel);
			this->settingsGroup->Location = System::Drawing::Point(12, 31);
			this->settingsGroup->Name = L"settingsGroup";
			this->settingsGroup->Size = System::Drawing::Size(960, 156);
			this->settingsGroup->TabIndex = 1;
			this->settingsGroup->TabStop = false;
			this->settingsGroup->Text = L"Settings";
			//
			// inputLabel
			//
			this->inputLabel->AutoSize = true;
			this->inputLabel->Location = System::Drawing::Point(12, 27);
			this->inputLabel->Name = L"inputLabel";
			this->inputLabel->Size = System::Drawing::Size(58, 15);
			this->inputLabel->TabIndex = 0;
			this->inputLabel->Text = L"Input file:";
			//
			// inputPathBox
			//
			this->inputPathBox->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->inputPathBox->Location = System::Drawing::Point(110, 24);
			this->inputPathBox->Name = L"inputPathBox";
			this->inputPathBox->ReadOnly = true;
			this->inputPathBox->Size = System::Drawing::Size(796, 23);
			this->inputPathBox->TabIndex = 1;
			this->inputPathBox->TabStop = false;
			//
			// browseInputButton
			//
			this->browseInputButton->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->browseInputButton->Location = System::Drawing::Point(912, 23);
			this->browseInputButton->Name = L"browseInputButton";
			this->browseInputButton->Size = System::Drawing::Size(36, 25);
			this->browseInputButton->TabIndex = 2;
			this->browseInputButton->Text = L"...";
			this->toolTip->SetToolTip(this->browseInputButton, L"Open a student file (Ctrl+O)");
			this->browseInputButton->UseVisualStyleBackColor = true;
			this->browseInputButton->Click += gcnew System::EventHandler(this, &MainForm::openMenuItem_Click);
			//
			// resultLabel
			//
			this->resultLabel->AutoSize = true;
			this->resultLabel->Location = System::Drawing::Point(12, 58);
			this->resultLabel->Name = L"resultLabel";
			this->resultLabel->Size = System::Drawing::Size(64, 15);
			this->resultLabel->TabIndex = 3;
			this->resultLabel->Text = L"Result file:";
			//
			// resultPathBox
			//
			this->resultPathBox->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->resultPathBox->Location = System::Drawing::Point(110, 55);
			this->resultPathBox->Name = L"resultPathBox";
			this->resultPathBox->ReadOnly = true;
			this->resultPathBox->Size = System::Drawing::Size(796, 23);
			this->resultPathBox->TabIndex = 4;
			this->resultPathBox->TabStop = false;
			//
			// browseResultButton
			//
			this->browseResultButton->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->browseResultButton->Location = System::Drawing::Point(912, 54);
			this->browseResultButton->Name = L"browseResultButton";
			this->browseResultButton->Size = System::Drawing::Size(36, 25);
			this->browseResultButton->TabIndex = 5;
			this->browseResultButton->Text = L"...";
			this->toolTip->SetToolTip(this->browseResultButton, L"Choose the result file (Ctrl+R)");
			this->browseResultButton->UseVisualStyleBackColor = true;
			this->browseResultButton->Click += gcnew System::EventHandler(this, &MainForm::chooseResultMenuItem_Click);
			//
			// containerLabel
			//
			this->containerLabel->AutoSize = true;
			this->containerLabel->Location = System::Drawing::Point(12, 93);
			this->containerLabel->Name = L"containerLabel";
			this->containerLabel->Size = System::Drawing::Size(63, 15);
			this->containerLabel->TabIndex = 6;
			this->containerLabel->Text = L"&Container:";
			//
			// containerBox
			//
			this->containerBox->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->containerBox->FormattingEnabled = true;
			this->containerBox->Items->AddRange(gcnew cli::array< System::Object^  >(3) { L"vector", L"list", L"deque" });
			this->containerBox->Location = System::Drawing::Point(110, 90);
			this->containerBox->Name = L"containerBox";
			this->containerBox->Size = System::Drawing::Size(130, 23);
			this->containerBox->TabIndex = 7;
			//
			// strategyLabel
			//
			this->strategyLabel->AutoSize = true;
			this->strategyLabel->Location = System::Drawing::Point(260, 93);
			this->strategyLabel->Name = L"strategyLabel";
			this->strategyLabel->Size = System::Drawing::Size(53, 15);
			this->strategyLabel->TabIndex = 8;
			this->strategyLabel->Text = L"S&trategy:";
			//
			// strategyBox
			//
			this->strategyBox->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->strategyBox->FormattingEnabled = true;
			this->strategyBox->Items->AddRange(gcnew cli::array< System::Object^  >(2) {
				L"1 - copy into two new containers",
					L"2 - move failed out, erase from original"
			});
			this->strategyBox->Location = System::Drawing::Point(330, 90);
			this->strategyBox->Name = L"strategyBox";
			this->strategyBox->Size = System::Drawing::Size(270, 23);
			this->strategyBox->TabIndex = 9;
			this->toolTip->SetToolTip(this->strategyBox, L"Strategy 1 copies every student into a new \"passed\" or \"failed\" container (the original stays).\r\nStrategy 2 moves the failed students into a new container and erases them from the original.");
			//
			// implLabel
			//
			this->implLabel->AutoSize = true;
			this->implLabel->Location = System::Drawing::Point(620, 93);
			this->implLabel->Name = L"implLabel";
			this->implLabel->Size = System::Drawing::Size(95, 15);
			this->implLabel->TabIndex = 10;
			this->implLabel->Text = L"&Implementation:";
			//
			// implBox
			//
			this->implBox->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->implBox->FormattingEnabled = true;
			this->implBox->Items->AddRange(gcnew cli::array< System::Object^  >(2) { L"manual loops", L"<algorithm> functions" });
			this->implBox->Location = System::Drawing::Point(730, 90);
			this->implBox->Name = L"implBox";
			this->implBox->Size = System::Drawing::Size(218, 23);
			this->implBox->TabIndex = 11;
			this->toolTip->SetToolTip(this->implBox, L"Hand-written loops, or the same work done with remove_copy_if / stable_partition.");
			//
			// gradeLabel
			//
			this->gradeLabel->AutoSize = true;
			this->gradeLabel->Location = System::Drawing::Point(12, 123);
			this->gradeLabel->Name = L"gradeLabel";
			this->gradeLabel->Size = System::Drawing::Size(69, 15);
			this->gradeLabel->TabIndex = 12;
			this->gradeLabel->Text = L"Final &grade:";
			//
			// gradeBox
			//
			this->gradeBox->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->gradeBox->FormattingEnabled = true;
			this->gradeBox->Items->AddRange(gcnew cli::array< System::Object^  >(2) { L"average", L"median" });
			this->gradeBox->Location = System::Drawing::Point(110, 120);
			this->gradeBox->Name = L"gradeBox";
			this->gradeBox->Size = System::Drawing::Size(130, 23);
			this->gradeBox->TabIndex = 13;
			this->toolTip->SetToolTip(this->gradeBox, L"Final grade = 0.4 x homework (average or median) + 0.6 x exam");
			//
			// sortLabel
			//
			this->sortLabel->AutoSize = true;
			this->sortLabel->Location = System::Drawing::Point(260, 123);
			this->sortLabel->Name = L"sortLabel";
			this->sortLabel->Size = System::Drawing::Size(47, 15);
			this->sortLabel->TabIndex = 14;
			this->sortLabel->Text = L"S&ort by:";
			//
			// sortBox
			//
			this->sortBox->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->sortBox->FormattingEnabled = true;
			this->sortBox->Items->AddRange(gcnew cli::array< System::Object^  >(3) {
				L"name", L"highest final grade",
					L"lowest final grade"
			});
			this->sortBox->Location = System::Drawing::Point(330, 120);
			this->sortBox->Name = L"sortBox";
			this->sortBox->Size = System::Drawing::Size(270, 23);
			this->sortBox->TabIndex = 15;
			//
			// processButton
			//
			this->processButton->Location = System::Drawing::Point(620, 118);
			this->processButton->Name = L"processButton";
			this->processButton->Size = System::Drawing::Size(160, 27);
			this->processButton->TabIndex = 16;
			this->processButton->Text = L"&Process (F5)";
			this->toolTip->SetToolTip(this->processButton, L"Sort and divide the students and write the passed and failed result files");
			this->processButton->UseVisualStyleBackColor = true;
			this->processButton->Click += gcnew System::EventHandler(this, &MainForm::processMenuItem_Click);
			//
			// benchmarkButton
			//
			this->benchmarkButton->Location = System::Drawing::Point(788, 118);
			this->benchmarkButton->Name = L"benchmarkButton";
			this->benchmarkButton->Size = System::Drawing::Size(160, 27);
			this->benchmarkButton->TabIndex = 17;
			this->benchmarkButton->Text = L"&Benchmark (F6)";
			this->toolTip->SetToolTip(this->benchmarkButton, L"Time every container x strategy x implementation combination (no files are written)");
			this->benchmarkButton->UseVisualStyleBackColor = true;
			this->benchmarkButton->Click += gcnew System::EventHandler(this, &MainForm::benchmarkMenuItem_Click);
			//
			// tabControl
			//
			this->tabControl->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->tabControl->Controls->Add(this->inputTab);
			this->tabControl->Controls->Add(this->resultsTab);
			this->tabControl->Controls->Add(this->reportTab);
			this->tabControl->Location = System::Drawing::Point(12, 193);
			this->tabControl->Name = L"tabControl";
			this->tabControl->SelectedIndex = 0;
			this->tabControl->Size = System::Drawing::Size(960, 440);
			this->tabControl->TabIndex = 2;
			//
			// inputTab
			//
			this->inputTab->Controls->Add(this->inputTextBox);
			this->inputTab->Location = System::Drawing::Point(4, 24);
			this->inputTab->Name = L"inputTab";
			this->inputTab->Padding = System::Windows::Forms::Padding(3);
			this->inputTab->Size = System::Drawing::Size(952, 412);
			this->inputTab->TabIndex = 0;
			this->inputTab->Text = L"Input data";
			this->inputTab->UseVisualStyleBackColor = true;
			//
			// inputTextBox
			//
			this->inputTextBox->AllowDrop = true;
			this->inputTextBox->BackColor = System::Drawing::SystemColors::Window;
			this->inputTextBox->Dock = System::Windows::Forms::DockStyle::Fill;
			this->inputTextBox->Font = (gcnew System::Drawing::Font(L"Consolas", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->inputTextBox->Location = System::Drawing::Point(3, 3);
			this->inputTextBox->MaxLength = 0;
			this->inputTextBox->Multiline = true;
			this->inputTextBox->Name = L"inputTextBox";
			this->inputTextBox->ReadOnly = true;
			this->inputTextBox->ScrollBars = System::Windows::Forms::ScrollBars::Both;
			this->inputTextBox->Size = System::Drawing::Size(946, 406);
			this->inputTextBox->TabIndex = 0;
			this->inputTextBox->WordWrap = false;
			this->inputTextBox->DragDrop += gcnew System::Windows::Forms::DragEventHandler(this, &MainForm::MainForm_DragDrop);
			this->inputTextBox->DragEnter += gcnew System::Windows::Forms::DragEventHandler(this, &MainForm::MainForm_DragEnter);
			//
			// resultsTab
			//
			this->resultsTab->Controls->Add(this->resultsTextBox);
			this->resultsTab->Location = System::Drawing::Point(4, 24);
			this->resultsTab->Name = L"resultsTab";
			this->resultsTab->Padding = System::Windows::Forms::Padding(3);
			this->resultsTab->Size = System::Drawing::Size(952, 412);
			this->resultsTab->TabIndex = 1;
			this->resultsTab->Text = L"Results";
			this->resultsTab->UseVisualStyleBackColor = true;
			//
			// resultsTextBox
			//
			this->resultsTextBox->AllowDrop = true;
			this->resultsTextBox->BackColor = System::Drawing::SystemColors::Window;
			this->resultsTextBox->Dock = System::Windows::Forms::DockStyle::Fill;
			this->resultsTextBox->Font = (gcnew System::Drawing::Font(L"Consolas", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->resultsTextBox->Location = System::Drawing::Point(3, 3);
			this->resultsTextBox->MaxLength = 0;
			this->resultsTextBox->Multiline = true;
			this->resultsTextBox->Name = L"resultsTextBox";
			this->resultsTextBox->ReadOnly = true;
			this->resultsTextBox->ScrollBars = System::Windows::Forms::ScrollBars::Both;
			this->resultsTextBox->Size = System::Drawing::Size(946, 406);
			this->resultsTextBox->TabIndex = 0;
			this->resultsTextBox->WordWrap = false;
			this->resultsTextBox->DragDrop += gcnew System::Windows::Forms::DragEventHandler(this, &MainForm::MainForm_DragDrop);
			this->resultsTextBox->DragEnter += gcnew System::Windows::Forms::DragEventHandler(this, &MainForm::MainForm_DragEnter);
			//
			// reportTab
			//
			this->reportTab->Controls->Add(this->reportTextBox);
			this->reportTab->Location = System::Drawing::Point(4, 24);
			this->reportTab->Name = L"reportTab";
			this->reportTab->Padding = System::Windows::Forms::Padding(3);
			this->reportTab->Size = System::Drawing::Size(952, 412);
			this->reportTab->TabIndex = 2;
			this->reportTab->Text = L"Report";
			this->reportTab->UseVisualStyleBackColor = true;
			//
			// reportTextBox
			//
			this->reportTextBox->AllowDrop = true;
			this->reportTextBox->BackColor = System::Drawing::SystemColors::Window;
			this->reportTextBox->Dock = System::Windows::Forms::DockStyle::Fill;
			this->reportTextBox->Font = (gcnew System::Drawing::Font(L"Consolas", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->reportTextBox->Location = System::Drawing::Point(3, 3);
			this->reportTextBox->MaxLength = 0;
			this->reportTextBox->Multiline = true;
			this->reportTextBox->Name = L"reportTextBox";
			this->reportTextBox->ReadOnly = true;
			this->reportTextBox->ScrollBars = System::Windows::Forms::ScrollBars::Both;
			this->reportTextBox->Size = System::Drawing::Size(946, 406);
			this->reportTextBox->TabIndex = 0;
			this->reportTextBox->WordWrap = false;
			this->reportTextBox->DragDrop += gcnew System::Windows::Forms::DragEventHandler(this, &MainForm::MainForm_DragDrop);
			this->reportTextBox->DragEnter += gcnew System::Windows::Forms::DragEventHandler(this, &MainForm::MainForm_DragEnter);
			//
			// statusStrip
			//
			this->statusStrip->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
				this->statusLabel, this->keyStatusLabel,
					this->progressBar
			});
			this->statusStrip->Location = System::Drawing::Point(0, 639);
			this->statusStrip->Name = L"statusStrip";
			this->statusStrip->Size = System::Drawing::Size(984, 22);
			this->statusStrip->TabIndex = 3;
			//
			// statusLabel
			//
			this->statusLabel->Name = L"statusLabel";
			this->statusLabel->Size = System::Drawing::Size(780, 17);
			this->statusLabel->Spring = true;
			this->statusLabel->Text = L"Open a student file to start (File > Open student file...).";
			this->statusLabel->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			//
			// keyStatusLabel
			//
			this->keyStatusLabel->BorderSides = System::Windows::Forms::ToolStripStatusLabelBorderSides::Left;
			this->keyStatusLabel->Name = L"keyStatusLabel";
			this->keyStatusLabel->Size = System::Drawing::Size(75, 17);
			this->keyStatusLabel->Text = L"Key: not set";
			//
			// progressBar
			//
			this->progressBar->MarqueeAnimationSpeed = 30;
			this->progressBar->Name = L"progressBar";
			this->progressBar->Size = System::Drawing::Size(120, 16);
			this->progressBar->Style = System::Windows::Forms::ProgressBarStyle::Marquee;
			this->progressBar->Visible = false;
			//
			// openFileDialog
			//
			this->openFileDialog->Title = L"Open student file";
			//
			// saveFileDialog
			//
			this->saveFileDialog->DefaultExt = L"txt";
			//
			// worker
			//
			this->worker->DoWork += gcnew System::ComponentModel::DoWorkEventHandler(this, &MainForm::worker_DoWork);
			this->worker->RunWorkerCompleted += gcnew System::ComponentModel::RunWorkerCompletedEventHandler(this, &MainForm::worker_RunWorkerCompleted);
			//
			// MainForm
			//
			this->AllowDrop = true;
			this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(984, 661);
			this->Controls->Add(this->tabControl);
			this->Controls->Add(this->settingsGroup);
			this->Controls->Add(this->statusStrip);
			this->Controls->Add(this->menuStrip);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->MainMenuStrip = this->menuStrip;
			this->MinimumSize = System::Drawing::Size(860, 560);
			this->Name = L"MainForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"SD1 v1.0 - Student sorting and grouping";
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &MainForm::MainForm_FormClosing);
			this->FormClosed += gcnew System::Windows::Forms::FormClosedEventHandler(this, &MainForm::MainForm_FormClosed);
			this->DragDrop += gcnew System::Windows::Forms::DragEventHandler(this, &MainForm::MainForm_DragDrop);
			this->DragEnter += gcnew System::Windows::Forms::DragEventHandler(this, &MainForm::MainForm_DragEnter);
			this->menuStrip->ResumeLayout(false);
			this->menuStrip->PerformLayout();
			this->settingsGroup->ResumeLayout(false);
			this->settingsGroup->PerformLayout();
			this->tabControl->ResumeLayout(false);
			this->inputTab->ResumeLayout(false);
			this->inputTab->PerformLayout();
			this->resultsTab->ResumeLayout(false);
			this->resultsTab->PerformLayout();
			this->reportTab->ResumeLayout(false);
			this->reportTab->PerformLayout();
			this->statusStrip->ResumeLayout(false);
			this->statusStrip->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void openMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void chooseResultMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void saveMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void generateMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void exitMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void processMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void benchmarkMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void enterKeyMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void clearKeyMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void encryptMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void decryptMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void aboutMenuItem_Click(System::Object^ sender, System::EventArgs^ e);
	private: System::Void worker_DoWork(System::Object^ sender, System::ComponentModel::DoWorkEventArgs^ e);
	private: System::Void worker_RunWorkerCompleted(System::Object^ sender, System::ComponentModel::RunWorkerCompletedEventArgs^ e);
	private: System::Void MainForm_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e);
	private: System::Void MainForm_FormClosed(System::Object^ sender, System::Windows::Forms::FormClosedEventArgs^ e);
	private: System::Void MainForm_DragEnter(System::Object^ sender, System::Windows::Forms::DragEventArgs^ e);
	private: System::Void MainForm_DragDrop(System::Object^ sender, System::Windows::Forms::DragEventArgs^ e);
	};
}
