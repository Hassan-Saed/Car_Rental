// =============================================================================
// CustomerProfileForm.h
// KEY POINTS:
// 1. Shows a customer's personal data
// 2. Can be expanded to show history tabs in the future
// =============================================================================

#pragma once

#include "../Data/Repositories/CustomerRepository.h"
#include "../Utils/ImageUtils.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

namespace CarRentalSystem {
namespace Forms {

    public ref class CustomerProfileForm : public Form {
    private:
        int _userId;
        String^ _role;

        Label^ lblProfileData;
        PictureBox^ pbAvatar;

    public:
        CustomerProfileForm(int userId, String^ role) {
            _userId = userId;
            _role = role;
            InitializeComponent();
            LoadProfile();
            this->CenterToParent();
        }

    protected:
        ~CustomerProfileForm() {
            if (components != nullptr) {
                delete components;
            }
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void) {
            this->lblProfileData = gcnew Label();
            this->pbAvatar = gcnew PictureBox();

            this->Text = L"My Profile";
            this->Size = System::Drawing::Size(1280, 720);
            this->BackColor = Color::White;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;

            Label^ lblTitle = gcnew Label();
            lblTitle->Text = L"CUSTOMER PROFILE";
            lblTitle->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, FontStyle::Bold);
            lblTitle->Location = Point(20, 20);
            lblTitle->AutoSize = true;

            this->pbAvatar->Location = Point(20, 60);
            this->pbAvatar->Size = System::Drawing::Size(120, 120);
            this->pbAvatar->SizeMode = PictureBoxSizeMode::Zoom;
            this->pbAvatar->Image = Utils::ImageUtils::LoadSafeImage(L"User Icons\\\\user_01.png");

            this->lblProfileData->Location = Point(160, 60);
            this->lblProfileData->AutoSize = true;
            this->lblProfileData->Font = gcnew System::Drawing::Font(L"Segoe UI", 12);

            this->Controls->Add(lblTitle);
            this->Controls->Add(this->pbAvatar);
            this->Controls->Add(this->lblProfileData);
        }

        void LoadProfile() {
            Models::Customer^ profile = Data::CustomerRepository::GetByUserId(_userId);
            if (profile != nullptr) {
                String^ output = L"";
                output += L"Name: " + profile->FullName + L"\n\n";
                output += L"Username: " + profile->Username + L"\n\n";
                output += L"Phone: " + profile->Phone + L"\n\n";
                output += L"National ID: " + profile->NationalID + L"\n\n";
                output += L"Email: " + profile->Email + L"\n\n";
                output += L"License: " + profile->LicenseNo + L"\n\n";
                output += L"Loyalty Points: " + profile->Points + L"\n\n";
                output += L"Member Since: " + profile->CreatedAt.ToString(L"MMMM yyyy");
                lblProfileData->Text = output;
            } else {
                lblProfileData->Text = L"Profile data not found.\nThis features is for Customers.";
            }
        }
    };

}} // namespace CarRentalSystem::Forms
