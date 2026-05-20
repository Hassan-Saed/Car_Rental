// =============================================================================
// Setting.h — key-value application configuration
// =============================================================================

#pragma once

#include "../Data/ModelMapper.h"

using namespace System;
using namespace System::Data;

namespace CarRentalSystem {
namespace Models {

    public ref class Setting {
    public:
        property String^ Key;
        property String^ Value;

        static Setting^ FromDataRow(DataRow^ row) {
            if (row == nullptr) return nullptr;
            Setting^ setting = gcnew Setting();
            setting->Key   = Data::ModelMapper::GetString(row, L"SettingKey", L"");
            setting->Value = Data::ModelMapper::GetString(row, L"SettingValue", L"");
            return setting;
        }
    };

    public ref class AppSettings abstract sealed {
    public:
        static initonly String^ CompanyName    = L"company_name";
        static initonly String^ CompanyPhone   = L"company_phone";
        static initonly String^ CompanyAddress = L"company_address";
        static initonly String^ Currency       = L"currency";
        static initonly String^ Theme          = L"theme";
        static initonly String^ DbVersion      = L"db_version";
    };

}} // namespace CarRentalSystem::Models
