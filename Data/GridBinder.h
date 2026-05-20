// =============================================================================
// GridBinder.h — convert typed model lists to DataTable for DataGridView binding
// =============================================================================

#pragma once

#include "../Models/Transaction.h"
#include "../Models/RepairOrder.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;

namespace CarRentalSystem {
namespace Data {

    public ref class GridBinder abstract sealed {
    public:
        static DataTable^ ToGrid(List<Models::Transaction^>^ transactions, bool includeCustomer) {
            DataTable^ dt = gcnew DataTable();
            dt->Columns->Add(L"TransactionID", int::typeid);
            if (includeCustomer) dt->Columns->Add(L"Customer", String::typeid);
            dt->Columns->Add(L"Type", String::typeid);
            dt->Columns->Add(L"Amount", double::typeid);
            dt->Columns->Add(L"Method", String::typeid);
            dt->Columns->Add(L"Status", String::typeid);
            dt->Columns->Add(L"CreatedAt", DateTime::typeid);

            for each (Models::Transaction^ tx in transactions) {
                if (includeCustomer)
                    dt->Rows->Add(tx->TransactionID, tx->CustomerName, tx->GetDisplayType(),
                                  tx->Amount, tx->Method, tx->Status, tx->CreatedAt);
                else
                    dt->Rows->Add(tx->TransactionID, tx->GetDisplayType(),
                                  tx->Amount, tx->Method, tx->Status, tx->CreatedAt);
            }
            return dt;
        }

        static DataTable^ ToGrid(List<Models::RepairOrder^>^ orders, bool adminView) {
            DataTable^ dt = gcnew DataTable();
            dt->Columns->Add(L"OrderID", int::typeid);
            if (adminView) dt->Columns->Add(L"Customer", String::typeid);
            dt->Columns->Add(L"PlateNo", String::typeid);
            dt->Columns->Add(L"ServiceType", String::typeid);
            if (adminView) dt->Columns->Add(L"Technician", String::typeid);
            dt->Columns->Add(L"Status", String::typeid);
            dt->Columns->Add(L"FinalCost", double::typeid);
            dt->Columns->Add(L"OpenedAt", DateTime::typeid);

            for each (Models::RepairOrder^ order in orders) {
                if (adminView)
                    dt->Rows->Add(order->OrderID, order->CustomerName, order->PlateNo,
                                  order->ServiceType, order->TechnicianName, order->Status,
                                  order->FinalCost, order->OpenedAt);
                else
                    dt->Rows->Add(order->OrderID, order->PlateNo, order->ServiceType,
                                  order->Status, order->FinalCost, order->OpenedAt);
            }
            return dt;
        }
    };

}} // namespace CarRentalSystem::Data
