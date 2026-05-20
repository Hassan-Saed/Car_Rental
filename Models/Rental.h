// =============================================================================
// Rental.h — rental contract entity (Rentals table)
// =============================================================================

#pragma once

#include "../Data/ModelMapper.h"
#include "Enums.h"

using namespace System;
using namespace System::Data;

namespace CarRentalSystem {
namespace Models {

    public ref class Rental {
    public:
        property int RentalID;
        property int CustomerID;
        property int CarID;
        property DateTime StartDate;
        property DateTime EndDate;
        property double TotalCost;
        property String^ Status;
        property String^ Notes;
        property DateTime CreatedAt;
        property DateTime UpdatedAt;

        // Optional joined fields for list views
        property String^ CustomerName;
        property String^ CarTitle;
        property String^ PlateNo;

        int GetDurationDays() {
            TimeSpan ts = EndDate - StartDate;
            return (int)Math::Max(1.0, ts.TotalDays);
        }

        String^ GetDurationStr() {
            int days = GetDurationDays();
            return String::Format(L"{0} Day{1}", days, days > 1 ? L"s" : L"");
        }

        bool IsActive() { return Status == RentalStatus::Active; }

        static Rental^ FromDataRow(DataRow^ row) {
            if (row == nullptr) return nullptr;
            Rental^ rental = gcnew Rental();
            rental->RentalID   = Data::ModelMapper::GetInt32(row, L"RentalID", 0);
            rental->CustomerID = Data::ModelMapper::GetInt32(row, L"CustomerID", 0);
            rental->CarID      = Data::ModelMapper::GetInt32(row, L"CarID", 0);
            rental->StartDate  = Data::ModelMapper::GetDateTime(row, L"StartDate");
            rental->EndDate    = Data::ModelMapper::GetDateTime(row, L"EndDate");
            rental->TotalCost  = Data::ModelMapper::GetDouble(row, L"TotalCost", 0);
            rental->Status     = Data::ModelMapper::GetString(row, L"Status", RentalStatus::Active);
            rental->Notes      = Data::ModelMapper::GetString(row, L"Notes", L"");
            rental->CreatedAt  = Data::ModelMapper::GetDateTime(row, L"CreatedAt");
            rental->UpdatedAt  = Data::ModelMapper::GetDateTime(row, L"UpdatedAt");
            if (Data::ModelMapper::HasColumn(row, L"CustomerName"))
                rental->CustomerName = Data::ModelMapper::GetString(row, L"CustomerName", L"");
            if (Data::ModelMapper::HasColumn(row, L"CarTitle"))
                rental->CarTitle = Data::ModelMapper::GetString(row, L"CarTitle", L"");
            if (Data::ModelMapper::HasColumn(row, L"PlateNo"))
                rental->PlateNo = Data::ModelMapper::GetString(row, L"PlateNo", L"");
            return rental;
        }
    };

}} // namespace CarRentalSystem::Models
