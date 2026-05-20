// =============================================================================
// HashUtils.h
// KEY POINTS:
// 1. Provides static methods for hashing strings
// 2. Uses SHA256 from System::Security::Cryptography
// 3. Essential for securely storing and verifying passwords
// =============================================================================

#pragma once

using namespace System;
using namespace System::Text;
using namespace System::Security::Cryptography;

namespace CarRentalSystem {
namespace Utils {

    public ref class HashUtils {
    public:
        // ---------------------------------------------------------------
        // ComputeSHA256() — returns hex string of the hash
        // ---------------------------------------------------------------
        static String^ ComputeSHA256(String^ rawData) {
            if (String::IsNullOrEmpty(rawData)) {
                return String::Empty;
            }

            // Create a SHA256
            SHA256^ sha256Hash = SHA256::Create();
            
            // ComputeHash - returns byte array
            array<Byte>^ bytes = sha256Hash->ComputeHash(Encoding::UTF8->GetBytes(rawData));

            // Convert byte array to a string
            StringBuilder^ builder = gcnew StringBuilder();
            for (int i = 0; i < bytes->Length; i++) {
                builder->Append(bytes[i].ToString("x2"));
            }
            return builder->ToString();
        }

        // ---------------------------------------------------------------
        // VerifyHash() — checks if raw string matches a stored hash
        // ---------------------------------------------------------------
        static bool VerifyHash(String^ rawData, String^ storedHash) {
            String^ hashOfInput = ComputeSHA256(rawData);
            
            // Create a StringComparer and compare the hashes
            StringComparer^ comparer = StringComparer::OrdinalIgnoreCase;

            return comparer->Compare(hashOfInput, storedHash) == 0;
        }
    };

}} // namespace CarRentalSystem::Utils
