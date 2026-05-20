// =============================================================================
// DashboardForm.h
// KEY POINTS:
// 1. Main landing page after login
// 2. Shows primary metrics from the database (Total Cars, Active Rentals, etc.)
// 3. Side navigation menu to switch between different modules
// =============================================================================

#pragma once

#include "../Data/Repositories/SettingsRepository.h"
#include "../Utils/ImageUtils.h"
#include "ShowroomForm.h"
#include "RepairShopForm.h"
#include "TransactionsForm.h"
#include "SettingsForm.h"

// Forward declare LoginForm so we can show it on logout
namespace CarRentalSystem {
namespace Forms {
    ref class LoginForm;
}}

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;

namespace CarRentalSystem {
namespace Forms {

    public ref class DashboardForm : public Form {
    private:
        int _userId;
        String^ _role;

        // UI Layout Components
        Panel^ pnlSidebar;
        Panel^ pnlHeader;
        Panel^ pnlContent;

        // Navigation Buttons
        Button^ btnNavDashboard;
        Button^ btnNavShowroom;
        Button^ btnNavRepair;
        Button^ btnNavTransactions;
        Button^ btnNavSettings;
        Button^ btnNavLogout;

        // Stats UI elements
        Label^ lblStatCars;
        Label^ lblStatRentals;
        Label^ lblStatRepairs;

        // Counter Animation
        System::Windows::Forms::Timer^ tmrCounters;
        int targetCars, targetRentals, targetRepairs;
        int curCars, curRentals, curRepairs;

    public:
        DashboardForm(int userId, String^ role) {
            _userId = userId;
            _role = role;
            
            InitializeComponent();
            LoadDashboardData();
            this->CenterToScreen();
        }

    protected:
        ~DashboardForm() {
            if (components != nullptr) {
                delete components;
            }
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent(void) {
            this->pnlSidebar = gcnew Panel();
            this->pnlHeader = gcnew Panel();
            this->pnlContent = gcnew Panel();

            this->btnNavDashboard = gcnew Button();
            this->btnNavShowroom = gcnew Button();
            this->btnNavRepair = gcnew Button();
            this->btnNavTransactions = gcnew Button();
            this->btnNavSettings = gcnew Button();
            this->btnNavLogout = gcnew Button();

            this->lblStatCars = gcnew Label();
            this->lblStatRentals = gcnew Label();
            this->lblStatRepairs = gcnew Label();

            this->tmrCounters = gcnew System::Windows::Forms::Timer();
            this->tmrCounters->Interval = 30; // 30ms step
            this->tmrCounters->Tick += gcnew EventHandler(this, &DashboardForm::tmrCounters_Tick);

            this->SuspendLayout();

            // Main Form Settings
            this->Text = L"Dashboard — Section Drive";
            this->Size = System::Drawing::Size(1280, 720);
            this->MinimumSize = System::Drawing::Size(1280, 720);
            this->BackColor = Color::FromArgb(245, 246, 250); // Light gray content bg

            // Add Favicon
            Image^ iconImg = Utils::ImageUtils::LoadSafeImage(L"User Icons\\\\user_01.png");
            if (iconImg != nullptr) {
                this->Icon = System::Drawing::Icon::FromHandle(((Bitmap^)iconImg)->GetHicon());
            }

            // ---------------------------------------------------------
            // 1. Sidebar Panel
            // ---------------------------------------------------------
            this->pnlSidebar->Dock = DockStyle::Left;
            this->pnlSidebar->Width = 260;
            this->pnlSidebar->BackColor = Color::FromArgb(30, 36, 43); // Deeper dark blue-gray

            Label^ lblBrand = gcnew Label();
            lblBrand->Text = L"SECTION DRIVE";
            lblBrand->ForeColor = Color::FromArgb(64, 180, 255); // Brighter Light Blue
            lblBrand->Font = gcnew System::Drawing::Font(L"Segoe UI", 18, FontStyle::Bold);
            lblBrand->Location = Point(25, 30);
            lblBrand->AutoSize = true;
            this->pnlSidebar->Controls->Add(lblBrand);

            int btnY = 100;

            BuildNavBtn(btnNavDashboard, L"DASHBOARD", 1, btnY);
            BuildNavBtn(btnNavShowroom, L"CAR SHOWROOM", 2, btnY);
            BuildNavBtn(btnNavRepair, L"REPAIR SHOP", 3, btnY);
            BuildNavBtn(btnNavTransactions, L"TRANSACTIONS", 4, btnY);
            
            // Only admins see settings by default (based on requirement)
            if (_role == L"admin") {
                BuildNavBtn(btnNavSettings, L"SETTINGS", 5, btnY);
            }

            // Push logout to the bottom
            this->btnNavLogout->Text = L"LOGOUT";
            this->btnNavLogout->Dock = DockStyle::Bottom;
            this->btnNavLogout->Height = 50;
            this->btnNavLogout->FlatStyle = FlatStyle::Flat;
            this->btnNavLogout->FlatAppearance->BorderSize = 0;
            this->btnNavLogout->ForeColor = Color::IndianRed;
            this->btnNavLogout->Font = gcnew System::Drawing::Font(L"Segoe UI", 11);
            this->btnNavLogout->TextAlign = ContentAlignment::MiddleLeft;
            this->btnNavLogout->Padding = System::Windows::Forms::Padding(20, 0, 0, 0);
            this->btnNavLogout->Click += gcnew EventHandler(this, &DashboardForm::btnNavLogout_Click);
            this->pnlSidebar->Controls->Add(btnNavLogout);

            // Hook up click events
            btnNavShowroom->Click += gcnew EventHandler(this, &DashboardForm::btnNavShowroom_Click);
            btnNavRepair->Click += gcnew EventHandler(this, &DashboardForm::btnNavRepair_Click);
            btnNavTransactions->Click += gcnew EventHandler(this, &DashboardForm::btnNavTransactions_Click);
            if (_role == L"admin") btnNavSettings->Click += gcnew EventHandler(this, &DashboardForm::btnNavSettings_Click);

            // ---------------------------------------------------------
            // 2. Header Panel
            // ---------------------------------------------------------
            this->pnlHeader->Dock = DockStyle::Top;
            this->pnlHeader->Height = 80;
            this->pnlHeader->BackColor = Color::FromArgb(250, 250, 250); // Off-white
            
            // Subtle bottom border for header
            Panel^ pnlHeaderBorder = gcnew Panel();
            pnlHeaderBorder->Dock = DockStyle::Bottom;
            pnlHeaderBorder->Height = 2;
            pnlHeaderBorder->BackColor = Color::FromArgb(220, 220, 220);
            this->pnlHeader->Controls->Add(pnlHeaderBorder);
            
            Label^ lblWelcome = gcnew Label();
            lblWelcome->Text = L"Welcome back, " + (_role == L"admin" ? L"Administrator" : L"Customer");
            lblWelcome->Font = gcnew System::Drawing::Font(L"Segoe UI", 16, FontStyle::Bold);
            lblWelcome->ForeColor = Color::FromArgb(60, 60, 60);
            lblWelcome->Location = Point(30, 25);
            lblWelcome->AutoSize = true;
            this->pnlHeader->Controls->Add(lblWelcome);

            // ---------------------------------------------------------
            // 3. Content Panel (Dashboard default view)
            // ---------------------------------------------------------
            this->pnlContent->Dock = DockStyle::Fill;
            this->pnlContent->BackColor = Color::FromArgb(245, 246, 250);
            this->pnlContent->BackgroundImage = Utils::ImageUtils::LoadSafeImage(L"CarRentalSystem\\\\background_image.png");
            this->pnlContent->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Stretch;
            
            // Only Admins get the system overview stats. Customers will just see a welcome card.
            if (_role == L"admin") {
                BuildCard(80,  60, L"Total Cars", lblStatCars, Color::FromArgb(220, 41, 128, 185)); // Elegant Blue
                BuildCard(380, 60, L"Active Rentals", lblStatRentals, Color::FromArgb(220, 39, 174, 96)); // Elegant Green
                BuildCard(680, 60, L"Pending Repairs", lblStatRepairs, Color::FromArgb(220, 192, 57, 43)); // Elegant Red
            } else {
                Label^ lCustomerMsg = gcnew Label();
                lCustomerMsg->Text = L"Check out our Showroom for the latest rental offers!";
                lCustomerMsg->Font = gcnew System::Drawing::Font(L"Segoe UI", 16);
                lCustomerMsg->Location = Point(30, 30);
                lCustomerMsg->AutoSize = true;
                this->pnlContent->Controls->Add(lCustomerMsg);
            }

            // Add Panels to Form
            this->Controls->Add(pnlContent);
            this->Controls->Add(pnlHeader);
            this->Controls->Add(pnlSidebar);

            this->ResumeLayout(false);
        }

    private:
        void BuildNavBtn(Button^ btn, String^ label, int tagId, int% btnY) {
            btn->Text = label;
            btn->Location = Point(0, btnY);
            btn->Size = System::Drawing::Size(260, 60);
            btn->FlatStyle = FlatStyle::Flat;
            btn->FlatAppearance->BorderSize = 0;
            btn->ForeColor = Color::White;
            btn->Font = gcnew System::Drawing::Font(L"Segoe UI", 12, FontStyle::Bold);
            btn->TextAlign = ContentAlignment::MiddleLeft;
            btn->Padding = System::Windows::Forms::Padding(30, 0, 0, 0);
            btn->Cursor = Cursors::Hand;
            
            // Add hover effect
            btn->MouseEnter += gcnew EventHandler(this, &DashboardForm::NavBtn_MouseEnter);
            btn->MouseLeave += gcnew EventHandler(this, &DashboardForm::NavBtn_MouseLeave);
            
            this->pnlSidebar->Controls->Add(btn);
            btnY += 60;
        }

        void BuildCard(int x, int y, String^ title, Label^ valLabel, Color bgColor) {
            Panel^ card = gcnew Panel();
            card->Location = Point(x, y);
            card->Size = System::Drawing::Size(260, 140);
            card->BackColor = bgColor;
            // Trying transparent-ish WinForms look by overlapping, but if impossible, flat solid is fine.
            card->BorderStyle = System::Windows::Forms::BorderStyle::None;
            
            Label^ lTitle = gcnew Label();
            lTitle->Text = title;
            lTitle->ForeColor = Color::White;
            lTitle->BackColor = Color::Transparent;
            lTitle->Font = gcnew System::Drawing::Font(L"Segoe UI", 14, FontStyle::Bold);
            lTitle->Location = Point(20, 20);
            lTitle->AutoSize = true;

            valLabel->Text = L"0";
            valLabel->ForeColor = Color::White;
            valLabel->BackColor = Color::Transparent;
            valLabel->Font = gcnew System::Drawing::Font(L"Segoe UI", 42, FontStyle::Bold);
            valLabel->Location = Point(15, 60);
            valLabel->AutoSize = true;

            card->Controls->Add(lTitle);
            card->Controls->Add(valLabel);
            this->pnlContent->Controls->Add(card);
        }

        void LoadDashboardData() {
            if (_role != L"admin") return;

            // Fetch metrics from DB
            try {
                Models::DashboardMetrics^ metrics = Data::DashboardRepository::LoadAdminMetrics();
                targetCars    = metrics->TotalCars;
                targetRentals = metrics->ActiveRentals;
                targetRepairs = metrics->PendingRepairs;
                
                curCars = 0; curRentals = 0; curRepairs = 0;
                lblStatCars->Text = L"0";
                lblStatRentals->Text = L"0";
                lblStatRepairs->Text = L"0";
                
                tmrCounters->Start();
            } catch (Exception^) {
                // Ignore DB errors during load
            }
        }

        void tmrCounters_Tick(Object^ sender, EventArgs^ e) {
            bool done = true;
            
            // Step size depends on how big the expected number is, minimum 1
            if (curCars < targetCars) { curCars += Math::Max(1, targetCars/50); done = false; }
            if (curCars > targetCars) curCars = targetCars; // clamp
            
            if (curRentals < targetRentals) { curRentals += Math::Max(1, targetRentals/50); done = false; }
            if (curRentals > targetRentals) curRentals = targetRentals; 
            
            if (curRepairs < targetRepairs) { curRepairs += Math::Max(1, targetRepairs/50); done = false; }
            if (curRepairs > targetRepairs) curRepairs = targetRepairs; 
            
            lblStatCars->Text = curCars.ToString();
            lblStatRentals->Text = curRentals.ToString();
            lblStatRepairs->Text = curRepairs.ToString();

            if (done && curCars >= targetCars && curRentals >= targetRentals && curRepairs >= targetRepairs) {
                tmrCounters->Stop();
            }
        }

        // Hover Effects
        void NavBtn_MouseEnter(Object^ sender, EventArgs^ e) {
            Button^ btn = (Button^)sender;
            btn->BackColor = Color::FromArgb(50, 65, 72); // Lighter gray
        }

        void NavBtn_MouseLeave(Object^ sender, EventArgs^ e) {
            Button^ btn = (Button^)sender;
            btn->BackColor = Color::FromArgb(34, 45, 50); // Restore normal
        }

        // Navigation Handlers
        void btnNavShowroom_Click(Object^ sender, EventArgs^ e) {
            ShowroomForm^ sf = gcnew ShowroomForm(_userId, _role);
            sf->ShowDialog();
        }

        void btnNavRepair_Click(Object^ sender, EventArgs^ e) {
            RepairShopForm^ rf = gcnew RepairShopForm(_userId, _role);
            rf->ShowDialog();
        }

        void btnNavTransactions_Click(Object^ sender, EventArgs^ e) {
            TransactionsForm^ tf = gcnew TransactionsForm(_userId, _role);
            tf->ShowDialog();
        }

        void btnNavSettings_Click(Object^ sender, EventArgs^ e) {
            SettingsForm^ sf = gcnew SettingsForm();
            sf->ShowDialog();
        }

        void btnNavLogout_Click(Object^ sender, EventArgs^ e) {
            // Because login form handles opening this, we just close this.
            // The main entry point logic handles the loop.
            this->Close();
        }
    };

}} // namespace CarRentalSystem::Forms
