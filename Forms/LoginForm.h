// =============================================================================
// LoginForm.h
// KEY POINTS:
// 1. First form shown to the user
// 2. authenticates against MySQL (Users table)
// 3. Hides itself on success, delegates to DashboardForm (or Main MDI)
// 4. English comments as requested
// =============================================================================

#pragma once

#include "../Data/Repositories/UserRepository.h"
#include "../Utils/HashUtils.h"
#include "../Utils/ImageUtils.h"

// Forward declaration of RegisterForm/DashboardForm to avoid circular includes
namespace CarRentalSystem {
namespace Forms {
    ref class RegisterForm;
    ref class DashboardForm;
}}

#include "RegisterForm.h"
#include "DashboardForm.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace System::Data;

namespace CarRentalSystem {
namespace Forms {

    public ref class LoginForm : public Form {
    private:
        TextBox^ txtUsername;
        TextBox^ txtPassword;
        Button^ btnLogin;
        Label^ lblError;
        LinkLabel^ linkRegister;

    public:
        LoginForm(void) {
            InitializeComponent();
            this->CenterToScreen();
        }

    protected:
        ~LoginForm() {
            if (components != nullptr) {
                delete components;
            }
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void) {
            this->txtUsername  = gcnew TextBox();
            this->txtPassword  = gcnew TextBox();
            this->btnLogin     = gcnew Button();
            this->lblError     = gcnew Label();
            this->linkRegister = gcnew LinkLabel();

            // Form settings
            this->Text = L"System Login - Section Drive";
            this->Size = System::Drawing::Size(1280, 720);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;

            // Adding Background Image
            this->BackgroundImage = Utils::ImageUtils::LoadSafeImage(L"CarRentalSystem\\\\login_image.png");
            this->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Stretch;
            
            // If background fails to load, fallback to a nice dark grayish-blue
            this->BackColor = Color::FromArgb(30, 36, 43); 

            // Load Window Icon (Favicon)
            Image^ iconImg = Utils::ImageUtils::LoadSafeImage(L"User Icons\\\\user_01.png");
            if (iconImg != nullptr) {
                this->Icon = System::Drawing::Icon::FromHandle(((Bitmap^)iconImg)->GetHicon());
            }

            // Initialize Header Panel wrapper to make logo stand out
            Panel^ pnlWrapper = gcnew Panel();
            pnlWrapper->BackColor = Color::FromArgb(200, 20, 20, 20); // semi-transparent wrapper attempt
            pnlWrapper->Size = System::Drawing::Size(440, 520);
            pnlWrapper->Location = Point(420, 100);
            pnlWrapper->BorderStyle = System::Windows::Forms::BorderStyle::None;
            // Note: WinForms doesn't support true ARGB opacity well on standard panels, 
            // so we'll just design elements with Transparent BackColor where possible.

            // Header UI / Logo
            Label^ lblTitle = gcnew Label();
            lblTitle->Text = L"SECTION DRIVE";
            lblTitle->Font = gcnew System::Drawing::Font(L"Segoe UI", 32, FontStyle::Bold);
            lblTitle->ForeColor = Color::FromArgb(64, 180, 255); // Brighter Light Blue
            lblTitle->BackColor = Color::Transparent;
            lblTitle->AutoSize = true;
            lblTitle->Location = Point(480, 140);

            // Username
            Label^ lblUser = gcnew Label();
            lblUser->Text = L"USERNAME:";
            lblUser->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            lblUser->ForeColor = Color::White;
            lblUser->BackColor = Color::Transparent;
            lblUser->Location = Point(480, 290);
            lblUser->AutoSize = true;
            
            this->txtUsername->Location = Point(480, 315);
            this->txtUsername->Size = System::Drawing::Size(320, 40);
            this->txtUsername->Font = gcnew System::Drawing::Font(L"Segoe UI", 16);
            this->txtUsername->BackColor = Color::FromArgb(240, 240, 240);
            this->txtUsername->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;

            // Password
            Label^ lblPass = gcnew Label();
            lblPass->Text = L"PASSWORD:";
            lblPass->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            lblPass->ForeColor = Color::White;
            lblPass->BackColor = Color::Transparent;
            lblPass->Location = Point(480, 365);
            lblPass->AutoSize = true;

            this->txtPassword->Location = Point(480, 390);
            this->txtPassword->Size = System::Drawing::Size(320, 40);
            this->txtPassword->Font = gcnew System::Drawing::Font(L"Segoe UI", 16);
            this->txtPassword->BackColor = Color::FromArgb(240, 240, 240);
            this->txtPassword->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->txtPassword->UseSystemPasswordChar = true;

            // Error Label
            this->lblError->Location = Point(480, 440);
            this->lblError->Size = System::Drawing::Size(320, 20);
            this->lblError->BackColor = Color::Transparent;
            this->lblError->ForeColor = Color::OrangeRed;
            this->lblError->Font = gcnew System::Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            this->lblError->Text = L"";

            // Login Button
            this->btnLogin->Text = L"S I G N   I N";
            this->btnLogin->Location = Point(480, 470);
            this->btnLogin->Size = System::Drawing::Size(320, 50);
            this->btnLogin->BackColor = Color::FromArgb(0, 120, 215);
            this->btnLogin->ForeColor = Color::White;
            this->btnLogin->FlatAppearance->BorderSize = 0;
            this->btnLogin->FlatStyle = FlatStyle::Flat;
            this->btnLogin->Font = gcnew System::Drawing::Font(L"Segoe UI", 13, FontStyle::Bold);
            this->btnLogin->Cursor = Cursors::Hand;
            this->btnLogin->Click += gcnew EventHandler(this, &LoginForm::btnLogin_Click);

            // Register Link
            this->linkRegister->Text = L"CREATE NEW ACCOUNT";
            this->linkRegister->Location = Point(540, 540);
            this->linkRegister->AutoSize = true;
            this->linkRegister->BackColor = Color::Transparent;
            this->linkRegister->LinkColor = Color::FromArgb(100, 200, 255);
            this->linkRegister->Font = gcnew System::Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            this->linkRegister->LinkClicked += gcnew LinkLabelLinkClickedEventHandler(this, &LoginForm::linkRegister_Click);

            // Add Controls
            this->Controls->Add(lblTitle);
            this->Controls->Add(lblUser);
            this->Controls->Add(this->txtUsername);
            this->Controls->Add(lblPass);
            this->Controls->Add(this->txtPassword);
            this->Controls->Add(this->lblError);
            this->Controls->Add(this->btnLogin);
            this->Controls->Add(this->linkRegister);
        }

        void btnLogin_Click(Object^ sender, EventArgs^ e) {
            String^ user = txtUsername->Text->Trim();
            String^ pass = txtPassword->Text;

            if (String::IsNullOrEmpty(user) || String::IsNullOrEmpty(pass)) {
                lblError->Text = L"Please fill in all fields.";
                return;
            }

            Models::User^ account = Data::UserRepository::FindByUsername(user);

            if (account != nullptr) {
                if (Utils::HashUtils::VerifyHash(pass, account->PasswordHash)) {
                    int userId = account->UserID;
                    String^ role = account->Role;
                    
                    // Success! Hide login, open dashboard
                    this->Hide();
                    MessageBox::Show(L"Welcome back, " + user + L"!", L"Login Success");
                    
                    DashboardForm^ dashboard = gcnew DashboardForm(userId, role);
                    dashboard->ShowDialog();
                    this->Close(); // close login after dashboard exits
                } else {
                    lblError->Text = L"Invalid username or password.";
                }
            } else {
                lblError->Text = L"Invalid username or password.";
            }
        }

        void linkRegister_Click(Object^ sender, LinkLabelLinkClickedEventArgs^ e) {
            RegisterForm^ reg = gcnew RegisterForm();
            this->Hide();
            reg->ShowDialog();
            this->Show(); // Show login again when closed
        }
    };

}} // namespace CarRentalSystem::Forms
