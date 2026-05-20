// =============================================================================
// UserRepository.h — authentication and user accounts
// =============================================================================

#pragma once

#include "../../Database/DatabaseManager.h"
#include "../../Models/User.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;

namespace CarRentalSystem {
namespace Data {

    public ref class UserRepository abstract sealed {
    private:
        static Database::DatabaseManager^ Db() {
            return Database::DatabaseManager::GetInstance();
        }

    public:
        static Models::User^ FindByUsername(String^ username) {
            String^ sql = L"SELECT UserID, Username, PasswordHash, Role, CreatedAt "
                          L"FROM Users WHERE Username = @user";
            auto args = gcnew Dictionary<String^, Object^>();
            args->Add(L"@user", username->Trim());
            DataTable^ dt = Db()->ExecuteQuery(sql, args);
            return dt->Rows->Count > 0 ? Models::User::FromDataRow(dt->Rows[0]) : nullptr;
        }

        static int RegisterCustomer(String^ username, String^ passwordHash,
                                    String^ fullName, String^ phone, String^ nationalId) {
            String^ sqlUser = L"INSERT INTO Users (Username, PasswordHash, Role) "
                              L"VALUES (@user, @hash, 'customer'); SELECT LAST_INSERT_ID();";
            auto argsUser = gcnew Dictionary<String^, Object^>();
            argsUser->Add(L"@user", username);
            argsUser->Add(L"@hash", passwordHash);

            Object^ newIdObj = Db()->ExecuteScalar(sqlUser, argsUser);
            if (newIdObj == nullptr) return -1;

            int userId = Convert::ToInt32(newIdObj);
            String^ sqlCust = L"INSERT INTO Customers (UserID, FullName, Phone, NationalID) "
                              L"VALUES (@uid, @name, @phone, @nid)";
            auto argsCust = gcnew Dictionary<String^, Object^>();
            argsCust->Add(L"@uid", userId);
            argsCust->Add(L"@name", fullName);
            argsCust->Add(L"@phone", phone);
            argsCust->Add(L"@nid", nationalId);

            return Db()->ExecuteNonQuery(sqlCust, argsCust) > 0 ? userId : -1;
        }
    };

}} // namespace CarRentalSystem::Data
