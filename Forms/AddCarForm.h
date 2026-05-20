// =============================================================================
// AddCarForm.h
// KEY POINTS:
// 1. Allows admins to add new cars to the showroom.
// 2. Performs validation on fields before calling CarRepository::Insert.
// =============================================================================

#pragma once

#include "../Data/Repositories/CarRepository.h"
#include "../Models/Car.h"
#include "../Models/Enums.h"
#include "../Utils/ImageUtils.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

namespace CarRentalSystem {
namespace Forms {

    public ref class AddCarForm : public Form {
    private:
        TextBox^ txtBrand;
        TextBox^ txtModel;
        NumericUpDown^ numYear;
        TextBox^ txtColor;
        TextBox^ txtPlateNo;
        TextBox^ txtVIN;
        ComboBox^ cbCategory;
        ComboBox^ cbListingType;
        NumericUpDown^ numDailyRate;
        NumericUpDown^ numSalePrice;
        TextBox^ txtImagePath;
        Button^ btnBrowseImage;
        NumericUpDown^ numMileage;
        ComboBox^ cbFuelType;
        ComboBox^ cbTransmission;
        TextBox^ txtDescription;
        Button^ btnSave;
        Button^ btnCancel;

    public:
        AddCarForm() {
            InitializeComponent();
            this->CenterToParent();
        }

    protected:
        ~AddCarForm() {
            if (components != nullptr) {
                delete components;
            }
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void) {
            this->txtBrand        = gcnew TextBox();
            this->txtModel        = gcnew TextBox();
            this->numYear         = gcnew NumericUpDown();
            this->txtColor        = gcnew TextBox();
            this->txtPlateNo      = gcnew TextBox();
            this->txtVIN          = gcnew TextBox();
            this->cbCategory      = gcnew ComboBox();
            this->cbListingType   = gcnew ComboBox();
            this->numDailyRate    = gcnew NumericUpDown();
            this->numSalePrice    = gcnew NumericUpDown();
            this->txtImagePath    = gcnew TextBox();
            this->btnBrowseImage  = gcnew Button();
            this->numMileage      = gcnew NumericUpDown();
            this->cbFuelType      = gcnew ComboBox();
            this->cbTransmission  = gcnew ComboBox();
            this->txtDescription  = gcnew TextBox();
            this->btnSave         = gcnew Button();
            this->btnCancel       = gcnew Button();

            // Form settings
            this->Text = L"Add New Showroom Vehicle";
            this->Size = System::Drawing::Size(680, 800);
            this->BackColor = Color::FromArgb(30, 35, 45); // Sleek modern dark mode
            this->ForeColor = Color::White;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;

            // Form Title
            Label^ lblTitle = gcnew Label();
            lblTitle->Text = L"ADD NEW VEHICLE";
            lblTitle->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, FontStyle::Bold);
            lblTitle->ForeColor = Color::FromArgb(64, 180, 255); // Brighter light blue
            lblTitle->Location = Point(30, 20);
            lblTitle->AutoSize = true;

            int leftColX = 30;
            int rightColX = 350;
            int itemWidth = 280;

            // Brand
            AddLabel(L"Brand:", leftColX, 70);
            txtBrand->Location = Point(leftColX, 95);
            txtBrand->Size = System::Drawing::Size(itemWidth, 25);
            txtBrand->BackColor = Color::FromArgb(45, 50, 65);
            txtBrand->ForeColor = Color::White;
            txtBrand->BorderStyle = BorderStyle::FixedSingle;
            txtBrand->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(txtBrand);

            // Model
            AddLabel(L"Model Name:", rightColX, 70);
            txtModel->Location = Point(rightColX, 95);
            txtModel->Size = System::Drawing::Size(itemWidth, 25);
            txtModel->BackColor = Color::FromArgb(45, 50, 65);
            txtModel->ForeColor = Color::White;
            txtModel->BorderStyle = BorderStyle::FixedSingle;
            txtModel->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(txtModel);

            // Year
            AddLabel(L"Year:", leftColX, 140);
            numYear->Location = Point(leftColX, 165);
            numYear->Size = System::Drawing::Size(itemWidth, 25);
            numYear->Minimum = 1980;
            numYear->Maximum = 2030;
            numYear->Value = DateTime::Now.Year;
            numYear->BackColor = Color::FromArgb(45, 50, 65);
            numYear->ForeColor = Color::White;
            numYear->BorderStyle = BorderStyle::FixedSingle;
            numYear->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(numYear);

            // Color
            AddLabel(L"Color:", rightColX, 140);
            txtColor->Location = Point(rightColX, 165);
            txtColor->Size = System::Drawing::Size(itemWidth, 25);
            txtColor->BackColor = Color::FromArgb(45, 50, 65);
            txtColor->ForeColor = Color::White;
            txtColor->BorderStyle = BorderStyle::FixedSingle;
            txtColor->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(txtColor);

            // Plate No
            AddLabel(L"Plate Number:", leftColX, 210);
            txtPlateNo->Location = Point(leftColX, 235);
            txtPlateNo->Size = System::Drawing::Size(itemWidth, 25);
            txtPlateNo->BackColor = Color::FromArgb(45, 50, 65);
            txtPlateNo->ForeColor = Color::White;
            txtPlateNo->BorderStyle = BorderStyle::FixedSingle;
            txtPlateNo->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(txtPlateNo);

            // VIN
            AddLabel(L"VIN (Vehicle ID):", rightColX, 210);
            txtVIN->Location = Point(rightColX, 235);
            txtVIN->Size = System::Drawing::Size(itemWidth, 25);
            txtVIN->BackColor = Color::FromArgb(45, 50, 65);
            txtVIN->ForeColor = Color::White;
            txtVIN->BorderStyle = BorderStyle::FixedSingle;
            txtVIN->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(txtVIN);

            // Category
            AddLabel(L"Category:", leftColX, 280);
            cbCategory->Location = Point(leftColX, 305);
            cbCategory->Size = System::Drawing::Size(itemWidth, 25);
            cbCategory->Items->AddRange(gcnew array<Object^>{ L"Sedan", L"SUV", L"Hatchback", L"Pickup", L"Minivan" });
            cbCategory->SelectedIndex = 0;
            cbCategory->DropDownStyle = ComboBoxStyle::DropDownList;
            cbCategory->BackColor = Color::FromArgb(45, 50, 65);
            cbCategory->ForeColor = Color::White;
            cbCategory->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(cbCategory);

            // Listing Type
            AddLabel(L"Listing Type:", rightColX, 280);
            cbListingType->Location = Point(rightColX, 305);
            cbListingType->Size = System::Drawing::Size(itemWidth, 25);
            cbListingType->Items->AddRange(gcnew array<Object^>{ L"rental", L"sale", L"both" });
            cbListingType->SelectedIndex = 0;
            cbListingType->DropDownStyle = ComboBoxStyle::DropDownList;
            cbListingType->BackColor = Color::FromArgb(45, 50, 65);
            cbListingType->ForeColor = Color::White;
            cbListingType->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            cbListingType->SelectedIndexChanged += gcnew EventHandler(this, &AddCarForm::ListingTypeChanged);
            this->Controls->Add(cbListingType);

            // Daily Rate
            AddLabel(L"Daily Rate (EGP):", leftColX, 350);
            numDailyRate->Location = Point(leftColX, 375);
            numDailyRate->Size = System::Drawing::Size(itemWidth, 25);
            numDailyRate->Maximum = 1000000;
            numDailyRate->DecimalPlaces = 2;
            numDailyRate->BackColor = Color::FromArgb(45, 50, 65);
            numDailyRate->ForeColor = Color::White;
            numDailyRate->BorderStyle = BorderStyle::FixedSingle;
            numDailyRate->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(numDailyRate);

            // Sale Price
            AddLabel(L"Sale Price (EGP):", rightColX, 350);
            numSalePrice->Location = Point(rightColX, 375);
            numSalePrice->Size = System::Drawing::Size(itemWidth, 25);
            numSalePrice->Maximum = 100000000;
            numSalePrice->DecimalPlaces = 2;
            numSalePrice->BackColor = Color::FromArgb(45, 50, 65);
            numSalePrice->ForeColor = Color::White;
            numSalePrice->BorderStyle = BorderStyle::FixedSingle;
            numSalePrice->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            numSalePrice->Enabled = false; // Enabled only if listing type is sale or both
            this->Controls->Add(numSalePrice);

            // Mileage
            AddLabel(L"Mileage (km):", leftColX, 420);
            numMileage->Location = Point(leftColX, 445);
            numMileage->Size = System::Drawing::Size(itemWidth, 25);
            numMileage->Maximum = 10000000;
            numMileage->BackColor = Color::FromArgb(45, 50, 65);
            numMileage->ForeColor = Color::White;
            numMileage->BorderStyle = BorderStyle::FixedSingle;
            numMileage->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(numMileage);

            // Fuel Type
            AddLabel(L"Fuel Type:", rightColX, 420);
            cbFuelType->Location = Point(rightColX, 445);
            cbFuelType->Size = System::Drawing::Size(itemWidth, 25);
            cbFuelType->Items->AddRange(gcnew array<Object^>{ L"Petrol", L"Diesel", L"Electric", L"Hybrid" });
            cbFuelType->SelectedIndex = 0;
            cbFuelType->DropDownStyle = ComboBoxStyle::DropDownList;
            cbFuelType->BackColor = Color::FromArgb(45, 50, 65);
            cbFuelType->ForeColor = Color::White;
            cbFuelType->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(cbFuelType);

            // Transmission
            AddLabel(L"Transmission:", leftColX, 490);
            cbTransmission->Location = Point(leftColX, 515);
            cbTransmission->Size = System::Drawing::Size(itemWidth, 25);
            cbTransmission->Items->AddRange(gcnew array<Object^>{ L"Manual", L"Automatic" });
            cbTransmission->SelectedIndex = 0;
            cbTransmission->DropDownStyle = ComboBoxStyle::DropDownList;
            cbTransmission->BackColor = Color::FromArgb(45, 50, 65);
            cbTransmission->ForeColor = Color::White;
            cbTransmission->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(cbTransmission);

            // Image Path
            AddLabel(L"Image Path / File Name:", rightColX, 490);
            txtImagePath->Location = Point(rightColX, 515);
            txtImagePath->Size = System::Drawing::Size(itemWidth - 60, 25);
            txtImagePath->BackColor = Color::FromArgb(45, 50, 65);
            txtImagePath->ForeColor = Color::White;
            txtImagePath->BorderStyle = BorderStyle::FixedSingle;
            txtImagePath->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(txtImagePath);

            btnBrowseImage->Text = L"...";
            btnBrowseImage->Location = Point(rightColX + itemWidth - 55, 514);
            btnBrowseImage->Size = System::Drawing::Size(55, 27);
            btnBrowseImage->BackColor = Color::FromArgb(60, 65, 80);
            btnBrowseImage->ForeColor = Color::White;
            btnBrowseImage->FlatStyle = FlatStyle::Flat;
            btnBrowseImage->Click += gcnew EventHandler(this, &AddCarForm::btnBrowseImage_Click);
            this->Controls->Add(btnBrowseImage);

            // Description
            AddLabel(L"Description / Highlights:", leftColX, 560);
            txtDescription->Location = Point(leftColX, 585);
            txtDescription->Size = System::Drawing::Size(rightColX + itemWidth - leftColX, 70);
            txtDescription->Multiline = true;
            txtDescription->BackColor = Color::FromArgb(45, 50, 65);
            txtDescription->ForeColor = Color::White;
            txtDescription->BorderStyle = BorderStyle::FixedSingle;
            txtDescription->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            this->Controls->Add(txtDescription);

            // Save Button
            btnSave->Text = L"ADD SHOWROOM CAR";
            btnSave->Location = Point(leftColX, 680);
            btnSave->Size = System::Drawing::Size(280, 45);
            btnSave->BackColor = Color::MediumSeaGreen;
            btnSave->ForeColor = Color::White;
            btnSave->FlatStyle = FlatStyle::Flat;
            btnSave->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            btnSave->Click += gcnew EventHandler(this, &AddCarForm::btnSave_Click);
            btnSave->Cursor = Cursors::Hand;

            // Cancel Button
            btnCancel->Text = L"CANCEL";
            btnCancel->Location = Point(rightColX, 680);
            btnCancel->Size = System::Drawing::Size(280, 45);
            btnCancel->BackColor = Color::FromArgb(200, 70, 70);
            btnCancel->ForeColor = Color::White;
            btnCancel->FlatStyle = FlatStyle::Flat;
            btnCancel->Font = gcnew System::Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            btnCancel->Click += gcnew EventHandler(this, &AddCarForm::btnCancel_Click);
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

        void ListingTypeChanged(Object^ sender, EventArgs^ e) {
            String^ type = cbListingType->SelectedItem->ToString();
            if (type == L"rental") {
                numDailyRate->Enabled = true;
                numSalePrice->Enabled = false;
                numSalePrice->Value = 0;
            } else if (type == L"sale") {
                numDailyRate->Enabled = false;
                numDailyRate->Value = 0;
                numSalePrice->Enabled = true;
            } else {
                numDailyRate->Enabled = true;
                numSalePrice->Enabled = true;
            }
        }

        void btnBrowseImage_Click(Object^ sender, EventArgs^ e) {
            OpenFileDialog^ ofd = gcnew OpenFileDialog();
            ofd->Filter = L"Images (*.png;*.jpg;*.webp)|*.png;*.jpg;*.webp|All Files (*.*)|*.*";
            if (ofd->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                // Just use the filename to keep it tidy in the database, our ImageUtils will find it!
                txtImagePath->Text = L"images\\" + System::IO::Path::GetFileName(ofd->FileName);
            }
        }

        void btnSave_Click(Object^ sender, EventArgs^ e) {
            String^ brand = txtBrand->Text->Trim();
            String^ model = txtModel->Text->Trim();
            String^ color = txtColor->Text->Trim();
            String^ plate = txtPlateNo->Text->Trim();
            String^ vin   = txtVIN->Text->Trim();
            String^ desc  = txtDescription->Text->Trim();

            if (String::IsNullOrEmpty(brand) || String::IsNullOrEmpty(model) || String::IsNullOrEmpty(plate)) {
                MessageBox::Show(L"Brand, Model, and Plate Number are required fields.", L"Validation Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            Models::Car^ car = gcnew Models::Car();
            car->Brand        = brand;
            car->Model        = model;
            car->CarYear      = Convert::ToInt32(numYear->Value);
            car->Color        = color;
            car->PlateNo      = plate;
            car->VIN          = vin;
            car->Category     = cbCategory->SelectedItem->ToString();
            car->ListingType  = cbListingType->SelectedItem->ToString();
            car->DailyRate    = Convert::ToDouble(numDailyRate->Value);
            car->SalePrice    = Convert::ToDouble(numSalePrice->Value);
            car->Status       = Models::CarStatus::Available;
            car->ImagePath    = txtImagePath->Text->Trim();
            car->Mileage      = Convert::ToInt32(numMileage->Value);
            car->FuelType     = cbFuelType->SelectedItem->ToString();
            car->Transmission = cbTransmission->SelectedItem->ToString();
            car->Description  = desc;

            if (Data::CarRepository::Insert(car)) {
                MessageBox::Show(L"Vehicle has been successfully registered to the showroom database!", L"Success", MessageBoxButtons::OK, MessageBoxIcon::Information);
                this->DialogResult = System::Windows::Forms::DialogResult::OK;
                this->Close();
            } else {
                MessageBox::Show(L"An error occurred while inserting the vehicle to the database.", L"Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void btnSave_Click_1(Object^ sender, EventArgs^ e) {
        }

        void btnCancel_Click(Object^ sender, EventArgs^ e) {
            this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            this->Close();
        }
    };

}} // namespace CarRentalSystem::Forms
