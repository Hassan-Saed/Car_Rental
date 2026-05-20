// =============================================================================
// User.h — login account entity (Users table)
// =============================================================================

#pragma once

#include "../Data/ModelMapper.h"
#include "Enums.h"

using namespace System;
using namespace System::Data;

namespace CarRentalSystem {
namespace Models {

    public ref class User {
    public:
        property int UserID;
        property String^ Username;
        property String^ PasswordHash;
        property String^ Role;
        property DateTime CreatedAt;

        bool IsAdmin() { return UserRole::IsAdmin(Role); }

        static User^ FromDataRow(DataRow^ row) {
            if (row == nullptr) return nullptr;
            User^ user = gcnew User();
            user->UserID       = Data::ModelMapper::GetInt32(row, L"UserID", 0);
            user->Username     = Data::ModelMapper::GetString(row, L"Username", L"");
            user->PasswordHash = Data::ModelMapper::GetString(row, L"PasswordHash", L"");
            user->Role         = Data::ModelMapper::GetString(row, L"Role", UserRole::Customer);
            user->CreatedAt    = Data::ModelMapper::GetDateTime(row, L"CreatedAt");
            return user;
        }
    };

}} // namespace CarRentalSystem::Models
