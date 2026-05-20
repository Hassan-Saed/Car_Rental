// =============================================================================
// Transaction.h — financial payment entity (Transactions table)
// =============================================================================

#pragma once

#include "../Data/ModelMapper.h"
#include "Enums.h"

using namespace System;
using namespace System::Data;

namespace CarRentalSystem {
namespace Models {

    public ref class Transaction {
    public:
        property int TransactionID;
        property int CustomerID;
        property int RelatedID;
        property String^ RelatedType;
        property double Amount;
        property String^ Method;
        property String^ Status;
        property Nullable<DateTime> PaidAt;
        property String^ Notes;
        property DateTime CreatedAt;
        property DateTime UpdatedAt;

        property String^ CustomerName;

        bool IsPaid() { return Status == TransactionStatus::Paid; }

        String^ GetDisplayType() {
            if (RelatedType == TransactionType::Rental) return L"Rental";
            if (RelatedType == TransactionType::Repair) return L"Repair";
            if (RelatedType == TransactionType::Sale)   return L"Sale";
            return RelatedType;
        }

        static Transaction^ FromDataRow(DataRow^ row) {
            if (row == nullptr) return nullptr;
            Transaction^ tx = gcnew Transaction();
            tx->TransactionID = Data::ModelMapper::GetInt32(row, L"TransactionID", 0);
            tx->CustomerID    = Data::ModelMapper::GetInt32(row, L"CustomerID", 0);
            tx->RelatedID     = Data::ModelMapper::GetInt32(row, L"RelatedID", 0);
            tx->RelatedType   = Data::ModelMapper::GetString(row, L"RelatedType", L"");
            if (Data::ModelMapper::HasColumn(row, L"Type"))
                tx->RelatedType = Data::ModelMapper::GetString(row, L"Type", tx->RelatedType);
            tx->Amount        = Data::ModelMapper::GetDouble(row, L"Amount", 0);
            tx->Method        = Data::ModelMapper::GetString(row, L"Method", PaymentMethod::Cash);
            tx->Status        = Data::ModelMapper::GetString(row, L"Status", TransactionStatus::Pending);
            tx->PaidAt        = Data::ModelMapper::GetNullableDateTime(row, L"PaidAt");
            tx->Notes         = Data::ModelMapper::GetString(row, L"Notes", L"");
            tx->CreatedAt     = Data::ModelMapper::GetDateTime(row, L"CreatedAt");
            tx->UpdatedAt     = Data::ModelMapper::GetDateTime(row, L"UpdatedAt");
            if (Data::ModelMapper::HasColumn(row, L"Customer"))
                tx->CustomerName = Data::ModelMapper::GetString(row, L"Customer", L"");
            return tx;
        }
    };

    public ref class DashboardMetrics {
    public:
        property int TotalCars;
        property int ActiveRentals;
        property int PendingRepairs;
        property double TotalPaidRevenue;
    };

}} // namespace CarRentalSystem::Models
