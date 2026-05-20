// =============================================================================
// RepairShopForm.h
// KEY POINTS:
// 1. Repair Shop Dashboard showing all active/past repair orders
// 2. Technician assignment and cost tracking
// 3. Status updates (open -> in_progress -> done -> delivered)
// =============================================================================

#pragma once

#include "../Data/Repositories/RepairRepository.h"
#include "../Data/GridBinder.h"
#include "RepairOrderForm.h"
#include "NewRepairOrderForm.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

namespace CarRentalSystem {
namespace Forms {

    public ref class RepairShopForm : public Form {
    private:
        int _userId;
        String^ _role;

        DataGridView^ dgvRepairs;
        Button^ btnNewRepair;

    public:
        RepairShopForm(int userId, String^ role) {
            _userId = userId;
            _role = role;
            InitializeComponent();
            LoadRepairs();
            this->CenterToParent();
        }

    protected:
        ~RepairShopForm() {
            if (components != nullptr) {
                delete components;
            }
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void) {
            this->dgvRepairs = gcnew DataGridView();
            this->btnNewRepair = gcnew Button();

            this->Text = L"Repair Shop Orders";
            this->Size = System::Drawing::Size(1280, 720);
            this->BackColor = Color::White;
            this->StartPosition = FormStartPosition::CenterParent;

            // Panel Top
            Panel^ pnlTop = gcnew Panel();
            pnlTop->Dock = DockStyle::Top;
            pnlTop->Height = 70;
            pnlTop->BackColor = Color::FromArgb(40, 40, 40);

            Label^ lblTitle = gcnew Label();
            lblTitle->Text = L"REPAIR SHOP TRACKING";
            lblTitle->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, FontStyle::Bold);
            lblTitle->ForeColor = Color::White;
            lblTitle->Location = Point(20, 20);
            lblTitle->AutoSize = true;

            btnNewRepair->Text = L"+ NEW REPAIR ORDER";
            btnNewRepair->Location = Point(650, 15);
            btnNewRepair->Size = System::Drawing::Size(200, 40);
            btnNewRepair->BackColor = Color::MediumSeaGreen;
            btnNewRepair->ForeColor = Color::White;
            btnNewRepair->FlatStyle = FlatStyle::Flat;
            // Only admin can create repair orders directly from main panel in V1
            btnNewRepair->Visible = (_role == L"admin");
            btnNewRepair->Click += gcnew EventHandler(this, &RepairShopForm::btnNewRepair_Click);

            pnlTop->Controls->Add(lblTitle);
            pnlTop->Controls->Add(btnNewRepair);
            this->Controls->Add(pnlTop);

            // Grid View
            dgvRepairs->Dock = DockStyle::Fill;
            dgvRepairs->AllowUserToAddRows = false;
            dgvRepairs->AllowUserToDeleteRows = false;
            dgvRepairs->ReadOnly = true;
            dgvRepairs->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            dgvRepairs->BackgroundColor = Color::FromArgb(245, 246, 250);
            dgvRepairs->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            dgvRepairs->MultiSelect = false;

            this->Controls->Add(dgvRepairs);

            // Hook Event
            this->dgvRepairs->CellDoubleClick += gcnew DataGridViewCellEventHandler(this, &RepairShopForm::dgvRepairs_CellDoubleClick);
        }

        void btnNewRepair_Click(Object^ sender, EventArgs^ e) {
            NewRepairOrderForm^ newOrder = gcnew NewRepairOrderForm();
            if (newOrder->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                // Refresh list
                LoadRepairs();
            }
        }

        void LoadRepairs() {
            bool isAdmin = _role == L"admin";
            auto orders = isAdmin
                ? Data::RepairRepository::GetAllForAdmin()
                : Data::RepairRepository::GetByUserId(_userId);
            dgvRepairs->DataSource = Data::GridBinder::ToGrid(orders, isAdmin);
        }

        void dgvRepairs_CellDoubleClick(Object^ sender, DataGridViewCellEventArgs^ e) {
            if (e->RowIndex >= 0) {
                int orderId = Convert::ToInt32(dgvRepairs->Rows[e->RowIndex]->Cells[L"OrderID"]->Value);
                RepairOrderForm^ detail = gcnew RepairOrderForm(orderId, _role);
                detail->ShowDialog();
                LoadRepairs();
            }
        }
    };

}} // namespace CarRentalSystem::Forms
