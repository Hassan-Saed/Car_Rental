// =============================================================================
// CarRepository.h — data access for Cars
// =============================================================================

#pragma once

#include "../../Database/DatabaseManager.h"
#include "../../Models/Car.h"
#include "../../Models/Enums.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;

namespace CarRentalSystem {
namespace Data {

    public ref class CarRepository abstract sealed {
    private:
        static Database::DatabaseManager^ Db() {
            return Database::DatabaseManager::GetInstance();
        }

        static List<Models::Car^>^ MapCars(DataTable^ dt) {
            List<Models::Car^>^ cars = gcnew List<Models::Car^>();
            if (dt == nullptr) return cars;
            for each (DataRow^ row in dt->Rows)
                cars->Add(Models::Car::FromDataRow(row));
            return cars;
        }

    public:
        static List<Models::Car^>^ Search(String^ listingFilter, String^ keyword) {
            String^ sql = L"SELECT * FROM Cars WHERE 1=1";
            auto args = gcnew Dictionary<String^, Object^>();

            if (listingFilter == L"Rental") {
                sql += L" AND ListingType IN ('rental', 'both')";
            } else if (listingFilter == L"Sale") {
                sql += L" AND ListingType IN ('sale', 'both')";
            }

            if (!String::IsNullOrWhiteSpace(keyword)) {
                sql += L" AND (Brand LIKE @kw OR Model LIKE @kw OR PlateNo LIKE @kw)";
                args->Add(L"@kw", L"%" + keyword->Trim() + L"%");
            }

            sql += L" ORDER BY Brand, Model";
            return MapCars(Db()->ExecuteQuery(sql, args));
        }

        static Models::Car^ GetById(int carId) {
            String^ sql = L"SELECT * FROM Cars WHERE CarID = @id";
            auto args = gcnew Dictionary<String^, Object^>();
            args->Add(L"@id", carId);
            DataTable^ dt = Db()->ExecuteQuery(sql, args);
            return dt->Rows->Count > 0 ? Models::Car::FromDataRow(dt->Rows[0]) : nullptr;
        }

        static bool UpdateStatus(int carId, String^ status) {
            String^ sql = L"UPDATE Cars SET Status = @status WHERE CarID = @id";
            auto args = gcnew Dictionary<String^, Object^>();
            args->Add(L"@status", status);
            args->Add(L"@id", carId);
            return Db()->ExecuteNonQuery(sql, args) > 0;
        }

        static double GetDailyRate(int carId) {
            Models::Car^ car = GetById(carId);
            return car != nullptr ? car->DailyRate : 0;
        }

        static bool Insert(Models::Car^ car) {
            String^ sql = L"INSERT INTO Cars (Brand, Model, CarYear, Color, PlateNo, VIN, Category, ListingType, DailyRate, SalePrice, Status, ImagePath, Mileage, FuelType, Transmission, Description) "
                          L"VALUES (@brand, @model, @year, @color, @plate, @vin, @category, @listingType, @dailyRate, @salePrice, @status, @imagePath, @mileage, @fuel, @transmission, @description)";
            auto args = gcnew Dictionary<String^, Object^>();
            args->Add(L"@brand", car->Brand);
            args->Add(L"@model", car->Model);
            args->Add(L"@year", car->CarYear);
            args->Add(L"@color", car->Color);
            args->Add(L"@plate", car->PlateNo);
            args->Add(L"@vin", car->VIN);
            args->Add(L"@category", car->Category);
            args->Add(L"@listingType", car->ListingType);
            args->Add(L"@dailyRate", car->DailyRate);
            args->Add(L"@salePrice", car->SalePrice);
            args->Add(L"@status", car->Status);
            args->Add(L"@imagePath", car->ImagePath);
            args->Add(L"@mileage", car->Mileage);
            args->Add(L"@fuel", car->FuelType);
            args->Add(L"@transmission", car->Transmission);
            args->Add(L"@description", car->Description);
            return Db()->ExecuteNonQuery(sql, args) > 0;
        }

        static int CountAll() {
            Object^ result = Db()->ExecuteScalar(L"SELECT COUNT(*) FROM Cars", nullptr);
            return result != nullptr ? Convert::ToInt32(result) : 0;
        }


    };

}} // namespace CarRentalSystem::Data
