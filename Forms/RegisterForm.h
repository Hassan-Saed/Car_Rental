// =============================================================================
// RegisterForm.h
// KEY POINTS:
// 1. Allows new customers to register
// 2. Hashes password using HashUtils and inserts into `Users` table
// 3. Inserts customer profile into `Customers` table
// =============================================================================

#pragma once

#include "../Data/Repositories/UserRepository.h"
#include "../Utils/HashUtils.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace System::Data;

namespace CarRentalSystem {
namespace Forms {

    public ref class RegisterForm : public Form {
    private:
        TextBox^ txtUsername;
        TextBox^ txtPassword;
        TextBox^ txtConfirm;
        TextBox^ txtFullName;
        TextBox^ txtPhone;
        TextBox^ txtNationalID;
        Button^ btnRegister;
        Button^ btnCancel;
        Label^ lblError;

    public:
        RegisterForm(void) {
            InitializeComponent();
            this->CenterToParent();
        }

    protected:
        ~RegisterForm() {
            if (components != nullptr) {
                delete components;
            }
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void) {
            this->txtUsername   = gcnew TextBox();
            this->txtPassword   = gcnew TextBox();
            this->txtConfirm    = gcnew TextBox();
            this->txtFullName   = gcnew TextBox();
            this->txtPhone      = gcnew TextBox();
            this->txtNationalID = gcnew TextBox();
            this->btnRegister   = gcnew Button();
            this->btnCancel     = gcnew Button();
            this->lblError      = gcnew Label();

            this->Text = L"Create New Account";
            this->Size = System::Drawing::Size(1280, 720);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->BackColor = Color::FromArgb(40, 40, 40); // Darker gray
            this->ForeColor = Color::White;

            Label^ lblTitle = gcnew Label();
            lblTitle->Text = L"CUSTOMER REGISTRATION";
            lblTitle->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, FontStyle::Bold);
            lblTitle->AutoSize = true;
            lblTitle->Location = Point(500, 50);

            // Row 1: Username
            Label^ lblUser = gcnew Label();
            lblUser->Text = L"Username:";
            lblUser->Font = gcnew System::Drawing::Font(L"Segoe UI", 11);
            lblUser->Location = Point(490, 120);
            lblUser->AutoSize = true;
            this->txtUsername->Location = Point(490, 145);
            this->txtUsername->Size = System::Drawing::Size(320, 35);
            this->txtUsername->Font = gcnew System::Drawing::Font(L"Segoe UI", 12);
            this->txtUsername->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;

            // Row 2: Full Name
            Label^ lblName = gcnew Label();
            lblName->Text = L"Full Name:";
            lblName->Font = gcnew System::Drawing::Font(L"Segoe UI", 11);
            lblName->Location = Point(490, 195);
            lblName->AutoSize = true;
            this->txtFullName->Location = Point(490, 220);
            this->txtFullName->Size = System::Drawing::Size(320, 35);
            this->txtFullName->Font = gcnew System::Drawing::Font(L"Segoe UI", 12);
            this->txtFullName->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;

            // Row 3: Phone
            Label^ lblPhone = gcnew Label();
            lblPhone->Text = L"Phone Number:";
            lblPhone->Font = gcnew System::Drawing::Font(L"Segoe UI", 11);
            lblPhone->Location = Point(490, 270);
            lblPhone->AutoSize = true;
            this->txtPhone->Location = Point(490, 295);
            this->txtPhone->Size = System::Drawing::Size(320, 35);
            this->txtPhone->Font = gcnew System::Drawing::Font(L"Segoe UI", 12);
            this->txtPhone->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;

            // Row 4: National ID
            Label^ lblNID = gcnew Label();
            lblNID->Text = L"National ID:";
            lblNID->Font = gcnew System::Drawing::Font(L"Segoe UI", 11);
            lblNID->Location = Point(490, 345);
            lblNID->AutoSize = true;
            this->txtNationalID->Location = Point(490, 370);
            this->txtNationalID->Size = System::Drawing::Size(320, 35);
            this->txtNationalID->Font = gcnew System::Drawing::Font(L"Segoe UI", 12);
            this->txtNationalID->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;

            // Row 5: Password
            Label^ lblPass = gcnew Label();
            lblPass->Text = L"Password:";
            lblPass->Font = gcnew System::Drawing::Font(L"Segoe UI", 11);
            lblPass->Location = Point(490, 420);
            lblPass->AutoSize = true;
            this->txtPassword->Location = Point(490, 445);
            this->txtPassword->Size = System::Drawing::Size(320, 35);
            this->txtPassword->Font = gcnew System::Drawing::Font(L"Segoe UI", 12);
            this->txtPassword->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->txtPassword->UseSystemPasswordChar = true;

            // Row 6: Confirm Password
            Label^ lblConfirm = gcnew Label();
            lblConfirm->Text = L"Confirm Password:";
            lblConfirm->Font = gcnew System::Drawing::Font(L"Segoe UI", 11);
            lblConfirm->Location = Point(490, 495);
            lblConfirm->AutoSize = true;
            this->txtConfirm->Location = Point(490, 520);
            this->txtConfirm->Size = System::Drawing::Size(320, 35);
            this->txtConfirm->Font = gcnew System::Drawing::Font(L"Segoe UI", 12);
            this->txtConfirm->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->txtConfirm->UseSystemPasswordChar = true;

            // Error Label
            this->lblError->Location = Point(490, 570);
            this->lblError->Size = System::Drawing::Size(320, 20);
            this->lblError->ForeColor = Color::Red;
            this->lblError->Text = L"";

            // Register Button
            this->btnRegister->Text = L"REGISTER";
            this->btnRegister->Location = Point(490, 600);
            this->btnRegister->Size = System::Drawing::Size(200, 45);
            this->btnRegister->BackColor = Color::FromArgb(0, 150, 255);
            this->btnRegister->FlatAppearance->BorderSize = 0;
            this->btnRegister->FlatStyle = FlatStyle::Flat;
            this->btnRegister->Font = gcnew System::Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            this->btnRegister->Click += gcnew EventHandler(this, &RegisterForm::btnRegister_Click);

            // Cancel Button
            this->btnCancel->Text = L"CANCEL";
            this->btnCancel->Location = Point(700, 600);
            this->btnCancel->Size = System::Drawing::Size(90, 45);
            this->btnCancel->BackColor = Color::DimGray;
            this->btnCancel->FlatAppearance->BorderSize = 0;
            this->btnCancel->FlatStyle = FlatStyle::Flat;
            this->btnCancel->Font = gcnew System::Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            this->btnCancel->Click += gcnew EventHandler(this, &RegisterForm::btnCancel_Click);

            this->Controls->Add(lblTitle);
            this->Controls->Add(lblUser); this->Controls->Add(txtUsername);
            this->Controls->Add(lblName); this->Controls->Add(txtFullName);
            this->Controls->Add(lblPhone); this->Controls->Add(txtPhone);
            this->Controls->Add(lblNID); this->Controls->Add(txtNationalID);
            this->Controls->Add(lblPass); this->Controls->Add(txtPassword);
            this->Controls->Add(lblConfirm); this->Controls->Add(txtConfirm);
            this->Controls->Add(lblError);
            this->Controls->Add(btnRegister);
            this->Controls->Add(btnCancel);
        }

        void btnCancel_Click(Object^ sender, EventArgs^ e) {
            this->Close(); // Return to Login Screen
        }

        void btnRegister_Click(Object^ sender, EventArgs^ e) {
            String^ user = txtUsername->Text->Trim();
            String^ name = txtFullName->Text->Trim();
            String^ nid = txtNationalID->Text->Trim();
            String^ pass = txtPassword->Text;
            String^ conf = txtConfirm->Text;

            if (String::IsNullOrEmpty(user) || String::IsNullOrEmpty(name) || 
                String::IsNullOrEmpty(nid) || String::IsNullOrEmpty(pass)) {
                lblError->Text = L"All fields are required."; return;
            }

            if (pass != conf) {
                lblError->Text = L"Passwords do not match."; return;
            }

            // Generate SHA256 Hash
            String^ passHash = Utils::HashUtils::ComputeSHA256(pass);

            try {
                int userId = Data::UserRepository::RegisterCustomer(
                    user, passHash, name, txtPhone->Text->Trim(), nid);

                if (userId > 0) {
                    MessageBox::Show(L"Account created! You can now log in.", L"Success");
                    this->Close();
                } else {
                    lblError->Text = L"Could not create account. Try a different username.";
                }
            } catch (Exception^) {
                lblError->Text = L"Username or National ID already exists.";
            }
        }
    };

}} // namespace CarRentalSystem::Forms
