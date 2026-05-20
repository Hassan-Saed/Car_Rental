// =============================================================================
// RepairOrder.h — repair job card + parts (RepairOrders / RepairParts tables)
// =============================================================================

#pragma once

#include "../Data/ModelMapper.h"
#include "Enums.h"

using namespace System;
using namespace System::Data;
using namespace System::Collections::Generic;

namespace CarRentalSystem {
namespace Models {

    public ref class RepairPart {
    public:
        property int PartID;
        property int OrderID;
        property String^ PartName;
        property int Quantity;
        property double UnitCost;

        double GetTotal() { return Quantity * UnitCost; }

        static RepairPart^ FromDataRow(DataRow^ row) {
            if (row == nullptr) return nullptr;
            RepairPart^ part = gcnew RepairPart();
            part->PartID   = Data::ModelMapper::GetInt32(row, L"PartID", 0);
            part->OrderID  = Data::ModelMapper::GetInt32(row, L"OrderID", 0);
            part->PartName = Data::ModelMapper::GetString(row, L"PartName", L"");
            part->Quantity = Data::ModelMapper::GetInt32(row, L"Quantity", 1);
            part->UnitCost = Data::ModelMapper::GetDouble(row, L"UnitCost", 0);
            return part;
        }
    };

    public ref class RepairOrder {
    public:
        property int OrderID;
        property int CustomerID;
        property int CarID;
        property String^ ServiceType;
        property String^ Description;
        property int TechnicianID;
        property String^ Status;
        property double EstimatedCost;
        property double FinalCost;
        property DateTime OpenedAt;
        property Nullable<DateTime> ClosedAt;
        property DateTime UpdatedAt;

        // Joined display fields
        property String^ CustomerName;
        property String^ PlateNo;
        property String^ TechnicianName;
        property List<RepairPart^>^ Parts;

        RepairOrder() {
            Parts = gcnew List<RepairPart^>();
        }

        double GetPartsTotal() {
            double sum = 0;
            for each (RepairPart^ part in Parts)
                sum += part->GetTotal();
            return sum;
        }

        bool IsOpen() {
            return Status == RepairStatus::Open || Status == RepairStatus::InProgress;
        }

        static RepairOrder^ FromDataRow(DataRow^ row) {
            if (row == nullptr) return nullptr;
            RepairOrder^ order = gcnew RepairOrder();
            order->OrderID       = Data::ModelMapper::GetInt32(row, L"OrderID", 0);
            order->CustomerID    = Data::ModelMapper::GetInt32(row, L"CustomerID", 0);
            order->CarID         = Data::ModelMapper::GetInt32(row, L"CarID", 0);
            order->ServiceType   = Data::ModelMapper::GetString(row, L"ServiceType", L"");
            order->Description   = Data::ModelMapper::GetString(row, L"Description", L"");
            order->TechnicianID  = Data::ModelMapper::GetInt32(row, L"TechnicianID", 0);
            order->Status        = Data::ModelMapper::GetString(row, L"Status", RepairStatus::Open);
            order->EstimatedCost = Data::ModelMapper::GetDouble(row, L"EstimatedCost", 0);
            order->FinalCost     = Data::ModelMapper::GetDouble(row, L"FinalCost", 0);
            order->OpenedAt      = Data::ModelMapper::GetDateTime(row, L"OpenedAt");
            order->ClosedAt      = Data::ModelMapper::GetNullableDateTime(row, L"ClosedAt");
            order->UpdatedAt     = Data::ModelMapper::GetDateTime(row, L"UpdatedAt");
            if (Data::ModelMapper::HasColumn(row, L"Customer"))
                order->CustomerName = Data::ModelMapper::GetString(row, L"Customer", L"");
            else if (Data::ModelMapper::HasColumn(row, L"FullName"))
                order->CustomerName = Data::ModelMapper::GetString(row, L"FullName", L"");
            order->PlateNo       = Data::ModelMapper::GetString(row, L"PlateNo", L"");
            if (Data::ModelMapper::HasColumn(row, L"Technician"))
                order->TechnicianName = Data::ModelMapper::GetString(row, L"Technician", L"");
            else if (Data::ModelMapper::HasColumn(row, L"Name"))
                order->TechnicianName = Data::ModelMapper::GetString(row, L"Name", L"");
            return order;
        }
    };

}} // namespace CarRentalSystem::Models
