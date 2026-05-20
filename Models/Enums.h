// =============================================================================
// Enums.h — type-safe domain constants (maps to MySQL ENUM columns)
// =============================================================================

#pragma once

using namespace System;

namespace CarRentalSystem {
namespace Models {

    public ref class UserRole abstract sealed {
    public:
        static initonly String^ Admin    = L"admin";
        static initonly String^ Customer = L"customer";
        static bool IsAdmin(String^ role) { return role == Admin; }
    };

    public ref class CarStatus abstract sealed {
    public:
        static initonly String^ Available   = L"available";
        static initonly String^ Rented      = L"rented";
        static initonly String^ UnderRepair = L"under_repair";
        static initonly String^ Sold        = L"sold";
    };

    public ref class CarListingType abstract sealed {
    public:
        static initonly String^ Rental = L"rental";
        static initonly String^ Sale   = L"sale";
        static initonly String^ Both   = L"both";
        static bool SupportsRental(String^ type) {
            return type == Rental || type == Both;
        }
        static bool SupportsSale(String^ type) {
            return type == Sale || type == Both;
        }
    };

    public ref class RentalStatus abstract sealed {
    public:
        static initonly String^ Active    = L"active";
        static initonly String^ Completed = L"completed";
        static initonly String^ Cancelled = L"cancelled";
    };

    public ref class RepairStatus abstract sealed {
    public:
        static initonly String^ Open       = L"open";
        static initonly String^ InProgress = L"in_progress";
        static initonly String^ Done       = L"done";
        static initonly String^ Delivered  = L"delivered";
    };

    public ref class TransactionStatus abstract sealed {
    public:
        static initonly String^ Pending = L"pending";
        static initonly String^ Paid    = L"paid";
        static initonly String^ Overdue = L"overdue";
    };

    public ref class TransactionType abstract sealed {
    public:
        static initonly String^ Rental = L"rental";
        static initonly String^ Repair = L"repair";
        static initonly String^ Sale   = L"sale";
    };

    public ref class PaymentMethod abstract sealed {
    public:
        static initonly String^ Cash     = L"Cash";
        static initonly String^ Card     = L"Card";
        static initonly String^ Instapay = L"Instapay";
    };

}} // namespace CarRentalSystem::Models
