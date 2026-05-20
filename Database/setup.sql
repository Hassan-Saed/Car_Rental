-- =============================================================================
-- KEY POINTS:
-- 1. Creates the 'CarRentalDB' database and all system tables
-- 2. Establishes foreign key relationships between tables
-- 3. Seeds default admin user (admin / admin123 as SHA256 hash)
-- 4. Seeds Egyptian market car models: Hyundai, Optra, Sunny, MG
-- 5. Seeds technicians for the repair workshop
-- 6. Run this script once on initial setup
-- =============================================================================

CREATE DATABASE IF NOT EXISTS CarRentalDB
    CHARACTER SET utf8mb4
    COLLATE utf8mb4_unicode_ci;

USE CarRentalDB;

-- -----------------------------------------------
-- Table: Users (login accounts for admin/customers)
-- -----------------------------------------------
CREATE TABLE IF NOT EXISTS Users (
    UserID       INT AUTO_INCREMENT PRIMARY KEY,
    Username     VARCHAR(50)  UNIQUE NOT NULL,
    PasswordHash VARCHAR(256) NOT NULL,       -- SHA256 hex string
    Role         ENUM('admin','customer') DEFAULT 'customer',
    CreatedAt    DATETIME DEFAULT CURRENT_TIMESTAMP,
    UpdatedAt    DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
);

-- -----------------------------------------------
-- Table: Customers (full profile linked to a User)
-- -----------------------------------------------
CREATE TABLE IF NOT EXISTS Customers (
    CustomerID  INT AUTO_INCREMENT PRIMARY KEY,
    UserID      INT REFERENCES Users(UserID) ON DELETE SET NULL,
    FullName    VARCHAR(120) NOT NULL,
    Phone       VARCHAR(20),
    NationalID  VARCHAR(30) UNIQUE,
    Email       VARCHAR(100),
    Address     TEXT,
    LicenseNo   VARCHAR(30),
    Points      INT DEFAULT 0,
    CreatedAt   DATETIME DEFAULT CURRENT_TIMESTAMP,
    UpdatedAt   DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
);

-- -----------------------------------------------
-- Table: Cars (inventory for rental and/or sale)
-- -----------------------------------------------
CREATE TABLE IF NOT EXISTS Cars (
    CarID        INT AUTO_INCREMENT PRIMARY KEY,
    Brand        VARCHAR(50)  NOT NULL,
    Model        VARCHAR(100) NOT NULL,
    CarYear      INT,
    Color        VARCHAR(30),
    PlateNo      VARCHAR(20)  UNIQUE,
    VIN          VARCHAR(17)  NULL,
    Category     ENUM('Sedan','SUV','Hatchback','Pickup','Minivan') DEFAULT 'Sedan',
    ListingType  ENUM('rental','sale','both') DEFAULT 'rental',
    DailyRate    DECIMAL(10,2) DEFAULT 0,
    SalePrice    DECIMAL(10,2) DEFAULT 0,
    Status       ENUM('available','rented','under_repair','sold') DEFAULT 'available',
    ImagePath    VARCHAR(255),
    Mileage      INT DEFAULT 0,
    FuelType     ENUM('Petrol','Diesel','Electric','Hybrid') DEFAULT 'Petrol',
    Transmission ENUM('Manual','Automatic') DEFAULT 'Manual',
    Description  TEXT,
    AddedAt      DATETIME DEFAULT CURRENT_TIMESTAMP,
    UpdatedAt    DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    INDEX idx_cars_status (Status),
    INDEX idx_cars_listing (ListingType)
);

-- -----------------------------------------------
-- Table: Technicians (workshop staff)
-- -----------------------------------------------
CREATE TABLE IF NOT EXISTS Technicians (
    TechnicianID INT AUTO_INCREMENT PRIMARY KEY,
    Name         VARCHAR(100) NOT NULL,
    Specialty    VARCHAR(100),
    Phone        VARCHAR(20),
    IsActive     TINYINT(1) DEFAULT 1
);

-- -----------------------------------------------
-- Table: Rentals (rental contracts)
-- -----------------------------------------------
CREATE TABLE IF NOT EXISTS Rentals (
    RentalID    INT AUTO_INCREMENT PRIMARY KEY,
    CustomerID  INT,
    CarID       INT,
    StartDate   DATE NOT NULL,
    EndDate     DATE NOT NULL,
    TotalCost   DECIMAL(10,2) DEFAULT 0,
    Status      ENUM('active','completed','cancelled') DEFAULT 'active',
    Notes       TEXT,
    CreatedAt   DATETIME DEFAULT CURRENT_TIMESTAMP,
    UpdatedAt   DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    FOREIGN KEY (CustomerID) REFERENCES Customers(CustomerID) ON DELETE SET NULL,
    FOREIGN KEY (CarID)      REFERENCES Cars(CarID)           ON DELETE SET NULL,
    INDEX idx_rentals_status (Status)
);

-- -----------------------------------------------
-- Table: RepairOrders (repair job cards)
-- -----------------------------------------------
CREATE TABLE IF NOT EXISTS RepairOrders (
    OrderID       INT AUTO_INCREMENT PRIMARY KEY,
    CustomerID    INT,
    CarID         INT,
    ServiceType   VARCHAR(100) NOT NULL,
    Description   TEXT,
    TechnicianID  INT,
    Status        ENUM('open','in_progress','done','delivered') DEFAULT 'open',
    EstimatedCost DECIMAL(10,2) DEFAULT 0,
    FinalCost     DECIMAL(10,2) DEFAULT 0,
    OpenedAt      DATETIME DEFAULT CURRENT_TIMESTAMP,
    ClosedAt      DATETIME NULL,
    UpdatedAt     DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    FOREIGN KEY (CustomerID)   REFERENCES Customers(CustomerID)   ON DELETE SET NULL,
    FOREIGN KEY (CarID)        REFERENCES Cars(CarID)             ON DELETE SET NULL,
    FOREIGN KEY (TechnicianID) REFERENCES Technicians(TechnicianID) ON DELETE SET NULL,
    INDEX idx_repair_status (Status)
);

-- -----------------------------------------------
-- Table: RepairParts (parts used in each repair)
-- -----------------------------------------------
CREATE TABLE IF NOT EXISTS RepairParts (
    PartID   INT AUTO_INCREMENT PRIMARY KEY,
    OrderID  INT NOT NULL,
    PartName VARCHAR(100) NOT NULL,
    Quantity INT DEFAULT 1,
    UnitCost DECIMAL(10,2) DEFAULT 0,
    FOREIGN KEY (OrderID) REFERENCES RepairOrders(OrderID) ON DELETE CASCADE
);

-- -----------------------------------------------
-- Table: Transactions (all payments)
-- -----------------------------------------------
CREATE TABLE IF NOT EXISTS Transactions (
    TransactionID INT AUTO_INCREMENT PRIMARY KEY,
    CustomerID    INT,
    RelatedID     INT,
    RelatedType   ENUM('rental','repair','sale') NOT NULL,
    Amount        DECIMAL(10,2) NOT NULL,
    Method        ENUM('Cash','Card','Instapay') DEFAULT 'Cash',
    Status        ENUM('pending','paid','overdue') DEFAULT 'pending',
    PaidAt        DATETIME NULL,
    Notes         TEXT,
    CreatedAt     DATETIME DEFAULT CURRENT_TIMESTAMP,
    UpdatedAt     DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    FOREIGN KEY (CustomerID) REFERENCES Customers(CustomerID) ON DELETE SET NULL,
    INDEX idx_transactions_status (Status)
);

-- -----------------------------------------------
-- Table: Settings (key-value app config)
-- -----------------------------------------------
CREATE TABLE IF NOT EXISTS Settings (
    SettingKey   VARCHAR(50) PRIMARY KEY,
    SettingValue TEXT
);

-- =============================================================================
-- SEED DATA
-- =============================================================================

-- Default admin user
-- Password: Admin  =>  SHA256 hash
INSERT IGNORE INTO Users (Username, PasswordHash, Role)
VALUES ('Admin',
        'c1c224b03cd9bc7b6a86d77f5dace40191766c485cd55dc48caf9ac873335d6f',
        'admin');

-- Sample technicians (Egyptian workshop staff)
INSERT IGNORE INTO Technicians (Name, Specialty, Phone) VALUES
('Ahmed Samir',   'Engine & Transmission',  '01001234567'),
('Mohamed Adel',  'Electrical Systems',     '01112345678'),
('Karim Hassan',  'Body & Paint',           '01223456789'),
('Youssef Nabil', 'Tires & Suspension',     '01534567890');

-- Egyptian market car inventory
INSERT IGNORE INTO Cars
    (Brand, Model, CarYear, Color, PlateNo, Category, ListingType,
     DailyRate, SalePrice, Status, ImagePath, Mileage, FuelType, Transmission, Description)
VALUES
-- Optra (Chevrolet) - popular in Egypt
('Chevrolet','Optra 1.6 LS',       2024,'White',  'QHR-1234','Sedan','rental',  350,0,      'available','Cars Shops/Optra_2026.png',     8000, 'Petrol','Manual',   'Classic family sedan, popular in Egypt'),
('Chevrolet','Optra 1.8 LT',       2026,'Silver', 'NMK-5678','Sedan','both',    450,520000, 'available','Cars Shops/Optra_2026.png',     1200, 'Petrol','Automatic','Latest Optra with full options'),

-- Nissan Sunny - widely rented
('Nissan',   'Sunny 1.5 S',        2025,'Black',  'ADC-9012','Sedan','rental',  400,0,      'available','Cars Shops/Sunny_2026.png',     15000,'Petrol','Manual',   'Economical daily rental'),
('Nissan',   'Sunny 1.5 SV',       2026,'White',  'GHF-3456','Sedan','both',    500,580000, 'available','Cars Shops/Sunny_2026.png',     500,  'Petrol','Automatic','Brand new fully optioned'),

-- MG (very popular in Egypt post-2020)
('MG',       'MG5 1.5T Luxury',    2025,'Red',    'ZKL-7890','Sedan','both',    600,750000, 'available','Cars Shops/MG_5.png',          5000, 'Petrol','Automatic','MG5 luxury with panoramic roof'),
('MG',       'MG5 1.5T Standard',  2024,'Grey',   'PLM-2345','Sedan','rental',  500,0,      'available','Cars Shops/MG_5.png',          12000,'Petrol','Automatic','Popular MG5 standard trim'),

-- Hyundai
('Hyundai',  'Accent 1.4 GL',      2025,'White',  'BVN-6789','Sedan','rental',  380,0,      'available','Car Images/Car1.jpg',          9000, 'Petrol','Manual',   'Reliable compact sedan'),
('Hyundai',  'Elantra 1.6',        2026,'Pearl',  'WXY-0123','Sedan','both',    550,680000, 'available','Car Images/Car2.jpg',          2000, 'Petrol','Automatic','Premium Elantra fully loaded'),
('Hyundai',  'Tucson 2.0 4WD',     2025,'Black',  'RTU-4567','SUV',  'both',    800,1200000,'available','Car Images/Car3.jpg',          7000, 'Petrol','Automatic','Family SUV with 4WD'),

-- Kia
('Kia',      'Cerato 1.6 EX',      2025,'Blue',   'FGH-8901','Sedan','rental',  420,0,      'available','Car Images/Car4.jpg',          11000,'Petrol','Automatic','Sporty compact sedan'),
('Kia',      'Sportage 2.0',       2024,'Silver', 'JKL-2345','SUV',  'both',    750,1100000,'available','Car Images/Car5.jpg',          18000,'Petrol','Automatic','Stylish SUV perfect for families');

-- App default settings
INSERT IGNORE INTO Settings (SettingKey, SettingValue) VALUES
('company_name',    'Al-Nile Auto — Car Rental & Workshop'),
('company_address', 'Cairo, Egypt'),
('company_phone',   '01000000000'),
('currency',        'EGP'),
('theme',           'dark'),
('db_version',      '1.1');
