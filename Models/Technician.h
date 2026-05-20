// =============================================================================
// Technician.h — workshop staff entity
// =============================================================================

#pragma once

#include "../Data/ModelMapper.h"

using namespace System;
using namespace System::Data;

namespace CarRentalSystem {
namespace Models {

    public ref class Technician {
    public:
        property int TechnicianID;
        property String^ Name;
        property String^ Specialty;
        property String^ Phone;
        property bool IsActive;

        String^ GetDisplayName() {
            return String::IsNullOrEmpty(Specialty)
                ? Name
                : String::Format(L"{0} ({1})", Name, Specialty);
        }

        static Technician^ FromDataRow(DataRow^ row) {
            if (row == nullptr) return nullptr;
            Technician^ tech = gcnew Technician();
            tech->TechnicianID = Data::ModelMapper::GetInt32(row, L"TechnicianID", 0);
            tech->Name         = Data::ModelMapper::GetString(row, L"Name", L"");
            tech->Specialty    = Data::ModelMapper::GetString(row, L"Specialty", L"");
            tech->Phone        = Data::ModelMapper::GetString(row, L"Phone", L"");
            tech->IsActive     = Data::ModelMapper::GetBool(row, L"IsActive", true);
            return tech;
        }
    };

}} // namespace CarRentalSystem::Models
