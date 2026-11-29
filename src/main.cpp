#include"QuanLySach.h"
#include "QuanLyMuonTra.h"
#include "QuanLyDocGia"
int main()
{
    int chon;
    HashTable quanLyDocGia;
    khoiTaoHashTable(quanLyDocGia, 10);
    do {
        cout << "\n========== QUAN LY THU VIEN ==========\n";
        cout << "1. Quan ly sach\n";
        cout << "2. Quan ly doc gia\n";
        cout << "0. Thoat\n";
        cout << "======================================\n";
        cout << "Nhap lua chon: ";
        cin >> chon;

        switch (chon) {
        case 1:
            MenuQuanLySach();
            break;

        case 2:
            runMenu(quanLyDocGia);
            break;

        case 0:
            cout << "Thoat chuong trinh!\n";
            break;

        default:
            cout << "Lua chon khong hop le! Vui long nhap lai.\n";
        }

    } while (chon != 0);
}
    return 0;
}