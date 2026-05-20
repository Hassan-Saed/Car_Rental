// =============================================================================
// TransactionRepository.h — payments and revenue
// =============================================================================

#pragma once

#include "../../Database/DatabaseManager.h"
#include "../../Models/Transaction.h"
#include "../../Models/Enums.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;

namespace CarRentalSystem {
namespace Data {

    public ref class TransactionRepository abstract sealed {
    private:
        static Database::DatabaseManager^ Db() {
            return Database::DatabaseManager::GetInstance();
        }

        static List<Models::Transaction^>^ MapTransactions(DataTable^ dt) {
            List<Models::Transaction^>^ list = gcnew List<Models::Transaction^>();
            if (dt == nullptr) return list;
            for each (DataRow^ row in dt->Rows)
                list->Add(Models::Transaction::FromDataRow(row));
            return list;
        }

    public:
        static List<Models::Transaction^>^ GetAllForAdmin() {
            String^ sql = L"SELECT t.TransactionID, c.FullName AS Customer, t.RelatedType AS Type, "
                          L"t.Amount, t.Method, t.Status, t.CreatedAt "
                          L"FROM Transactions t "
                          L"LEFT JOIN Customers c ON t.CustomerID = c.CustomerID "
                          L"ORDER BY t.TransactionID DESC";
            return MapTransactions(Db()->ExecuteQuery(sql, nullptr));
        }

        static List<Models::Transaction^>^ GetByUserId(int userId) {
            String^ sql = L"SELECT t.TransactionID, t.RelatedType AS Type, "
                          L"t.Amount, t.Method, t.Status, t.CreatedAt "
                          L"FROM Transactions t "
                          L"INNER JOIN Customers c ON t.CustomerID = c.CustomerID "
                          L"WHERE c.UserID = @uid ORDER BY t.TransactionID DESC";
            auto args = gcnew Dictionary<String^, Object^>();
            args->Add(L"@uid", userId);
            return MapTransactions(Db()->ExecuteQuery(sql, args));
        }

        static bool Create(int customerId, int relatedId, String^ relatedType, double amount) {
            String^ sql = L"INSERT INTO Transactions (CustomerID, RelatedID, RelatedType, Amount, Status) "
                          L"VALUES (@cid, @rid, @type, @amt, 'pending')";
            auto args = gcnew Dictionary<String^, Object^>();
            args->Add(L"@cid", customerId);
            args->Add(L"@rid", relatedId);
            args->Add(L"@type", relatedType);
            args->Add(L"@amt", amount);
            return Db()->ExecuteNonQuery(sql, args) > 0;
        }

        static double GetTotalPaidRevenue() {
            double total = 0;
            for each (Models::Transaction^ tx in GetAllForAdmin()) {
                if (tx->IsPaid()) total += tx->Amount;
            }
            return total;
        }
    };

}} // namespace CarRentalSystem::Data
