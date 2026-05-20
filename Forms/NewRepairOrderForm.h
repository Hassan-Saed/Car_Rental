// =============================================================================
// NewRepairOrderForm.h
// KEY POINTS:
// 1. Allows admins to register a new repair job card in the workshop database.
// 2. Selects from existing customers and cars.
// =============================================================================

#pragma once

#include "../Data/Repositories/CarRepository.h"
#include "../Data/Repositories/CustomerRepository.h"
#include "../Data/Repositories/RepairRepository.h"
#include "../Models/Car.h"
#include "../Models/Customer.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

namespace CarRentalSystem {
namespace Forms {

    public ref class NewRepairOrderForm : public Form {
    private:
        ComboBox^ cbCustomer;
        ComboBox^ cbCar;
        ComboBox^ cbServiceType;
        TextBox^ txtDescription;
        NumericUpDown^ numEstimatedCost;
        Button^ btnSave;
        Button^ btnCancel;

        List<Models::Customer^>^ _customers;
        List<Models::Car^>^ _cars;

    public:
        NewRepairOrderForm() {
            InitializeComponent();
            LoadDropdownData();
            this->CenterToParent();
        }

    protected:
        ~NewRepairOrderForm() {
            if (components != nullptr) {
                delete components;
            }
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void) {
            this->cbCustomer        = gcnew ComboBox();
            this->cbCar             = gcnew ComboBox();
            this->cbServiceType     = gcnew ComboBox();
            this->txtDescription    = gcnew TextBox();
            this->numEstimatedCost  = gcnew NumericUpDown();
            this->btnSave           = gcnew Button();
            this->btnCancel         = gcnew Button();

            // Form settings
            this->Text = L"Create New Repair Order";
            this->Size = System::Drawing::Size(600, 620);
            this->BackColor = Color::FromArgb(30, 35, 45); // Matching sleek dark mode
            this->ForeColor = Color::White;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;

            // Form Title
            Label^ lblTitle = gcnew Label();
            lblTitle->Text = L"NEW REPAIR ORDER";
            lblTitle->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, FontStyle::Bold);
            lblTitle->ForeColor = Color::FromArgb(64, 180, 255);
            lblTitle->Location = Point(30, 20);
            lblTitle->AutoSize = true;

            int leftX = 30;
            int itemWidth = 520;

            // Customer selector
            AddLabel(L"Select Customer Profile:", leftX, 70);
            cbCustomer->Location = Point(leftX, 95);
            cbCustomer->Size = System::Drawing::Size(itemWidth, 25);
            cbCustomer->DropDownStyle = ComboBoxStyle::DropDownList;
            cbCustomer->BackColor = Color::FromArgb(45, 50, 65);
            cbCustomer->ForeColor = Color::White;
            cbCustomer->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(cbCustomer);

            // Car selector
            AddLabel(L"Select Vehicle:", leftX, 145);
            cbCar->Location = Point(leftX, 170);
            cbCar->Size = System::Drawing::Size(itemWidth, 25);
            cbCar->DropDownStyle = ComboBoxStyle::DropDownList;
            cbCar->BackColor = Color::FromArgb(45, 50, 65);
            cbCar->ForeColor = Color::White;
            cbCar->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(cbCar);

            // Service Type selector
            AddLabel(L"Service Specialty / Department:", leftX, 220);
            cbServiceType->Location = Point(leftX, 245);
            cbServiceType->Size = System::Drawing::Size(itemWidth, 25);
            cbServiceType->Items->AddRange(gcnew array<Object^>{
                L"Engine & Transmission Repair",
                L"Electrical & Battery Service",
                L"Body Work & Paint Job",
                L"Tires, Suspension & Brakes",
                L"Routine Maintenance & Oil Change",
                L"AC & Heating Diagnostics"
            });
            cbServiceType->SelectedIndex = 0;
            cbServiceType->DropDownStyle = ComboBoxStyle::DropDownList;
            cbServiceType->BackColor = Color::FromArgb(45, 50, 65);
            cbServiceType->ForeColor = Color::White;
            cbServiceType->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(cbServiceType);

            // Estimated Cost
            AddLabel(L"Estimated Preliminary Cost (EGP):", leftX, 295);
            numEstimatedCost->Location = Point(leftX, 320);
            numEstimatedCost->Size = System::Drawing::Size(itemWidth, 25);
            numEstimatedCost->Maximum = 10000000;
            numEstimatedCost->DecimalPlaces = 2;
            numEstimatedCost->BackColor = Color::FromArgb(45, 50, 65);
            numEstimatedCost->ForeColor = Color::White;
            numEstimatedCost->BorderStyle = BorderStyle::FixedSingle;
            numEstimatedCost->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(numEstimatedCost);

            // Description / Work Scope
            AddLabel(L"Scope of Work / Diagnostic Comments:", leftX, 370);
            txtDescription->Location = Point(leftX, 395);
            txtDescription->Size = System::Drawing::Size(itemWidth, 80);
            txtDescription->Multiline = true;
            txtDescription->BackColor = Color::FromArgb(45, 50, 65);
            txtDescription->ForeColor = Color::White;
            txtDescription->BorderStyle = BorderStyle::FixedSingle;
            txtDescription->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(txtDescription);

            // Save Button
            btnSave->Text = L"CREATE WORKSHOP ORDER";
            btnSave->Location = Point(leftX, 500);
            btnSave->Size = System::Drawing::Size(250, 45);
            btnSave->BackColor = Color::MediumSeaGreen;
            btnSave->ForeColor = Color::White;
            btnSave->FlatStyle = FlatStyle::Flat;
            btnSave->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            btnSave->Click += gcnew EventHandler(this, &NewRepairOrderForm::btnSave_Click);
            btnSave->Cursor = Cursors::Hand;

            // Cancel Button
            btnCancel->Text = L"CANCEL";
            btnCancel->Location = Point(leftX + 270, 500);
            btnCancel->Size = System::Drawing::Size(250, 45);
            btnCancel->BackColor = Color::FromArgb(200, 70, 70);
            btnCancel->ForeColor = Color::White;
            btnCancel->FlatStyle = FlatStyle::Flat;
            btnCancel->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            btnCancel->Click += gcnew EventHandler(this, &NewRepairOrderForm::btnCancel_Click);
            btnCancel->Cursor = Cursors::Hand;

            this->Controls->Add(lblTitle);
            this->Controls->Add(btnSave);
            this->Controls->Add(btnCancel);
        }

        void AddLabel(String^ text, int x, int y) {
            Label^ lbl = gcnew Label();
            lbl->Text = text;
            lbl->Location = Point(x, y);
            lbl->Font = gcnew System::Drawing::Font(L"Segoe UI", 10, FontStyle::Bold);
            lbl->ForeColor = Color::FromArgb(200, 210, 225);
            lbl->AutoSize = true;
            this->Controls->Add(lbl);
        }

        void LoadDropdownData() {
            try {
                // Fetch customers
                _customers = Data::CustomerRepository::GetAll();
                for each (Models::Customer^ customer in _customers) {
                    cbCustomer->Items->Add(customer->FullName + L" [ID: " + customer->NationalID + L"]");
                }
                if (cbCustomer->Items->Count > 0) cbCustomer->SelectedIndex = 0;

                // Fetch cars
                _cars = Data::CarRepository::Search(L"All", L"");
                for each (Models::Car^ car in _cars) {
                    cbCar->Items->Add(car->Brand + L" " + car->Model + L" (" + car->CarYear + L") [" + car->PlateNo + L"]");
                }
                if (cbCar->Items->Count > 0) cbCar->SelectedIndex = 0;

            } catch (Exception^ ex) {
                MessageBox::Show(L"Failed to query database dropdown content: " + ex->Message, L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void btnSave_Click(Object^ sender, EventArgs^ e) {
            if (cbCustomer->SelectedIndex < 0 || cbCar->SelectedIndex < 0) {
                MessageBox::Show(L"You must select a valid Customer and Vehicle.", L"Validation Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            int customerId = _customers[cbCustomer->SelectedIndex]->CustomerID;
            int carId      = _cars[cbCar->SelectedIndex]->CarID;
            String^ svc    = cbServiceType->SelectedItem->ToString();
            String^ desc   = txtDescription->Text->Trim();
            double est     = Convert::ToDouble(numEstimatedCost->Value);

            if (String::IsNullOrEmpty(desc)) {
                MessageBox::Show(L"Please enter the diagnostic scope or comments.", L"Validation Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            int newOrderId = Data::RepairRepository::Create(customerId, carId, svc, desc, est);

            if (newOrderId > 0) {
                // Update car status to under_repair
                Data::CarRepository::UpdateStatus(carId, Models::CarStatus::UnderRepair);

                MessageBox::Show(L"Workshop repair job successfully created! (Order ID: " + newOrderId + L")", L"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
                this->DialogResult = System::Windows::Forms::DialogResult::OK;
                this->Close();
            } else {
                MessageBox::Show(L"Failed to register the repair order in the database.", L"Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void btnCancel_Click(Object^ sender, EventArgs^ e) {
            this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            this->Close();
        }
    };

}} // namespace CarRentalSystem::Forms
