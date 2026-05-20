// =============================================================================
// ModelMapper.h — safe DataRow -> typed value extraction
// =============================================================================

#pragma once

using namespace System;
using namespace System::Data;

namespace CarRentalSystem {
namespace Data {

    public ref class ModelMapper abstract sealed {
    public:
        static bool HasColumn(DataRow^ row, String^ column) {
            return row != nullptr && row->Table != nullptr &&
                   row->Table->Columns->Contains(column);
        }

        static String^ GetString(DataRow^ row, String^ column, String^ defaultValue) {
            if (!HasColumn(row, column) || row[column] == DBNull::Value)
                return defaultValue;
            return row[column]->ToString();
        }

        static int GetInt32(DataRow^ row, String^ column, int defaultValue) {
            if (!HasColumn(row, column) || row[column] == DBNull::Value)
                return defaultValue;
            return Convert::ToInt32(row[column]);
        }

        static double GetDouble(DataRow^ row, String^ column, double defaultValue) {
            if (!HasColumn(row, column) || row[column] == DBNull::Value)
                return defaultValue;
            return Convert::ToDouble(row[column]);
        }

        static DateTime GetDateTime(DataRow^ row, String^ column) {
            if (!HasColumn(row, column) || row[column] == DBNull::Value)
                return DateTime::MinValue;
            return Convert::ToDateTime(row[column]);
        }

        static Nullable<DateTime> GetNullableDateTime(DataRow^ row, String^ column) {
            if (!HasColumn(row, column) || row[column] == DBNull::Value)
                return Nullable<DateTime>();
            return Nullable<DateTime>(Convert::ToDateTime(row[column]));
        }

        static bool GetBool(DataRow^ row, String^ column, bool defaultValue) {
            if (!HasColumn(row, column) || row[column] == DBNull::Value)
                return defaultValue;
            return Convert::ToBoolean(row[column]);
        }
    };

}} // namespace CarRentalSystem::Data
