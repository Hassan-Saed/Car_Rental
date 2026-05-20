// =============================================================================
// RepairRepository.h — repair orders and parts
// =============================================================================

#pragma once

#include "../../Database/DatabaseManager.h"
#include "../../Models/RepairOrder.h"
#include "../../Models/Enums.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;

namespace CarRentalSystem {
namespace Data {

    public ref class RepairRepository abstract sealed {
    private:
        static Database::DatabaseManager^ Db() {
            return Database::DatabaseManager::GetInstance();
        }

        static List<Models::RepairOrder^>^ MapOrders(DataTable^ dt) {
            List<Models::RepairOrder^>^ orders = gcnew List<Models::RepairOrder^>();
            if (dt == nullptr) return orders;
            for each (DataRow^ row in dt->Rows)
                orders->Add(Models::RepairOrder::FromDataRow(row));
            return orders;
        }

    public:
        static List<Models::RepairOrder^>^ GetAllForAdmin() {
            String^ sql = L"SELECT r.OrderID, c.FullName AS Customer, car.PlateNo, r.ServiceType, "
                          L"t.Name AS Technician, r.Status, r.FinalCost, r.OpenedAt "
                          L"FROM RepairOrders r "
                          L"LEFT JOIN Customers c ON r.CustomerID = c.CustomerID "
                          L"LEFT JOIN Cars car ON r.CarID = car.CarID "
                          L"LEFT JOIN Technicians t ON r.TechnicianID = t.TechnicianID "
                          L"ORDER BY r.OrderID DESC";
            return MapOrders(Db()->ExecuteQuery(sql, nullptr));
        }

        static List<Models::RepairOrder^>^ GetByUserId(int userId) {
            String^ sql = L"SELECT r.OrderID, car.PlateNo, r.ServiceType, "
                          L"r.Status, r.FinalCost, r.OpenedAt "
                          L"FROM RepairOrders r "
                          L"INNER JOIN Customers c ON r.CustomerID = c.CustomerID "
                          L"LEFT JOIN Cars car ON r.CarID = car.CarID "
                          L"WHERE c.UserID = @uid ORDER BY r.OrderID DESC";
            auto args = gcnew Dictionary<String^, Object^>();
            args->Add(L"@uid", userId);
            return MapOrders(Db()->ExecuteQuery(sql, args));
        }

        static Models::RepairOrder^ GetById(int orderId) {
            String^ sql = L"SELECT r.*, c.FullName, car.PlateNo, t.Name AS Technician "
                          L"FROM RepairOrders r "
                          L"LEFT JOIN Customers c ON r.CustomerID = c.CustomerID "
                          L"LEFT JOIN Cars car ON r.CarID = car.CarID "
                          L"LEFT JOIN Technicians t ON r.TechnicianID = t.TechnicianID "
                          L"WHERE r.OrderID = @id";
            auto args = gcnew Dictionary<String^, Object^>();
            args->Add(L"@id", orderId);
            DataTable^ dt = Db()->ExecuteQuery(sql, args);
            return dt->Rows->Count > 0 ? Models::RepairOrder::FromDataRow(dt->Rows[0]) : nullptr;
        }

        static List<Models::RepairPart^>^ GetParts(int orderId) {
            String^ sql = L"SELECT PartID, OrderID, PartName, Quantity, UnitCost, "
                          L"(Quantity * UnitCost) AS Total FROM RepairParts WHERE OrderID = @id";
            auto args = gcnew Dictionary<String^, Object^>();
            args->Add(L"@id", orderId);
            DataTable^ dt = Db()->ExecuteQuery(sql, args);

            List<Models::RepairPart^>^ parts = gcnew List<Models::RepairPart^>();
            for each (DataRow^ row in dt->Rows)
                parts->Add(Models::RepairPart::FromDataRow(row));
            return parts;
        }

        static bool UpdateStatus(int orderId, String^ status) {
            String^ sql = L"UPDATE RepairOrders SET Status = @stat";
            if (status == Models::RepairStatus::Delivered)
                sql += L", ClosedAt = NOW()";
            sql += L" WHERE OrderID = @id";

            auto args = gcnew Dictionary<String^, Object^>();
            args->Add(L"@stat", status);
            args->Add(L"@id", orderId);
            return Db()->ExecuteNonQuery(sql, args) > 0;
        }

        static int CountPending() {
            Object^ result = Db()->ExecuteScalar(
                L"SELECT COUNT(*) FROM RepairOrders WHERE Status IN ('open', 'in_progress')",
                nullptr);
            return result != nullptr ? Convert::ToInt32(result) : 0;
        }

        // Create a new repair order. Returns new OrderID or -1 on failure.
        static int Create(int customerId, int carId, String^ serviceType, String^ description, double estimatedCost) {
            String^ sql = L"INSERT INTO RepairOrders (CustomerID, CarID, ServiceType, Description, TechnicianID, Status, EstimatedCost, FinalCost, OpenedAt, UpdatedAt)"
                         L" VALUES (@cid,@car,@svc,@desc,NULL,'open',@est,0,NOW(),NOW());";
            auto args = gcnew Dictionary<String^, Object^>();
            args->Add(L"@cid", customerId);
            args->Add(L"@car", carId);
            args->Add(L"@svc", serviceType);
            args->Add(L"@desc", description);
            args->Add(L"@est", estimatedCost);

            int rows = Db()->ExecuteNonQuery(sql, args);
            if (rows <= 0) return -1;
            Object^ idObj = Db()->ExecuteScalar(L"SELECT LAST_INSERT_ID();", nullptr);
            return idObj != nullptr ? Convert::ToInt32(idObj) : -1;
        }
    };

}} // namespace CarRentalSystem::Data
