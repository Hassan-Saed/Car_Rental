// =============================================================================
// CustomerRepository.h — customer profiles
// =============================================================================

#pragma once

#include "../../Database/DatabaseManager.h"
#include "../../Models/Customer.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;

namespace CarRentalSystem {
namespace Data {

    public ref class CustomerRepository abstract sealed {
    private:
        static Database::DatabaseManager^ Db() {
            return Database::DatabaseManager::GetInstance();
        }

    public:
        static Models::Customer^ GetByUserId(int userId) {
            String^ sql = L"SELECT c.*, u.Username FROM Customers c "
                          L"INNER JOIN Users u ON c.UserID = u.UserID "
                          L"WHERE c.UserID = @uid";
            auto args = gcnew Dictionary<String^, Object^>();
            args->Add(L"@uid", userId);
            DataTable^ dt = Db()->ExecuteQuery(sql, args);
            return dt->Rows->Count > 0 ? Models::Customer::FromDataRow(dt->Rows[0]) : nullptr;
        }

        static int GetCustomerIdByUserId(int userId) {
            Models::Customer^ customer = GetByUserId(userId);
            return customer != nullptr ? customer->CustomerID : -1;
        }

        static List<Models::Customer^>^ GetAll() {
            String^ sql = L"SELECT * FROM Customers ORDER BY FullName";
            DataTable^ dt = Db()->ExecuteQuery(sql, nullptr);
            List<Models::Customer^>^ list = gcnew List<Models::Customer^>();
            for each (DataRow^ row in dt->Rows) {
                list->Add(Models::Customer::FromDataRow(row));
            }
            return list;
        }
    };

}} // namespace CarRentalSystem::Data
