// =============================================================================
// ImageUtils.h
// Robust and smart image loader that resolves paths across build and source dirs.
// =============================================================================

#pragma once

using namespace System;
using namespace System::IO;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace CarRentalSystem {
namespace Utils {

    public ref class ImageUtils {
    public:
        static Image^ LoadSafeImage(String^ relativePath) {
            if (String::IsNullOrEmpty(relativePath)) {
                return nullptr;
            }

            try {
                // Normalize slashes
                String^ normalizedPath = relativePath->Replace(L"/", L"\\");
                
                // Strip leading backslashes to prevent drive-root resolution issues
                while (normalizedPath->StartsWith(L"\\")) {
                    normalizedPath = normalizedPath->Substring(1);
                }

                String^ filename = Path::GetFileName(normalizedPath);

                // Define candidate base directories to look into
                array<String^>^ baseDirs = gcnew array<String^> {
                    Application::StartupPath,
                    Path::Combine(Application::StartupPath, L".."),
                    Path::Combine(Application::StartupPath, L"..\\.."),
                    Path::Combine(Application::StartupPath, L"..\\..\\.."),
                    L"d:\\3rd year Stud\\Semester2\\CarRentalSystem\\CarRentalSystem"
                };

                for each (String^ baseDir in baseDirs) {
                    if (String::IsNullOrEmpty(baseDir) || !Directory::Exists(baseDir)) {
                        continue;
                    }

                    // 1. Try absolute direct combine
                    String^ path1 = Path::Combine(baseDir, normalizedPath);
                    if (File::Exists(path1)) {
                        return Image::FromFile(path1);
                    }

                    // 2. Try under "images" subfolder
                    String^ path2 = Path::Combine(Path::Combine(baseDir, L"images"), normalizedPath);
                    if (File::Exists(path2)) {
                        return Image::FromFile(path2);
                    }

                    // 3. Try under "Car Images" subfolder
                    String^ path3 = Path::Combine(Path::Combine(baseDir, L"Car Images"), normalizedPath);
                    if (File::Exists(path3)) {
                        return Image::FromFile(path3);
                    }

                    // 4. Try just the filename in the "images" folder
                    if (!String::IsNullOrEmpty(filename)) {
                        String^ path4 = Path::Combine(Path::Combine(baseDir, L"images"), filename);
                        if (File::Exists(path4)) {
                            return Image::FromFile(path4);
                        }

                        String^ path5 = Path::Combine(baseDir, filename);
                        if (File::Exists(path5)) {
                            return Image::FromFile(path5);
                        }
                    }
                }

                // Internal Fallbacks for missing files
                if (!String::IsNullOrEmpty(filename)) {
                    // Map generic Car Images to existing high-quality image files
                    if (filename->Equals(L"Car1.jpg", StringComparison::OrdinalIgnoreCase)) {
                        return LoadSafeImage(L"images\\Optra_2026.png");
                    }
                    if (filename->Equals(L"Car2.jpg", StringComparison::OrdinalIgnoreCase)) {
                        return LoadSafeImage(L"images\\Sunny_2026.png");
                    }
                    if (filename->Equals(L"Car3.jpg", StringComparison::OrdinalIgnoreCase)) {
                        return LoadSafeImage(L"images\\MG_5.png");
                    }
                    if (filename->Equals(L"Car4.jpg", StringComparison::OrdinalIgnoreCase)) {
                        return LoadSafeImage(L"images\\Optra_2026.png");
                    }
                    if (filename->Equals(L"Car5.jpg", StringComparison::OrdinalIgnoreCase)) {
                        return LoadSafeImage(L"images\\Sunny_2026.png");
                    }
                    // Map missing user icon to a fallback
                    if (filename->Equals(L"user_01.png", StringComparison::OrdinalIgnoreCase)) {
                        return LoadSafeImage(L"images\\car_maintenance.png");
                    }
                }

                return nullptr;
            }
            catch (Exception^) {
                return nullptr;
            }
        }
    };

}} // namespace CarRentalSystem::Utils
