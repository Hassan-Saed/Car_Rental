// =============================================================================
// TransactionsForm.h
// KEY POINTS:
// 1. Shows all financial records (Rental/Repair payments)
// 2. Used by both Admin (all transactions) and Customer (own transactions)
// =============================================================================

#pragma once

#include "../Data/Repositories/TransactionRepository.h"
#include "../Data/GridBinder.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

namespace CarRentalSystem {
namespace Forms {

    public ref class TransactionsForm : public Form {
    private:
        int _userId;
        String^ _role;

        DataGridView^ dgvTrans;
        Label^ lblTotalRevenue; // For admin

    public:
        TransactionsForm(int userId, String^ role) {
            _userId = userId;
            _role = role;
            InitializeComponent();
            LoadTransactions();
            this->CenterToParent();
        }

    protected:
        ~TransactionsForm() {
            if (components != nullptr) {
                delete components;
            }
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void) {
            this->dgvTrans = gcnew DataGridView();
            this->lblTotalRevenue = gcnew Label();

            this->Text = L"Financial Transactions";
            this->Size = System::Drawing::Size(1280, 720);
            this->BackColor = Color::White;
            this->StartPosition = FormStartPosition::CenterParent;

            // Panel Top
            Panel^ pnlTop = gcnew Panel();
            pnlTop->Dock = DockStyle::Top;
            pnlTop->Height = 70;
            pnlTop->BackColor = Color::FromArgb(33, 150, 243); // Blue Header

            Label^ lblTitle = gcnew Label();
            lblTitle->Text = L"TRANSACTIONS HISTORY";
            lblTitle->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, FontStyle::Bold);
            lblTitle->ForeColor = Color::White;
            lblTitle->Location = Point(20, 20);
            lblTitle->AutoSize = true;

            lblTotalRevenue->Text = L"Total Revenue: 0 EGP";
            lblTotalRevenue->Font = gcnew System::Drawing::Font(L"Segoe UI", 12, FontStyle::Bold);
            lblTotalRevenue->ForeColor = Color::White;
            lblTotalRevenue->Location = Point(600, 25);
            lblTotalRevenue->AutoSize = true;
            lblTotalRevenue->Visible = (_role == L"admin");

            pnlTop->Controls->Add(lblTitle);
            pnlTop->Controls->Add(lblTotalRevenue);
            this->Controls->Add(pnlTop);

            // Grid View
            dgvTrans->Dock = DockStyle::Fill;
            dgvTrans->AllowUserToAddRows = false;
            dgvTrans->AllowUserToDeleteRows = false;
            dgvTrans->ReadOnly = true;
            dgvTrans->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            dgvTrans->BackgroundColor = Color::FromArgb(245, 246, 250);
            dgvTrans->SelectionMode = DataGridViewSelectionMode::FullRowSelect;

            this->Controls->Add(dgvTrans);
        }

        void LoadTransactions() {
            bool isAdmin = _role == L"admin";
            auto transactions = isAdmin
                ? Data::TransactionRepository::GetAllForAdmin()
                : Data::TransactionRepository::GetByUserId(_userId);

            dgvTrans->DataSource = Data::GridBinder::ToGrid(transactions, isAdmin);

            if (isAdmin) {
                double total = Data::TransactionRepository::GetTotalPaidRevenue();
                lblTotalRevenue->Text = L"Total Paid Revenue: " + total.ToString(L"N2") + L" EGP";
            }
        }
    };

}} // namespace CarRentalSystem::Forms
