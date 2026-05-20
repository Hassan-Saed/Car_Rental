// =============================================================================
// CarDetailForm.h
// KEY POINTS:
// 1. Shows full details of a single selected car
// 2. Provides options to "Rent Now" or "Buy Now" based on car ListingType
// =============================================================================

#pragma once

#include "../Data/Repositories/CarRepository.h"
#include "../Data/Repositories/CustomerRepository.h"
#include "../Data/Repositories/TransactionRepository.h"
#include "../Utils/ImageUtils.h"
#include "RentalForm.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

namespace CarRentalSystem {
namespace Forms {

    public ref class CarDetailForm : public Form {
    private:
        int _userId;
        String^ _role;
        int _carId;

        PictureBox^ pbCar;
        Label^ lblTitle;
        Label^ lblDetails;
        Button^ btnRent;
        Button^ btnBuy;

    public:
        CarDetailForm(int carId, int userId, String^ role) {
            _carId = carId;
            _userId = userId;
            _role = role;
            InitializeComponent();
            LoadCarDetails();
            this->CenterToParent();
        }

    protected:
        ~CarDetailForm() {
            if (components != nullptr) {
                delete components;
            }
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void) {
            this->pbCar     = gcnew PictureBox();
            this->lblTitle  = gcnew Label();
            this->lblDetails= gcnew Label();
            this->btnRent   = gcnew Button();
            this->btnBuy    = gcnew Button();

            this->Text = L"Car Details";
            this->Size = System::Drawing::Size(1280, 720);
            this->BackColor = Color::White;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;

            // Image
            pbCar->Location = Point(20, 20);
            pbCar->Size = System::Drawing::Size(300, 200);
            pbCar->SizeMode = PictureBoxSizeMode::Zoom;
            pbCar->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;

            // Title
            lblTitle->Location = Point(340, 20);
            lblTitle->AutoSize = true;
            lblTitle->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, FontStyle::Bold);

            // Details mapping
            lblDetails->Location = Point(340, 60);
            lblDetails->AutoSize = true;
            lblDetails->Font = gcnew System::Drawing::Font(L"Segoe UI", 11);
            lblDetails->Height = 200;

            // Action Buttons
            btnRent->Text = L"RENT THIS CAR";
            btnRent->Location = Point(20, 400);
            btnRent->Size = System::Drawing::Size(200, 40);
            btnRent->BackColor = Color::RoyalBlue;
            btnRent->ForeColor = Color::White;
            btnRent->FlatStyle = FlatStyle::Flat;
            btnRent->Font = gcnew System::Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            btnRent->Visible = false;
            btnRent->Click += gcnew EventHandler(this, &CarDetailForm::btnRent_Click);

            btnBuy->Text = L"BUY THIS CAR";
            btnBuy->Location = Point(240, 400);
            btnBuy->Size = System::Drawing::Size(200, 40);
            btnBuy->BackColor = Color::MediumSeaGreen;
            btnBuy->ForeColor = Color::White;
            btnBuy->FlatStyle = FlatStyle::Flat;
            btnBuy->Font = gcnew System::Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            btnBuy->Visible = false;
            btnBuy->Click += gcnew EventHandler(this, &CarDetailForm::btnBuy_Click);

            this->Controls->Add(pbCar);
            this->Controls->Add(lblTitle);
            this->Controls->Add(lblDetails);
            this->Controls->Add(btnRent);
            this->Controls->Add(btnBuy);
        }

        void LoadCarDetails() {
            Models::Car^ car = Data::CarRepository::GetById(_carId);
            if (car == nullptr) return;

            lblTitle->Text = car->GetFullName();
            Image^ img = Utils::ImageUtils::LoadSafeImage(car->ImagePath);
            if (img != nullptr) pbCar->Image = img;

            String^ details = L"";
            details += L"Plate: " + car->PlateNo + L"\n";
            if (!String::IsNullOrEmpty(car->VIN))
                details += L"VIN: " + car->VIN + L"\n";
            details += L"Category: " + car->Category + L"\n";
            details += L"Color: " + car->Color + L"\n";
            details += L"Fuel Type: " + car->FuelType + L"\n";
            details += L"Transmission: " + car->Transmission + L"\n";
            details += L"Mileage: " + car->Mileage + L" KM\n";
            details += L"Status: " + car->Status + L"\n\n";

            if (Models::CarListingType::SupportsRental(car->ListingType)) {
                details += L"Daily Rate: " + car->DailyRate + L" EGP\n";
                btnRent->Visible = car->CanRent();
            }
            if (Models::CarListingType::SupportsSale(car->ListingType)) {
                details += L"Sale Price: " + car->SalePrice + L" EGP\n";
                btnBuy->Visible = car->CanBuy();
            }

            details += L"\n" + car->Description;
            lblDetails->Text = details;
        }

        void btnRent_Click(Object^ sender, EventArgs^ e) {
            RentalForm^ rf = gcnew RentalForm(_carId, _userId, _role);
            this->Hide();
            rf->ShowDialog();
            this->Close(); // Close details when returning
        }

        void btnBuy_Click(Object^ sender, EventArgs^ e) {
            String^ msg = L"Confirm purchasing this vehicle?\n\nThis will mark the car as SOLD and create a financial record.";
            if (MessageBox::Show(msg, L"Confirm Purchase", MessageBoxButtons::YesNo) == System::Windows::Forms::DialogResult::Yes) {
                Data::CarRepository::UpdateStatus(_carId, Models::CarStatus::Sold);

                int custId = Data::CustomerRepository::GetCustomerIdByUserId(_userId);
                if (custId > 0) {
                    Models::Car^ car = Data::CarRepository::GetById(_carId);
                    double amount = car != nullptr ? car->SalePrice : 0;
                    Data::TransactionRepository::Create(
                        custId, _carId, Models::TransactionType::Sale, amount);
                }

                MessageBox::Show(L"Purchase initiated! Outstanding balance awaits in Transactions panel.", L"Success");
                this->Close();
            }
        }
    };

}} // namespace CarRentalSystem::Forms
