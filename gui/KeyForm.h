#pragma once

namespace SD1Gui {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	/// <summary>
	/// Dialog for entering the encryption key (Key > Enter key...).
	/// </summary>
	public ref class KeyForm : public System::Windows::Forms::Form
	{
	public:
		// confirm = true asks for the key twice; used before encrypting, where a typing mistake
		// would make the encrypted file impossible to open.
		KeyForm(bool confirm)
		{
			InitializeComponent();
			this->confirm = confirm;
			if (!confirm)
			{
				int shift = this->confirmBox->Top - this->keyBox->Top;
				this->confirmLabel->Visible = false;
				this->confirmBox->Visible = false;
				this->showKeyBox->Top -= shift;
				this->okButton->Top -= shift;
				this->cancelButton->Top -= shift;
				this->ClientSize = System::Drawing::Size(this->ClientSize.Width, this->ClientSize.Height - shift);
			}
			UpdateOkButton();
		}

		// The key that was entered.
		property String^ Key
		{
			String^ get() { return this->keyBox->Text; }
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~KeyForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ infoLabel;
	private: System::Windows::Forms::Label^ keyLabel;
	private: System::Windows::Forms::TextBox^ keyBox;
	private: System::Windows::Forms::Label^ confirmLabel;
	private: System::Windows::Forms::TextBox^ confirmBox;
	private: System::Windows::Forms::CheckBox^ showKeyBox;
	private: System::Windows::Forms::Button^ okButton;
	private: System::Windows::Forms::Button^ cancelButton;

	private:
		bool confirm;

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
			this->infoLabel = (gcnew System::Windows::Forms::Label());
			this->keyLabel = (gcnew System::Windows::Forms::Label());
			this->keyBox = (gcnew System::Windows::Forms::TextBox());
			this->confirmLabel = (gcnew System::Windows::Forms::Label());
			this->confirmBox = (gcnew System::Windows::Forms::TextBox());
			this->showKeyBox = (gcnew System::Windows::Forms::CheckBox());
			this->okButton = (gcnew System::Windows::Forms::Button());
			this->cancelButton = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			//
			// infoLabel
			//
			this->infoLabel->Location = System::Drawing::Point(12, 9);
			this->infoLabel->Name = L"infoLabel";
			this->infoLabel->Size = System::Drawing::Size(380, 36);
			this->infoLabel->TabIndex = 0;
			this->infoLabel->Text = L"The key is used to encrypt and decrypt student files (AES-256). It is kept in memory only and is never saved.";
			//
			// keyLabel
			//
			this->keyLabel->AutoSize = true;
			this->keyLabel->Location = System::Drawing::Point(12, 58);
			this->keyLabel->Name = L"keyLabel";
			this->keyLabel->Size = System::Drawing::Size(29, 15);
			this->keyLabel->TabIndex = 1;
			this->keyLabel->Text = L"&Key:";
			//
			// keyBox
			//
			this->keyBox->Location = System::Drawing::Point(110, 55);
			this->keyBox->Name = L"keyBox";
			this->keyBox->Size = System::Drawing::Size(282, 23);
			this->keyBox->TabIndex = 2;
			this->keyBox->UseSystemPasswordChar = true;
			this->keyBox->TextChanged += gcnew System::EventHandler(this, &KeyForm::keyBox_TextChanged);
			//
			// confirmLabel
			//
			this->confirmLabel->AutoSize = true;
			this->confirmLabel->Location = System::Drawing::Point(12, 87);
			this->confirmLabel->Name = L"confirmLabel";
			this->confirmLabel->Size = System::Drawing::Size(77, 15);
			this->confirmLabel->TabIndex = 3;
			this->confirmLabel->Text = L"&Confirm key:";
			//
			// confirmBox
			//
			this->confirmBox->Location = System::Drawing::Point(110, 84);
			this->confirmBox->Name = L"confirmBox";
			this->confirmBox->Size = System::Drawing::Size(282, 23);
			this->confirmBox->TabIndex = 4;
			this->confirmBox->UseSystemPasswordChar = true;
			this->confirmBox->TextChanged += gcnew System::EventHandler(this, &KeyForm::keyBox_TextChanged);
			//
			// showKeyBox
			//
			this->showKeyBox->AutoSize = true;
			this->showKeyBox->Location = System::Drawing::Point(110, 114);
			this->showKeyBox->Name = L"showKeyBox";
			this->showKeyBox->Size = System::Drawing::Size(75, 19);
			this->showKeyBox->TabIndex = 5;
			this->showKeyBox->Text = L"&Show key";
			this->showKeyBox->UseVisualStyleBackColor = true;
			this->showKeyBox->CheckedChanged += gcnew System::EventHandler(this, &KeyForm::showKeyBox_CheckedChanged);
			//
			// okButton
			//
			this->okButton->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->okButton->Location = System::Drawing::Point(236, 143);
			this->okButton->Name = L"okButton";
			this->okButton->Size = System::Drawing::Size(75, 27);
			this->okButton->TabIndex = 6;
			this->okButton->Text = L"OK";
			this->okButton->UseVisualStyleBackColor = true;
			//
			// cancelButton
			//
			this->cancelButton->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->cancelButton->Location = System::Drawing::Point(317, 143);
			this->cancelButton->Name = L"cancelButton";
			this->cancelButton->Size = System::Drawing::Size(75, 27);
			this->cancelButton->TabIndex = 7;
			this->cancelButton->Text = L"Cancel";
			this->cancelButton->UseVisualStyleBackColor = true;
			//
			// KeyForm
			//
			this->AcceptButton = this->okButton;
			this->AutoScaleDimensions = System::Drawing::SizeF(7, 15);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->cancelButton;
			this->ClientSize = System::Drawing::Size(404, 182);
			this->Controls->Add(this->cancelButton);
			this->Controls->Add(this->okButton);
			this->Controls->Add(this->showKeyBox);
			this->Controls->Add(this->confirmBox);
			this->Controls->Add(this->confirmLabel);
			this->Controls->Add(this->keyBox);
			this->Controls->Add(this->keyLabel);
			this->Controls->Add(this->infoLabel);
			this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"KeyForm";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Encryption key";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void keyBox_TextChanged(System::Object^ sender, System::EventArgs^ e)
	{
		UpdateOkButton();
	}
	private: System::Void showKeyBox_CheckedChanged(System::Object^ sender, System::EventArgs^ e)
	{
		this->keyBox->UseSystemPasswordChar = !this->showKeyBox->Checked;
		this->confirmBox->UseSystemPasswordChar = !this->showKeyBox->Checked;
	}
	private: void UpdateOkButton()
	{
		bool entered = this->keyBox->TextLength > 0;
		bool matches = !this->confirm || String::Equals(this->keyBox->Text, this->confirmBox->Text, StringComparison::Ordinal);
		this->okButton->Enabled = entered && matches;
	}
	};
}
