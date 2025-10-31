#include <windows.h>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>
#include <random>

namespace fs = std::filesystem;

class SecureDelete {
private:
    std::random_device rd;
    std::mt19937 gen;
    
    // Menimpa file dengan data acak
    bool overwriteFile(const std::string& filepath, int passes = 3) {
        try {
            std::ifstream file(filepath, std::ios::binary | std::ios::ate);
            if (!file.is_open()) return false;
            
            std::streamsize size = file.tellg();
            file.close();
            
            if (size == 0) return true;
            
            std::uniform_int_distribution<> dis(0, 255);
            
            for (int pass = 0; pass < passes; ++pass) {
                std::ofstream outfile(filepath, std::ios::binary | std::ios::trunc);
                if (!outfile.is_open()) return false;
                
                // Tulis data acak
                for (std::streamsize i = 0; i < size; ++i) {
                    unsigned char randomByte = static_cast<unsigned char>(dis(gen));
                    outfile.write(reinterpret_cast<const char*>(&randomByte), 1);
                }
                outfile.flush();
                outfile.close();
            }
            
            // Pass terakhir dengan nol
            std::ofstream finalPass(filepath, std::ios::binary | std::ios::trunc);
            if (finalPass.is_open()) {
                std::vector<char> zeros(size, 0);
                finalPass.write(zeros.data(), size);
                finalPass.close();
            }
            
            return true;
        } catch (const std::exception& e) {
            std::cerr << "Error overwriting file: " << e.what() << std::endl;
            return false;
        }
    }
    
    // Hapus folder secara rekursif
    bool secureDeleteDirectory(const std::string& dirpath) {
        try {
            for (const auto& entry : fs::recursive_directory_iterator(dirpath)) {
                if (fs::is_regular_file(entry.path())) {
                    overwriteFile(entry.path().string());
                    fs::remove(entry.path());
                }
            }
            fs::remove_all(dirpath);
            return true;
        } catch (const std::exception& e) {
            std::cerr << "Error deleting directory: " << e.what() << std::endl;
            return false;
        }
    }

public:
    SecureDelete() : gen(rd()) {}
    
    bool secureDelete(const std::string& path) {
        try {
            if (fs::is_directory(path)) {
                return secureDeleteDirectory(path);
            } else if (fs::is_regular_file(path)) {
                if (overwriteFile(path)) {
                    fs::remove(path);
                    return true;
                }
                return false;
            }
            return false;
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
            return false;
        }
    }
};

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // Parse command line arguments
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    
    if (argc < 2) {
        MessageBoxW(NULL, L"Tidak ada file/folder yang dipilih!", L"Secure Delete", MB_ICONWARNING);
        return 1;
    }
    
    // Konversi path dari wide string ke string
    std::wstring wpath(argv[1]);
    std::string path(wpath.begin(), wpath.end());
    
    // Hapus tanda kutip jika ada
    if (path.front() == '"' && path.back() == '"') {
        path = path.substr(1, path.length() - 2);
    }
    
    // Konfirmasi dialog
    std::wstring message = L"Apakah Anda yakin ingin menghapus secara permanen:\n\n" + wpath + 
                           L"\n\nProses ini TIDAK DAPAT dibatalkan!\nData akan ditimpa beberapa kali sebelum dihapus.";
    
    int result = MessageBoxW(NULL, message.c_str(), L"Konfirmasi Hapus Aman", 
                            MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2);
    
    if (result == IDYES) {
        SecureDelete deleter;
        
        if (deleter.secureDelete(path)) {
            MessageBoxW(NULL, L"File/folder berhasil dihapus secara aman!", 
                       L"Sukses", MB_ICONINFORMATION);
        } else {
            MessageBoxW(NULL, L"Gagal menghapus file/folder!\nPastikan file tidak sedang digunakan.", 
                       L"Error", MB_ICONERROR);
        }
    }
    
    LocalFree(argv);
    return 0;
}