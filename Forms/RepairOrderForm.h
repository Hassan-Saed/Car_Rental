// =============================================================================
// RepairOrderForm.h
// KEY POINTS:
// 1. Shows details of a specific repair order.
// 2. Contains parts listed and final cost.
// 3. Allows Admin to update status to "done" or "delivered".
// =============================================================================

#pragma once

#include "../Data/Repositories/RepairRepository.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

namespace CarRentalSystem {
namespace Forms {

    public ref class RepairOrderForm : public Form {
    private:
        int _orderId;
        String^ _role;

        Label^ lblTitle;
        Label^ lblDetails;
        DataGridView^ dgvParts;
        ComboBox^ cbStatus;
        Button^ btnUpdateStatus;

    public:
        RepairOrderForm(int orderId, String^ role) {
            _orderId = orderId;
            _role = role;
            InitializeComponent();
            LoadOrderDetails();
            LoadParts();
            this->CenterToParent();
        }

    protected:
        ~RepairOrderForm() {
            if (components != nullptr) {
                delete components;
            }
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void) {
            this->lblTitle = gcnew Label();
            this->lblDetails = gcnew Label();
            this->dgvParts = gcnew DataGridView();
            this->cbStatus = gcnew ComboBox();
            this->btnUpdateStatus = gcnew Button();

            this->Text = L"Repair Order Details";
            this->Size = System::Drawing::Size(1280, 720);
            this->BackColor = Color::White;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;

            this->lblTitle->Text = L"REPAIR ORDER #" + _orderId;
            this->lblTitle->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, FontStyle::Bold);
            this->lblTitle->Location = Point(20, 20);
            this->lblTitle->AutoSize = true;

            this->lblDetails->Location = Point(20, 60);
            this->lblDetails->AutoSize = true;
            this->lblDetails->Font = gcnew System::Drawing::Font(L"Segoe UI", 11);

            this->dgvParts->Location = Point(20, 180);
            this->dgvParts->Size = System::Drawing::Size(540, 180);
            this->dgvParts->AllowUserToAddRows = false;
            this->dgvParts->AllowUserToDeleteRows = false;
            this->dgvParts->ReadOnly = true;
            this->dgvParts->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;

            Label^ lblStat = gcnew Label();
            lblStat->Text = L"Status:";
            lblStat->Location = Point(20, 390);
            lblStat->AutoSize = true;

            this->cbStatus->Location = Point(80, 385);
            this->cbStatus->Items->AddRange(gcnew cli::array<Object^> { L"open", L"in_progress", L"done", L"delivered" });
            this->cbStatus->DropDownStyle = ComboBoxStyle::DropDownList;
            this->cbStatus->Enabled = (_role == L"admin");

            this->btnUpdateStatus->Text = L"UPDATE STATUS";
            this->btnUpdateStatus->Location = Point(220, 380);
            this->btnUpdateStatus->Size = System::Drawing::Size(150, 35);
            this->btnUpdateStatus->BackColor = Color::MediumSeaGreen;
            this->btnUpdateStatus->ForeColor = Color::White;
            this->btnUpdateStatus->FlatStyle = FlatStyle::Flat;
            this->btnUpdateStatus->Visible = (_role == L"admin");
            this->btnUpdateStatus->Click += gcnew EventHandler(this, &RepairOrderForm::btnUpdate_Click);

            this->Controls->Add(lblTitle);
            this->Controls->Add(lblDetails);
            this->Controls->Add(dgvParts);
            this->Controls->Add(lblStat);
            this->Controls->Add(cbStatus);
            this->Controls->Add(btnUpdateStatus);
        }

        void LoadOrderDetails() {
            Models::RepairOrder^ order = Data::RepairRepository::GetById(_orderId);
            if (order == nullptr) return;

            String^ details = L"";
            details += L"Customer: " + order->CustomerName + L"\n";
            details += L"Vehicle Plate: " + order->PlateNo + L"\n";
            details += L"Technician: " + order->TechnicianName + L"\n";
            details += L"Service: " + order->ServiceType + L"\n";
            details += L"Estimated: " + order->EstimatedCost + L" EGP\n";
            details += L"Final Cost: " + order->FinalCost + L" EGP\n";
            details += L"Date Opened: " + order->OpenedAt.ToString(L"dd MMM yyyy") + L"\n";
            lblDetails->Text = details;
            cbStatus->SelectedItem = order->Status;
        }

        void LoadParts() {
            auto parts = Data::RepairRepository::GetParts(_orderId);
            DataTable^ dt = gcnew DataTable();
            dt->Columns->Add(L"PartName", String::typeid);
            dt->Columns->Add(L"Quantity", int::typeid);
            dt->Columns->Add(L"UnitCost", double::typeid);
            dt->Columns->Add(L"Total", double::typeid);
            for each (Models::RepairPart^ part in parts) {
                dt->Rows->Add(part->PartName, part->Quantity, part->UnitCost, part->GetTotal());
            }
            dgvParts->DataSource = dt;
        }

        void btnUpdate_Click(Object^ sender, EventArgs^ e) {
            String^ newStatus = cbStatus->SelectedItem->ToString();
            Data::RepairRepository::UpdateStatus(_orderId, newStatus);
            MessageBox::Show(L"Status updated to " + newStatus, L"Success");
            
            if (newStatus == Models::RepairStatus::Delivered) {
                // In a full implementation, this could mark the car status back to 'available' 
                // and finalize the repair transaction.
                this->Close();
            }
        }
    };

}} // namespace CarRentalSystem::Forms
