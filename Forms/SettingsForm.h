// =============================================================================
// SettingsForm.h
// KEY POINTS:
// 1. App configuration (Company info, Database tests)
// 2. Admin access only
// =============================================================================

#pragma once

#include "../Data/Repositories/SettingsRepository.h"
#include "../Models/Setting.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

namespace CarRentalSystem {
namespace Forms {

    public ref class SettingsForm : public Form {
    private:
        TextBox^ txtCompany;
        TextBox^ txtPhone;
        TextBox^ txtAddress;
        Button^ btnSave;
        
    public:
        SettingsForm() {
            InitializeComponent();
            LoadSettings();
            this->CenterToParent();
        }

    protected:
        ~SettingsForm() {
            if (components != nullptr) {
                delete components;
            }
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void) {
            this->txtCompany = gcnew TextBox();
            this->txtPhone   = gcnew TextBox();
            this->txtAddress = gcnew TextBox();
            this->btnSave    = gcnew Button();

            this->Text = L"System Settings";
            this->Size = System::Drawing::Size(1280, 720);
            this->BackColor = Color::White;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;

            Label^ lblTitle = gcnew Label();
            lblTitle->Text = L"GENERAL SETTINGS";
            lblTitle->Font = gcnew System::Drawing::Font(L"Segoe UI", 14, FontStyle::Bold);
            lblTitle->Location = Point(30, 20);
            lblTitle->AutoSize = true;

            int y = 70;

            AddField(L"Company Name:", txtCompany, y);
            AddField(L"Company Phone:", txtPhone, y);
            AddField(L"Company Address:", txtAddress, y);

            btnSave->Text = L"SAVE CHANGES";
            btnSave->Location = Point(30, y + 20);
            btnSave->Size = System::Drawing::Size(320, 40);
            btnSave->BackColor = Color::MediumSeaGreen;
            btnSave->ForeColor = Color::White;
            btnSave->FlatStyle = FlatStyle::Flat;
            btnSave->Click += gcnew EventHandler(this, &SettingsForm::btnSave_Click);

            this->Controls->Add(lblTitle);
            this->Controls->Add(btnSave);
        }

    private:
        void AddField(String^ labelText, TextBox^ tb, int% y) {
            Label^ lbl = gcnew Label();
            lbl->Text = labelText;
            lbl->Location = Point(30, y);
            lbl->AutoSize = true;

            tb->Location = Point(30, y + 20);
            tb->Size = System::Drawing::Size(320, 25);
            tb->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);

            this->Controls->Add(lbl);
            this->Controls->Add(tb);
            y += 60;
        }

        void LoadSettings() {
            auto settings = Data::SettingsRepository::GetAll();
            if (settings->ContainsKey(Models::AppSettings::CompanyName))
                txtCompany->Text = settings[Models::AppSettings::CompanyName];
            if (settings->ContainsKey(Models::AppSettings::CompanyPhone))
                txtPhone->Text = settings[Models::AppSettings::CompanyPhone];
            if (settings->ContainsKey(Models::AppSettings::CompanyAddress))
                txtAddress->Text = settings[Models::AppSettings::CompanyAddress];
        }

        void btnSave_Click(Object^ sender, EventArgs^ e) {
            Data::SettingsRepository::Set(Models::AppSettings::CompanyName, txtCompany->Text);
            Data::SettingsRepository::Set(Models::AppSettings::CompanyPhone, txtPhone->Text);
            Data::SettingsRepository::Set(Models::AppSettings::CompanyAddress, txtAddress->Text);

            MessageBox::Show(L"Settings saved successfully.", L"Success");
            this->Close();
        }
    };

}} // namespace CarRentalSystem::Forms
