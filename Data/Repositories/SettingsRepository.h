// =============================================================================
// SettingsRepository.h — application settings (key-value store)
// =============================================================================

#pragma once

#include "../../Database/DatabaseManager.h"
#include "../../Models/Setting.h"
#include "../../Models/Transaction.h"
#include "CarRepository.h"
#include "RentalRepository.h"
#include "RepairRepository.h"
#include "TransactionRepository.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;

namespace CarRentalSystem {
namespace Data {

    public ref class SettingsRepository abstract sealed {
    private:
        static Database::DatabaseManager^ Db() {
            return Database::DatabaseManager::GetInstance();
        }

    public:
        static Dictionary<String^, String^>^ GetAll() {
            DataTable^ dt = Db()->ExecuteQuery(
                L"SELECT SettingKey, SettingValue FROM Settings", nullptr);
            auto map = gcnew Dictionary<String^, String^>();
            for each (DataRow^ row in dt->Rows) {
                Models::Setting^ s = Models::Setting::FromDataRow(row);
                map[s->Key] = s->Value;
            }
            return map;
        }

        static String^ Get(String^ key, String^ defaultValue) {
            String^ sql = L"SELECT SettingValue FROM Settings WHERE SettingKey = @key";
            auto args = gcnew Dictionary<String^, Object^>();
            args->Add(L"@key", key);
            Object^ val = Db()->ExecuteScalar(sql, args);
            return val != nullptr ? val->ToString() : defaultValue;
        }

        static bool Set(String^ key, String^ value) {
            String^ sql = L"UPDATE Settings SET SettingValue = @val WHERE SettingKey = @key";
            auto args = gcnew Dictionary<String^, Object^>();
            args->Add(L"@val", value);
            args->Add(L"@key", key);
            return Db()->ExecuteNonQuery(sql, args) > 0;
        }
    };

    public ref class DashboardRepository abstract sealed {
    public:
        static Models::DashboardMetrics^ LoadAdminMetrics() {
            Models::DashboardMetrics^ metrics = gcnew Models::DashboardMetrics();
            metrics->TotalCars       = Data::CarRepository::CountAll();
            metrics->ActiveRentals   = Data::RentalRepository::CountActive();
            metrics->PendingRepairs  = Data::RepairRepository::CountPending();
            metrics->TotalPaidRevenue = Data::TransactionRepository::GetTotalPaidRevenue();
            return metrics;
        }
    };

}} // namespace CarRentalSystem::Data
