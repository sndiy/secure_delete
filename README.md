# Secure Delete - Program Penghapusan File Aman

## Deskripsi
Program ini menghapus file dan folder secara aman dengan menimpa data beberapa kali sebelum menghapus, sehingga data tidak dapat dipulihkan dengan software recovery.

## Fitur
✅ Menimpa file dengan data acak 3 kali
✅ Pass terakhir dengan data nol
✅ Mendukung penghapusan file dan folder
✅ Integrasi dengan context menu Windows (klik kanan)
✅ Konfirmasi dialog sebelum menghapus
✅ Notifikasi sukses/gagal

## Cara Kompilasi

### Menggunakan MinGW-w64:
```bash
g++ -std=c++17 secure_delete.cpp -o secure_delete.exe -mwindows -static
```

### Menggunakan Visual Studio:
1. Buka Visual Studio
2. Create New Project → Windows Desktop Application
3. Copy code dari secure_delete.cpp
4. Build → Build Solution

### Menggunakan MSVC Command Line:
```cmd
cl /std:c++17 /EHsc secure_delete.cpp /link /SUBSYSTEM:WINDOWS user32.lib
```

## Cara Instalasi

1. **Kompilasi program** menjadi `secure_delete.exe`

2. **Letakkan file** di folder yang Anda inginkan, misalnya:
   ```
   C:\Program Files\SecureDelete\secure_delete.exe
   ```

3. **Jalankan install_context_menu.bat sebagai Administrator**:
   - Klik kanan pada `install_context_menu.bat`
   - Pilih "Run as administrator"
   - Tunggu hingga muncul pesan "Instalasi Berhasil!"

4. **Selesai!** Sekarang Anda bisa:
   - Klik kanan pada file atau folder
   - Pilih "Hapus Secara Aman"
   - Konfirmasi penghapusan

## Cara Menggunakan

### Melalui Context Menu:
1. Klik kanan pada file atau folder yang ingin dihapus
2. Pilih **"Hapus Secara Aman"**
3. Akan muncul dialog konfirmasi
4. Klik **"Yes"** untuk melanjutkan atau **"No"** untuk membatalkan
5. Program akan menimpa data beberapa kali lalu menghapusnya
6. Muncul notifikasi sukses atau error

### Melalui Command Line:
```cmd
secure_delete.exe "C:\path\to\file.txt"
secure_delete.exe "C:\path\to\folder"
```

## Cara Uninstall

1. Jalankan `uninstall_context_menu.bat` sebagai Administrator
2. Context menu akan dihapus dari Windows
3. Anda bisa menghapus file executable jika tidak diperlukan lagi

## Cara Kerja Program

1. **Verifikasi**: Program memeriksa apakah path adalah file atau folder
2. **Konfirmasi**: Menampilkan dialog konfirmasi kepada user
3. **Overwrite Pass 1-3**: Menimpa file dengan data random
4. **Final Pass**: Menimpa dengan data nol
5. **Delete**: Menghapus file/folder dari sistem
6. **Notifikasi**: Memberitahu user hasil operasi

## Keamanan

Program ini menggunakan metode:
- ✅ 3 pass random data overwrite
- ✅ 1 pass zero overwrite
- ✅ Recursive deletion untuk folder
- ✅ Tidak dapat di-recover dengan software pemulihan standar

⚠️ **PERINGATAN**: 
- Data yang dihapus **TIDAK DAPAT** dipulihkan!
- Pastikan Anda yakin sebelum menghapus
- Untuk SSD, beberapa data mungkin masih tersisa karena wear leveling

## Persyaratan Sistem

- Windows 7/8/10/11
- C++ compiler dengan support C++17
- Hak akses Administrator (untuk instalasi context menu)

## File yang Disertakan

1. `secure_delete.cpp` - Source code utama
2. `install_context_menu.bat` - Script instalasi
3. `uninstall_context_menu.bat` - Script uninstal
4. `README.md` - Dokumentasi (file ini)

## Troubleshooting

### "Error: File secure_delete.exe tidak ditemukan!"
- Pastikan file .exe sudah dikompilasi
- Letakkan file .exe di folder yang sama dengan script .bat

### "Error: Script ini harus dijalankan sebagai Administrator!"
- Klik kanan pada file .bat
- Pilih "Run as administrator"

### "Gagal menghapus file/folder!"
- Pastikan file tidak sedang dibuka/digunakan
- Tutup semua program yang menggunakan file tersebut
- Coba jalankan program sebagai Administrator

## Lisensi

Program ini dibuat untuk tujuan edukasi dan penggunaan pribadi.
Gunakan dengan bijak dan bertanggung jawab.

## Catatan Penting

⚠️ **DISCLAIMER**: 
- Penggunaan program ini sepenuhnya tanggung jawab user
- Pastikan backup data penting sebelum menggunakan program ini
- Tidak ada garansi bahwa data 100% tidak dapat dipulihkan pada semua jenis storage
- Untuk keamanan maksimal pada SSD, gunakan fitur Secure Erase bawaan manufacturer
"# secure_delete" 
