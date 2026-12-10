#pragma once

namespace SD1Gui {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	/// <summary>
	/// Asks how many random students to generate (File > Generate test file...).
	/// </summary>
	public ref class GenerateForm : public System::Windows::Forms::Form
	{
	public:
		GenerateForm(void)
		{
			InitializeComponent();
		}

		// Number of students to generate.
		property long long Count
		{
			long long get() { return Decimal::ToInt64(this->countBox->Value); }
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~GenerateForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ countLabel;
	private: System::Windows::Forms::NumericUpDown^ countBox;
	private: System::Windows::Forms::Label^ presetLabel;
	private: System::Windows::Forms::Button^ preset10kButton;
	private: System::Windows::Forms::Button^ preset100kButton;
	private: System::Windows::Forms::Button^ preset1mButton;
	private: System::Windows::Forms::Button^ preset10mButton;
	private: System::Windows::Forms::Label^ noteLabel;
	private: System::Windows::Forms::Button^ okButton;
	private: System::Windows::Forms::Button^ cancelButton;

	private:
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
			this->countLabel = (gcnew System::Windows::Forms::Label());
			this->countBox = (gcnew System::Windows::Forms::NumericUpDown());
			this->presetLabel = (gcnew System::Windows::Forms::Label());
			this->preset10kButton = (gcnew System::Windows::Forms::Button());
			this->preset100kButton = (gcnew System::Windows::Forms::Button());
			this->preset1mButton = (gcnew System::Windows::Forms::Button());
			this->preset10mButton = (gcnew System::Windows::Forms::Button());
			this->noteLabel = (gcnew System::Windows::Forms::Label());
			this->okButton = (gcnew System::Windows::Forms::Button());
			this->cancelButton = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->countBox))->BeginInit();
			this->SuspendLayout();
			//
			// countLabel
			//
			this->countLabel->AutoSize = true;
			this->countLabel->Location = System::Drawing::Point(12, 16);
			this->countLabel->Name = L"countLabel";
			this->countLabel->Size = System::Drawing::Size(119, 15);
			this->countLabel->TabIndex = 0;
			this->countLabel->Text = L"&Number of students:";
			//
			// countBox
			//
			this->countBox->Increment = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1000, 0, 0, 0 });
			this->countBox->Location = System::Drawing::Point(150, 13);
			this->countBox->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 10000000, 0, 0, 0 });
			this->countBox->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->countBox->Name = L"countBox";
			this->countBox->Size = System::Drawing::Size(160, 23);
			this->countBox->TabIndex = 1;
			this->countBox->ThousandsSeparator = true;
			this->countBox->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 10000, 0, 0, 0 });
			//
			// presetLabel
			//
			this->presetLabel->AutoSize = true;
			this->presetLabel->Location = System::Drawing::Point(12, 50);
			this->presetLabel->Name = L"presetLabel";
			this->presetLabel->Size = System::Drawing::Size(47, 15);
			this->presetLabel->TabIndex = 2;
			this->presetLabel->Text = L"Presets:";
			//
			// preset10kButton
			//
			this->preset10kButton->Location = System::Drawing::Point(150, 45);
			this->preset10kButton->Name = L"preset10kButton";
			this->preset10kButton->Size = System::Drawing::Size(80, 26);
			this->preset10kButton->TabIndex = 3;
			this->preset10kButton->Tag = L"10000";
			this->preset10kButton->Text = L"10 000";
			this->preset10kButton->UseVisualStyleBackColor = true;
			this->preset10kButton->Click += gcnew System::EventHandler(this, &GenerateForm::presetButton_Click);
			//
			// preset100kButton
			//
			this->preset100kButton->Location = System::Drawing::Point(236, 45);
			this->preset100kButton->Name = L"preset100kButton";
			this->preset100kButton->Size = System::Drawing::Size(80, 26);
			this->preset100kButton->TabIndex = 4;
			this->preset100kButton->Tag = L"100000";
			this->preset100kButton->Text = L"100 000";
			this->preset100kButton->UseVisualStyleBackColor = true;
			this->preset100kButton->Click += gcnew System::EventHandler(this, &GenerateForm::presetButton_Click);
			//
			// preset1mButton
			//
			this->preset1mButton->Location = System::Drawing::Point(322, 45);
			this->preset1mButton->Name = L"preset1mButton";
			this->preset1mButton->Size = System::Drawing::Size(80, 26);
			this->preset1mButton->TabIndex = 5;
			this->preset1mButton->Tag = L"1000000";
			this->preset1mButton->Text = L"1 000 000";
			this->preset1mButton->UseVisualStyleBackColor = true;
			this->preset1mButton->Click += gcnew System::EventHandler(this, &GenerateForm::presetButton_Click);
			//
			// preset10mButton
			//
			this->preset10mButton->Location = System::Drawing::Point(408, 45);
			this->preset10mButton->Name = L"preset10mButton";
			this->preset10mButton->Size = System::Drawing::Size(80, 26);
			this->preset10mButton->TabIndex = 6;
			this->preset10mButton->Tag = L"10000000";
			this->preset10mButton->Text = L"10 000 000";
			this->preset10mButton->UseVisualStyleBackColor = true;
			this->preset10mButton->Click += gcnew System::EventHandler(this, &GenerateForm::presetButton_Click);
			//
			// noteLabel
			//
			this->noteLabel->Location = System::Drawing::Point(12, 82);
			this->noteLabel->Name = L"noteLabel";
			this->noteLabel->Size = System::Drawing::Size(476, 36);
			this->noteLabel->TabIndex = 7;
			this->noteLabel->Text = L"Each student gets 15 random homework scores and an exam score (1-10). A file with 10 000 000 students is about 600 MB.";
			//
			// okButton
			//
			this->okButton->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->okButton->Location = System::Drawing::Point(332, 127);
			this->okButton->Name = L"okButton";
			this->okButton->Size = System::Drawing::Size(75, 27);
			this->okButton->TabIndex = 8;
			this->okButton->Text = L"OK";
			this->okButton->UseVisualStyleBackColor = true;
			//
			// cancelButton
			//
			this->cancelButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->cancelButton->Location = System::Drawing::Point(413, 127);
			this->cancelButton->Name = L"cancelButton";
			this->cancelButton->Size = System::Drawing::Size(75, 27);
			this->cancelButton->TabIndex = 9;
			this->cancelButton->Text = L"Cancel";
			this->cancelButton->UseVisualStyleBackColor = true;
			//
			// GenerateForm
			//
			this->AcceptButton = this->okButton;
			this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->cancelButton;
			this->ClientSize = System::Drawing::Size(500, 166);
			this->Controls->Add(this->cancelButton);
			this->Controls->Add(this->okButton);
			this->Controls->Add(this->noteLabel);
			this->Controls->Add(this->preset10mButton);
			this->Controls->Add(this->preset1mButton);
			this->Controls->Add(this->preset100kButton);
			this->Controls->Add(this->preset10kButton);
			this->Controls->Add(this->presetLabel);
			this->Controls->Add(this->countBox);
			this->Controls->Add(this->countLabel);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"GenerateForm";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Generate test file";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->countBox))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void presetButton_Click(System::Object^ sender, System::EventArgs^ e)
	{
		Button^ button = safe_cast<Button^>(sender);
		this->countBox->Value = Decimal::Parse(safe_cast<String^>(button->Tag));
	}
	};
}
