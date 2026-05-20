// =============================================================================
// DatabaseManager.h
// KEY POINTS:
// 1. Singleton class — only one DB connection throughout the app lifetime
// 2. Uses MySQL Connector/NET (MySql.Data) via C++/CLI managed references
// 3. Provides ExecuteQuery (SELECT -> DataTable) and ExecuteNonQuery (INSERT/UPDATE/DELETE)
// 4. Connection string is configurable via SetConnectionString()
// 5. Thread-safe initialization with double-checked locking
// =============================================================================

#pragma once
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;
using namespace MySql::Data::MySqlClient;

namespace CarRentalSystem {
namespace Database {

    /// <summary>
    /// Singleton wrapper for MySQL database access.
    /// All forms call DatabaseManager::GetInstance() to execute queries.
    /// </summary>
    public ref class DatabaseManager {
    private:
        static DatabaseManager^ _instance = nullptr;
        static Object^          _lock     = gcnew Object();

        String^           _connectionString;
        MySqlConnection^  _connection;

        // Private constructor — forces use of GetInstance()
        DatabaseManager() {
            _connectionString = "Server=localhost;Port=3306;"
                                "Database=CarRentalDB;"
                                "Uid=root;Pwd=Dark_Joker1225;"
                                "CharSet=utf8mb4;";
            _connection = nullptr;
            RunMigrations();
        }

    private:
        void RunMigrations() {
            try {
                MySqlConnection^ conn = gcnew MySqlConnection(_connectionString);
                conn->Open();
                
                // Add VIN to Cars
                try {
                    MySqlCommand^ cmd = gcnew MySqlCommand("ALTER TABLE Cars ADD COLUMN VIN VARCHAR(17) NULL AFTER PlateNo;", conn);
                    cmd->ExecuteNonQuery();
                } catch (Exception^) {}

                // Add AddedAt to Cars
                try {
                    MySqlCommand^ cmd = gcnew MySqlCommand("ALTER TABLE Cars ADD COLUMN AddedAt DATETIME DEFAULT CURRENT_TIMESTAMP AFTER Description;", conn);
                    cmd->ExecuteNonQuery();
                } catch (Exception^) {}

                // Add UpdatedAt to Cars
                try {
                    MySqlCommand^ cmd = gcnew MySqlCommand("ALTER TABLE Cars ADD COLUMN UpdatedAt DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP AFTER AddedAt;", conn);
                    cmd->ExecuteNonQuery();
                } catch (Exception^) {}

                // Add OpenedAt to RepairOrders
                try {
                    MySqlCommand^ cmd = gcnew MySqlCommand("ALTER TABLE RepairOrders ADD COLUMN OpenedAt DATETIME DEFAULT CURRENT_TIMESTAMP AFTER FinalCost;", conn);
                    cmd->ExecuteNonQuery();
                } catch (Exception^) {}

                // Add ClosedAt to RepairOrders
                try {
                    MySqlCommand^ cmd = gcnew MySqlCommand("ALTER TABLE RepairOrders ADD COLUMN ClosedAt DATETIME NULL AFTER OpenedAt;", conn);
                    cmd->ExecuteNonQuery();
                } catch (Exception^) {}

                // Add UpdatedAt to RepairOrders
                try {
                    MySqlCommand^ cmd = gcnew MySqlCommand("ALTER TABLE RepairOrders ADD COLUMN UpdatedAt DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP AFTER ClosedAt;", conn);
                    cmd->ExecuteNonQuery();
                } catch (Exception^) {}

                conn->Close();
            } catch (Exception^) {}
        }

    public:
        // ---------------------------------------------------------------
        // GetInstance() — returns/creates the singleton
        // ---------------------------------------------------------------
        static DatabaseManager^ GetInstance() {
            if (_instance == nullptr) {
                System::Threading::Monitor::Enter(_lock);
                try {
                    if (_instance == nullptr)
                        _instance = gcnew DatabaseManager();
                } finally {
                    System::Threading::Monitor::Exit(_lock);
                }
            }
            return _instance;
        }

        // ---------------------------------------------------------------
        // SetConnectionString() — override default MySQL credentials
        // ---------------------------------------------------------------
        void SetConnectionString(String^ server, String^ port,
                                  String^ database, String^ user,
                                  String^ password) {
            _connectionString = String::Format(
                "Server={0};Port={1};Database={2};"
                "Uid={3};Pwd={4};CharSet=utf8mb4;",
                server, port, database, user, password);
        }

        // ---------------------------------------------------------------
        // GetConnectionString() — read current connection string
        // ---------------------------------------------------------------
        String^ GetConnectionString() { return _connectionString; }

        // ---------------------------------------------------------------
        // TestConnection() — returns true if MySQL is reachable
        // ---------------------------------------------------------------
        bool TestConnection() {
            try {
                MySqlConnection^ conn = gcnew MySqlConnection(_connectionString);
                conn->Open();
                conn->Close();
                return true;
            } catch (Exception^) {
                return false;
            }
        }

        // ---------------------------------------------------------------
        // ExecuteQuery() — run a SELECT and return a filled DataTable
        // ---------------------------------------------------------------
        DataTable^ ExecuteQuery(String^ sql) {
            return ExecuteQuery(sql, nullptr);
        }

        DataTable^ ExecuteQuery(String^ sql,
                                System::Collections::Generic::Dictionary<String^, Object^>^ parameters) {
            DataTable^ result = gcnew DataTable();
            try {
                MySqlConnection^ conn = gcnew MySqlConnection(_connectionString);
                MySqlCommand^    cmd  = gcnew MySqlCommand(sql, conn);

                // Bind parameters safely (prevents SQL injection)
                if (parameters != nullptr) {
                    for each (KeyValuePair<String^, Object^> kvp in parameters)
                        cmd->Parameters->AddWithValue(kvp.Key, kvp.Value);
                }

                MySqlDataAdapter^ adapter = gcnew MySqlDataAdapter(cmd);
                conn->Open();
                adapter->Fill(result);
                conn->Close();
            } catch (Exception^ ex) {
                System::Windows::Forms::MessageBox::Show(
                    "Database Error:\n" + ex->Message,
                    "DB Error",
                    System::Windows::Forms::MessageBoxButtons::OK,
                    System::Windows::Forms::MessageBoxIcon::Error);
            }
            return result;
        }

        // ---------------------------------------------------------------
        // ExecuteNonQuery() — run INSERT / UPDATE / DELETE
        // Returns number of rows affected (-1 on error)
        // ---------------------------------------------------------------
        int ExecuteNonQuery(String^ sql) {
            return ExecuteNonQuery(sql, nullptr);
        }

        int ExecuteNonQuery(String^ sql,
                            System::Collections::Generic::Dictionary<String^, Object^>^ parameters) {
            int rowsAffected = -1;
            try {
                MySqlConnection^ conn = gcnew MySqlConnection(_connectionString);
                MySqlCommand^    cmd  = gcnew MySqlCommand(sql, conn);

                if (parameters != nullptr) {
                    for each (KeyValuePair<String^, Object^> kvp in parameters)
                        cmd->Parameters->AddWithValue(kvp.Key, kvp.Value);
                }

                conn->Open();
                rowsAffected = cmd->ExecuteNonQuery();
                conn->Close();
            } catch (Exception^ ex) {
                System::Windows::Forms::MessageBox::Show(
                    "Database Error:\n" + ex->Message,
                    "DB Error",
                    System::Windows::Forms::MessageBoxButtons::OK,
                    System::Windows::Forms::MessageBoxIcon::Error);
            }
            return rowsAffected;
        }

        // ---------------------------------------------------------------
        // ExecuteScalar() — return first column of first row (e.g. COUNT, last INSERT ID)
        // ---------------------------------------------------------------
        Object^ ExecuteScalar(String^ sql,
                              System::Collections::Generic::Dictionary<String^, Object^>^ parameters) {
            Object^ result = nullptr;
            try {
                MySqlConnection^ conn = gcnew MySqlConnection(_connectionString);
                MySqlCommand^    cmd  = gcnew MySqlCommand(sql, conn);

                if (parameters != nullptr) {
                    for each (KeyValuePair<String^, Object^> kvp in parameters)
                        cmd->Parameters->AddWithValue(kvp.Key, kvp.Value);
                }

                conn->Open();
                result = cmd->ExecuteScalar();
                conn->Close();
            } catch (Exception^ ex) {
                System::Windows::Forms::MessageBox::Show(
                    "Database Error:\n" + ex->Message,
                    "DB Error",
                    System::Windows::Forms::MessageBoxButtons::OK,
                    System::Windows::Forms::MessageBoxIcon::Error);
            }
            return result;
        }
    };

}} // namespace CarRentalSystem::Database
