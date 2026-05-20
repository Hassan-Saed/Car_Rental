// =============================================================================
// RentalForm.h
// KEY POINTS:
// 1. Calculates pricing based on selected dates
// 2. Inserts rental contract into `Rentals` table
// 3. Updates `Cars` status to 'rented'
// =============================================================================

#pragma once

#include "../Data/Repositories/CarRepository.h"
#include "../Data/Repositories/CustomerRepository.h"
#include "../Data/Repositories/RentalRepository.h"
#include "../Data/Repositories/TransactionRepository.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

namespace CarRentalSystem {
namespace Forms {

    public ref class RentalForm : public Form {
    private:
        int _carId;
        int _userId;
        String^ _role;
        double _dailyRate;

        DateTimePicker^ dtpStart;
        DateTimePicker^ dtpEnd;
        Label^ lblTotalCost;
        Button^ btnConfirm;

    public:
        RentalForm(int carId, int userId, String^ role) {
            _carId = carId;
            _userId = userId;
            _role = role;
            InitializeComponent();
            LoadCarRate();
            CalculateTotal();
            this->CenterToParent();
        }

    protected:
        ~RentalForm() {
            if (components != nullptr) {
                delete components;
            }
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void) {
            this->dtpStart     = gcnew DateTimePicker();
            this->dtpEnd       = gcnew DateTimePicker();
            this->lblTotalCost = gcnew Label();
            this->btnConfirm   = gcnew Button();

            this->Text = L"Rent Car";
            this->Size = System::Drawing::Size(1280, 720);
            this->BackColor = Color::White;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;

            Label^ lblTitle = gcnew Label();
            lblTitle->Text = L"RENTAL DETAILS";
            lblTitle->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, FontStyle::Bold);
            lblTitle->Location = Point(30, 20);
            lblTitle->AutoSize = true;

            // Start Date
            Label^ lblStart = gcnew Label();
            lblStart->Text = L"Start Date:";
            lblStart->Location = Point(30, 80);
            lblStart->AutoSize = true;

            dtpStart->Location = Point(30, 100);
            dtpStart->Size = System::Drawing::Size(320, 25);
            dtpStart->MinDate = DateTime::Today;
            dtpStart->ValueChanged += gcnew EventHandler(this, &RentalForm::DateChanged);

            // End Date
            Label^ lblEnd = gcnew Label();
            lblEnd->Text = L"End Date:";
            lblEnd->Location = Point(30, 140);
            lblEnd->AutoSize = true;

            dtpEnd->Location = Point(30, 160);
            dtpEnd->Size = System::Drawing::Size(320, 25);
            dtpEnd->MinDate = DateTime::Today.AddDays(1);
            dtpEnd->ValueChanged += gcnew EventHandler(this, &RentalForm::DateChanged);

            // Total Cost
            lblTotalCost->Text = L"Total Cost: 0 EGP";
            lblTotalCost->Font = gcnew System::Drawing::Font(L"Segoe UI", 12, FontStyle::Bold);
            lblTotalCost->ForeColor = Color::RoyalBlue;
            lblTotalCost->Location = Point(30, 210);
            lblTotalCost->AutoSize = true;

            // Confirm
            btnConfirm->Text = L"CONFIRM RENTAL";
            btnConfirm->Location = Point(30, 250);
            btnConfirm->Size = System::Drawing::Size(320, 40);
            btnConfirm->BackColor = Color::RoyalBlue;
            btnConfirm->ForeColor = Color::White;
            btnConfirm->FlatStyle = FlatStyle::Flat;
            btnConfirm->Font = gcnew System::Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            btnConfirm->Click += gcnew EventHandler(this, &RentalForm::btnConfirm_Click);

            this->Controls->Add(lblTitle);
            this->Controls->Add(lblStart);
            this->Controls->Add(dtpStart);
            this->Controls->Add(lblEnd);
            this->Controls->Add(dtpEnd);
            this->Controls->Add(lblTotalCost);
            this->Controls->Add(btnConfirm);
        }

        void LoadCarRate() {
            _dailyRate = Data::CarRepository::GetDailyRate(_carId);
        }

        void DateChanged(Object^ sender, EventArgs^ e) {
            CalculateTotal();
        }

        double CalculateTotal() {
            TimeSpan ts = dtpEnd->Value - dtpStart->Value;
            int days = (int)Math::Max(1.0, ts.TotalDays); // Minimum 1 day rent
            double total = days * _dailyRate;
            
            lblTotalCost->Text = L"Total Cost Overview:\n" + days + L" day(s) x " + _dailyRate + L" EGP = " + total + L" EGP";
            return total;
        }

        void btnConfirm_Click(Object^ sender, EventArgs^ e) {
            if (dtpEnd->Value <= dtpStart->Value) {
                MessageBox::Show(L"End date must be after Start date.");
                return;
            }

            double total = CalculateTotal();

            int custId = Data::CustomerRepository::GetCustomerIdByUserId(_userId);
            if (custId < 0) {
                MessageBox::Show(L"Customer profile not found!");
                return;
            }

            int rentalId = Data::RentalRepository::Create(
                custId, _carId, dtpStart->Value, dtpEnd->Value, total);

            Data::CarRepository::UpdateStatus(_carId, Models::CarStatus::Rented);

            if (rentalId > 0) {
                Data::TransactionRepository::Create(
                    custId, rentalId, Models::TransactionType::Rental, total);
            }

            MessageBox::Show(L"Successfully rented!" , L"Success");
            this->Close();
        }
    };

}} // namespace CarRentalSystem::Forms
