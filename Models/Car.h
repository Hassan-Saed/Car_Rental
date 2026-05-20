// =============================================================================
// Car.h — vehicle inventory entity (Cars table)
// =============================================================================

#pragma once

#include "../Data/ModelMapper.h"
#include "Enums.h"

using namespace System;
using namespace System::Data;

namespace CarRentalSystem {
namespace Models {

    public ref class Car {
    public:
        property int CarID;
        property String^ Brand;
        property String^ Model;
        property int CarYear;
        property String^ Color;
        property String^ PlateNo;
        property String^ VIN;
        property String^ Category;
        property String^ ListingType;
        property double DailyRate;
        property double SalePrice;
        property String^ Status;
        property String^ ImagePath;
        property int Mileage;
        property String^ FuelType;
        property String^ Transmission;
        property String^ Description;
        property DateTime AddedAt;
        property DateTime UpdatedAt;

        String^ GetFullName() {
            return String::Format(L"{0} {1} ({2})", Brand, Model, CarYear);
        }

        String^ GetPriceSummary() {
            String^ text = L"";
            if (CarListingType::SupportsRental(this->ListingType))
                text += String::Format(L"Rent: {0:N0} EGP/day\n", DailyRate);
            if (CarListingType::SupportsSale(this->ListingType))
                text += String::Format(L"Buy: {0:N0} EGP\n", SalePrice);
            text += L"Status: " + Status->ToUpper();
            return text;
        }

        bool IsAvailable() { return Status == CarStatus::Available; }
        bool CanRent() { return IsAvailable() && CarListingType::SupportsRental(ListingType); }
        bool CanBuy()  { return IsAvailable() && CarListingType::SupportsSale(ListingType); }

        static Car^ FromDataRow(DataRow^ row) {
            if (row == nullptr) return nullptr;
            Car^ car = gcnew Car();
            car->CarID        = Data::ModelMapper::GetInt32(row, L"CarID", 0);
            car->Brand        = Data::ModelMapper::GetString(row, L"Brand", L"");
            car->Model        = Data::ModelMapper::GetString(row, L"Model", L"");
            car->CarYear      = Data::ModelMapper::GetInt32(row, L"CarYear", 0);
            car->Color        = Data::ModelMapper::GetString(row, L"Color", L"");
            car->PlateNo      = Data::ModelMapper::GetString(row, L"PlateNo", L"");
            car->VIN          = Data::ModelMapper::GetString(row, L"VIN", L"");
            car->Category     = Data::ModelMapper::GetString(row, L"Category", L"Sedan");
            car->ListingType  = Data::ModelMapper::GetString(row, L"ListingType", CarListingType::Rental);
            car->DailyRate    = Data::ModelMapper::GetDouble(row, L"DailyRate", 0);
            car->SalePrice    = Data::ModelMapper::GetDouble(row, L"SalePrice", 0);
            car->Status       = Data::ModelMapper::GetString(row, L"Status", CarStatus::Available);
            car->ImagePath    = Data::ModelMapper::GetString(row, L"ImagePath", L"");
            car->Mileage      = Data::ModelMapper::GetInt32(row, L"Mileage", 0);
            car->FuelType     = Data::ModelMapper::GetString(row, L"FuelType", L"Petrol");
            car->Transmission = Data::ModelMapper::GetString(row, L"Transmission", L"Manual");
            car->Description  = Data::ModelMapper::GetString(row, L"Description", L"");
            car->AddedAt      = Data::ModelMapper::GetDateTime(row, L"AddedAt");
            car->UpdatedAt    = Data::ModelMapper::GetDateTime(row, L"UpdatedAt");
            return car;
        }
    };

}} // namespace CarRentalSystem::Models
