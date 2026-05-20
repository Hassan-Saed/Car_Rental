// =============================================================================
// ShowroomForm.h
// KEY POINTS:
// 1. Displays cars available for rental or sale.
// 2. Fetches Data from `Cars` table using DatabaseManager.
// 3. Implements flow layout to show dynamic vehicle cards.
// =============================================================================

#pragma once

#include "../Data/Repositories/CarRepository.h"
#include "../Utils/ImageUtils.h"
#include "CarDetailForm.h"

#include "AddCarForm.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

namespace CarRentalSystem {
namespace Forms {

    public ref class ShowroomForm : public Form {
    private:
        int _userId;
        String^ _role;

        FlowLayoutPanel^ flpCars;
        ComboBox^ cbFilterType;
        TextBox^ txtSearch;
        Button^ btnSearch;
        Button^ btnAddCar; // Admin only

    public:
        ShowroomForm(int userId, String^ role) {
            _userId = userId;
            _role = role;
            InitializeComponent();
            LoadCars(L"All", L"");
            this->CenterToParent();
        }

    protected:
        ~ShowroomForm() {
            if (components != nullptr) {
                delete components;
            }
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void) {
            this->flpCars      = gcnew FlowLayoutPanel();
            this->cbFilterType = gcnew ComboBox();
            this->txtSearch    = gcnew TextBox();
            this->btnSearch    = gcnew Button();
            this->btnAddCar    = gcnew Button(); // Only visible to admin

            this->Text = L"Car Showroom";
            this->Size = System::Drawing::Size(1280, 720);
            this->BackColor = Color::White;
            this->StartPosition = FormStartPosition::CenterParent;

            // Top Control Panel
            Panel^ pnlTop = gcnew Panel();
            pnlTop->Dock = DockStyle::Top;
            pnlTop->Height = 60;
            pnlTop->BackColor = Color::FromArgb(240, 240, 240);

            Label^ lblTitle = gcnew Label();
            lblTitle->Text = L"SHOWROOM";
            lblTitle->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, FontStyle::Bold);
            lblTitle->Location = Point(20, 15);
            lblTitle->AutoSize = true;

            // Filter
            Label^ lblFilter = gcnew Label();
            lblFilter->Text = L"Type:";
            lblFilter->Location = Point(200, 20);
            lblFilter->AutoSize = true;

            cbFilterType->Location = Point(250, 15);
            cbFilterType->Items->Add(L"All");
            cbFilterType->Items->Add(L"Rental");
            cbFilterType->Items->Add(L"Sale");
            cbFilterType->SelectedIndex = 0;
            cbFilterType->DropDownStyle = ComboBoxStyle::DropDownList;
            cbFilterType->SelectedIndexChanged += gcnew EventHandler(this, &ShowroomForm::FilterChanged);

            // Search
            txtSearch->Location = Point(400, 15);
            txtSearch->Size = System::Drawing::Size(200, 25);
            txtSearch->Font = gcnew System::Drawing::Font(L"Segoe UI", 10);
            
            btnSearch->Text = L"Search";
            btnSearch->Location = Point(610, 14);
            btnSearch->Click += gcnew EventHandler(this, &ShowroomForm::FilterChanged);

            // Add Car button (Admin)
            btnAddCar->Text = L"+ ADD NEW CAR";
            btnAddCar->Location = Point(800, 10);
            btnAddCar->Size = System::Drawing::Size(150, 40);
            btnAddCar->BackColor = Color::MediumSeaGreen;
            btnAddCar->ForeColor = Color::White;
            btnAddCar->FlatStyle = FlatStyle::Flat;
            btnAddCar->Visible = (_role == L"admin");
            btnAddCar->Click += gcnew EventHandler(this, &ShowroomForm::btnAddCar_Click);

            pnlTop->Controls->Add(lblTitle);
            pnlTop->Controls->Add(lblFilter);
            pnlTop->Controls->Add(cbFilterType);
            pnlTop->Controls->Add(txtSearch);
            pnlTop->Controls->Add(btnSearch);
            pnlTop->Controls->Add(btnAddCar);

            // Flow Panel for cars
            flpCars->Dock = DockStyle::Fill;
            flpCars->AutoScroll = true;
            flpCars->Padding = System::Windows::Forms::Padding(20);

            this->Controls->Add(flpCars);
            this->Controls->Add(pnlTop);
        }

        void FilterChanged(Object^ sender, EventArgs^ e) {
            String^ type = cbFilterType->SelectedItem->ToString();
            String^ keyword = txtSearch->Text->Trim();
            LoadCars(type, keyword);
        }

        void LoadCars(String^ type, String^ keyword) {
            flpCars->Controls->Clear();
            auto cars = Data::CarRepository::Search(type, keyword);
            for each (Models::Car^ car in cars)
                CreateCarCard(car);
        }

        void CreateCarCard(Models::Car^ car) {
            Panel^ card = gcnew Panel();
            card->Size = System::Drawing::Size(250, 320);
            card->BackColor = Color::White;
            card->Margin = System::Windows::Forms::Padding(15);
            card->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;

            // Thumbnail
            PictureBox^ pb = gcnew PictureBox();
            pb->Size = System::Drawing::Size(248, 150);
            pb->SizeMode = PictureBoxSizeMode::Zoom;
            pb->Location = Point(0, 0);
            
            Image^ img = Utils::ImageUtils::LoadSafeImage(car->ImagePath);
            if (img == nullptr) {
                // Fallback to generic placeholder
                img = Utils::ImageUtils::LoadSafeImage(L"User Icons\\user_01.png");
            }
            if (img != nullptr) pb->Image = img;

            Label^ lblTitle = gcnew Label();
            lblTitle->Text = car->GetFullName();
            lblTitle->Font = gcnew System::Drawing::Font(L"Segoe UI", 12, FontStyle::Bold);
            lblTitle->Location = Point(10, 160);
            lblTitle->AutoSize = true;

            Label^ lblDetails = gcnew Label();
            lblDetails->Text = car->GetPriceSummary();
            lblDetails->Location = Point(10, 200);
            lblDetails->AutoSize = true;

            // Action Button
            Button^ btnAction = gcnew Button();
            btnAction->Text = L"VIEW DETAILS";
            btnAction->Location = Point(10, 270);
            btnAction->Size = System::Drawing::Size(228, 40);
            btnAction->BackColor = Color::RoyalBlue;
            btnAction->ForeColor = Color::White;
            btnAction->FlatStyle = FlatStyle::Flat;
            btnAction->Tag = car->CarID;

            btnAction->Click += gcnew EventHandler(this, &ShowroomForm::ViewDetails_Click);

            card->Controls->Add(pb);
            // Maintenance icon overlay (small)
            try {
                Image^ maint = Utils::ImageUtils::LoadSafeImage(L"images\\repair_emp.png");
                if (maint == nullptr) maint = Utils::ImageUtils::LoadSafeImage(L"images\\repair_emp.webp");
                if (maint != nullptr) {
                    PictureBox^ pbMaint = gcnew PictureBox();
                    pbMaint->Size = System::Drawing::Size(28, 28);
                    pbMaint->SizeMode = PictureBoxSizeMode::Zoom;
                    pbMaint->Location = Point(card->Width - 36, 6);
                    pbMaint->Image = maint;
                    pbMaint->BackColor = Color::Transparent;
                    card->Controls->Add(pbMaint);
                }
            } catch (Exception^) { }
            card->Controls->Add(lblTitle);
            card->Controls->Add(lblDetails);
            card->Controls->Add(btnAction);

            flpCars->Controls->Add(card);
        }

        void ViewDetails_Click(Object^ sender, EventArgs^ e) {
            Button^ btn = (Button^)sender;
            int carId = Convert::ToInt32(btn->Tag);

            CarDetailForm^ detail = gcnew CarDetailForm(carId, _userId, _role);
            detail->ShowDialog();
        }

        void btnAddCar_Click(Object^ sender, EventArgs^ e) {
            AddCarForm^ addForm = gcnew AddCarForm();
            if (addForm->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                // Refresh showroom list
                LoadCars(cbFilterType->SelectedItem->ToString(), txtSearch->Text->Trim());
            }
        }
    };

}} // namespace CarRentalSystem::Forms
