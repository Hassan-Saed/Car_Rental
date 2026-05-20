// =============================================================================
// Customer.h — customer profile entity (Customers table)
// =============================================================================

#pragma once

#include "../Data/ModelMapper.h"

using namespace System;
using namespace System::Data;

namespace CarRentalSystem {
namespace Models {

    public ref class Customer {
    public:
        property int CustomerID;
        property int UserID;
        property String^ FullName;
        property String^ Phone;
        property String^ NationalID;
        property String^ Email;
        property String^ Address;
        property String^ LicenseNo;
        property int Points;
        property DateTime CreatedAt;
        property DateTime UpdatedAt;

        // Joined from Users when loaded with profile query
        property String^ Username;

        bool IsValid() {
            return !String::IsNullOrWhiteSpace(FullName) &&
                   !String::IsNullOrWhiteSpace(NationalID);
        }

        static Customer^ FromDataRow(DataRow^ row) {
            if (row == nullptr) return nullptr;
            Customer^ customer = gcnew Customer();
            customer->CustomerID = Data::ModelMapper::GetInt32(row, L"CustomerID", 0);
            customer->UserID     = Data::ModelMapper::GetInt32(row, L"UserID", 0);
            customer->FullName   = Data::ModelMapper::GetString(row, L"FullName", L"");
            customer->Phone      = Data::ModelMapper::GetString(row, L"Phone", L"");
            customer->NationalID = Data::ModelMapper::GetString(row, L"NationalID", L"");
            customer->Email      = Data::ModelMapper::GetString(row, L"Email", L"");
            customer->Address    = Data::ModelMapper::GetString(row, L"Address", L"");
            customer->LicenseNo  = Data::ModelMapper::GetString(row, L"LicenseNo", L"");
            customer->Points     = Data::ModelMapper::GetInt32(row, L"Points", 0);
            customer->CreatedAt  = Data::ModelMapper::GetDateTime(row, L"CreatedAt");
            customer->UpdatedAt  = Data::ModelMapper::GetDateTime(row, L"UpdatedAt");
            if (Data::ModelMapper::HasColumn(row, L"Username"))
                customer->Username = Data::ModelMapper::GetString(row, L"Username", L"");
            return customer;
        }
    };

}} // namespace CarRentalSystem::Models
