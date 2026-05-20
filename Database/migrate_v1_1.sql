-- =============================================================================
-- migrate_v1_1.sql — schema enhancements (run once on existing CarRentalDB)
-- Adds: VIN, UpdatedAt audit columns, performance indexes
-- =============================================================================

USE CarRentalDB;

-- VIN on cars
ALTER TABLE Cars
    ADD COLUMN IF NOT EXISTS VIN VARCHAR(17) NULL AFTER PlateNo;

-- Audit timestamps
ALTER TABLE Users
    ADD COLUMN IF NOT EXISTS UpdatedAt DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP;

ALTER TABLE Customers
    ADD COLUMN IF NOT EXISTS UpdatedAt DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP;

ALTER TABLE Cars
    ADD COLUMN IF NOT EXISTS UpdatedAt DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP;

ALTER TABLE Rentals
    ADD COLUMN IF NOT EXISTS UpdatedAt DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP;

ALTER TABLE RepairOrders
    ADD COLUMN IF NOT EXISTS UpdatedAt DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP;

ALTER TABLE Transactions
    ADD COLUMN IF NOT EXISTS UpdatedAt DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP;

-- Indexes for common queries
CREATE INDEX IF NOT EXISTS idx_cars_status ON Cars (Status);
CREATE INDEX IF NOT EXISTS idx_cars_listing ON Cars (ListingType);
CREATE INDEX IF NOT EXISTS idx_rentals_status ON Rentals (Status);
CREATE INDEX IF NOT EXISTS idx_repair_status ON RepairOrders (Status);
CREATE INDEX IF NOT EXISTS idx_transactions_status ON Transactions (Status);
CREATE INDEX IF NOT EXISTS idx_customers_user ON Customers (UserID);

UPDATE Settings SET SettingValue = '1.1' WHERE SettingKey = 'db_version';
