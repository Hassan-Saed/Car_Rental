// =============================================================================
// RentalRepository.h — rental contracts
// =============================================================================

#pragma once

#include "../../Database/DatabaseManager.h"
#include "../../Models/Rental.h"
#include "../../Models/Enums.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;

namespace CarRentalSystem {
namespace Data {

    public ref class RentalRepository abstract sealed {
    private:
        static Database::DatabaseManager^ Db() {
            return Database::DatabaseManager::GetInstance();
        }

    public:
        static int Create(int customerId, int carId, DateTime startDate,
                            DateTime endDate, double totalCost) {
            String^ sql = L"INSERT INTO Rentals (CustomerID, CarID, StartDate, EndDate, TotalCost, Status) "
                          L"VALUES (@cid, @carId, @sdate, @edate, @total, 'active'); "
                          L"SELECT LAST_INSERT_ID();";
            auto args = gcnew Dictionary<String^, Object^>();
            args->Add(L"@cid", customerId);
            args->Add(L"@carId", carId);
            args->Add(L"@sdate", startDate.ToString(L"yyyy-MM-dd"));
            args->Add(L"@edate", endDate.ToString(L"yyyy-MM-dd"));
            args->Add(L"@total", totalCost);

            Object^ id = Db()->ExecuteScalar(sql, args);
            return id != nullptr ? Convert::ToInt32(id) : -1;
        }

        static int CountActive() {
            Object^ result = Db()->ExecuteScalar(
                L"SELECT COUNT(*) FROM Rentals WHERE Status = 'active'", nullptr);
            return result != nullptr ? Convert::ToInt32(result) : 0;
        }
    };

}} // namespace CarRentalSystem::Data
