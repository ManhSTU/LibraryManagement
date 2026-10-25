#include "Menu.h"

#include <iostream>
#include <limits>

using namespace std;

// Xoa trang thai loi va cac ky tu con lai trong bo dem nhap.
void xuLyNhapSai()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Nhap lua chon trong khoang cho phep.
int nhapLuaChon(int luaChonNhoNhat, int luaChonLonNhat)
{
    int luaChon;

    while (true)
    {
        cout << "Nhap lua chon: ";

        if (cin >> luaChon)
        {
            xuLyNhapSai();

            if (luaChon >= luaChonNhoNhat && luaChon <= luaChonLonNhat)
            {
                return luaChon;
            }

            cout << "Lua chon khong hop le. Vui long nhap lai.\\n";
        }
        else
        {
            xuLyNhapSai();
            cout << "Vui long nhap mot so nguyen.\\n";
        }
    }
}

// ============================================================
// MENU CHINH
// ============================================================
void hienThiMenuChinh()
{
    int luaChon;

    do
    {
        cout << "\\n========== QUAN LY THU VIEN ==========\\n";
        cout << "1. Quan ly Sach\\n";
        cout << "2. Quan ly Doc gia\\n";
        cout << "3. Muon - Tra sach\\n";
        cout << "4. Thong ke - Bao cao\\n";
        cout << "0. Thoat chuong trinh\\n";
        cout << "======================================\\n";

        luaChon = nhapLuaChon(0, 4);

        switch (luaChon)
        {
            case 1:
                menuQuanLySach();
                break;

            case 2:
                menuQuanLyDocGia();
                break;

            case 3:
                menuMuonTraSach();
                break;

            case 4:
                menuThongKeBaoCao();
                break;

            case 0:
                cout << "Da thoat chuong trinh.\\n";
                break;
        }
    }
    while (luaChon != 0);
}

// ============================================================
//      QUAN LY SACH
// ============================================================
void menuQuanLySach()
{
    int luaChon;

    do
    {
        cout << "\\n============= QUAN LY SACH =============\\n";
        cout << "1. Them sach\\n";
        cout << "2. Xoa sach\\n";
        cout << "3. Sua sach\\n";
        cout << "4. Tim sach theo ma ISBN\\n";
        cout << "5. In danh muc sach sap xep theo ISBN\\n";
        cout << "6. Tim sach theo tien to ten (Autocomplete)\\n";
        cout << "7. Import danh muc sach tu file van ban\\n";
        cout << "8. Export danh muc sach ra file van ban\\n";
        cout << "0. Quay lai menu chinh\\n";
        cout << "=========================================\\n";

        luaChon = nhapLuaChon(0, 8);

        switch (luaChon)
        {
            case 1:
                // TODO: Goi ham them sach.
                break;

            case 2:
                // TODO: Goi ham xoa sach.
                break;

            case 3:
                // TODO: Goi ham sua sach.
                break;

            case 4:
                // TODO: Goi ham tim sach theo ISBN.
                break;

            case 5:
                // TODO: Goi ham in danh muc sach theo ISBN.
                break;

            case 6:
                // TODO: Goi ham tim sach theo tien to ten.
                break;

            case 7:
                // TODO: Goi ham import danh muc sach tu file van ban.
                break;

            case 8:
                // TODO: Goi ham export danh muc sach ra file van ban.
                break;

            case 0:
                break;
        }
    }
    while (luaChon != 0);
}

// ============================================================
//      QUAN LY DOC GIA
// ============================================================
void menuQuanLyDocGia()
{
    int luaChon;

    do
    {
        cout << "\\n============ QUAN LY DOC GIA ============\\n";
        cout << "1. Them doc gia\\n";
        cout << "2. Xoa doc gia\\n";
        cout << "3. Sua doc gia\\n";
        cout << "4. Tim doc gia theo CMND\\n";
        cout << "5. Thong ke doc gia theo loai the\\n";
        cout << "0. Quay lai menu chinh\\n";
        cout << "=========================================\\n";

        luaChon = nhapLuaChon(0, 5);

        switch (luaChon)
        {
            case 1:
                // TODO: Goi ham them doc gia.
                break;

            case 2:
                // TODO: Goi ham xoa doc gia.
                break;

            case 3:
                // TODO: Goi ham sua doc gia.
                break;

            case 4:
                // TODO: Goi ham tim doc gia theo CMND.
                break;

            case 5:
                // TODO: Goi ham thong ke doc gia theo loai the.
                break;

            case 0:
                break;
        }
    }
    while (luaChon != 0);
}

// ============================================================
//            MUON - TRA SACH
// ============================================================
void menuMuonTraSach()
{
    int luaChon;

    do
    {
        cout << "\\n============== MUON - TRA SACH ==============\\n";
        cout << "1. Lap phieu muon (Ma phieu, CMND, ISBN, ngay muon, ngay hen tra)\\n";
        cout << "2. Tra sach, cap nhat trang thai va tinh tien phat qua han\\n";
        cout << "3. Kiem tra rang buoc muon sach\\n";
        cout << "0. Quay lai menu chinh\\n";
        cout << "=============================================\\n";

        luaChon = nhapLuaChon(0, 3);

        switch (luaChon)
        {
            case 1:
                // TODO: Goi ham lap phieu muon.
                break;

            case 2:
                // TODO: Goi ham tra sach, cap nhat trang thai va tinh tien phat.
                break;

            case 3:
                // TODO: Goi ham kiem tra cac rang buoc muon sach.
                break;

            case 0:
                break;
        }
    }
    while (luaChon != 0);
}

// ============================================================
//         THONG KE - BAO CAO
// ============================================================
void menuThongKeBaoCao()
{
    int luaChon;

    do
    {
        cout << "\\n============= THONG KE - BAO CAO =============\\n";
        cout << "1. Dem luot muon theo thang\\n";
        cout << "2. Dem luot muon theo the loai\\n";
        cout << "3. Dem luot muon theo doc gia\\n";
        cout << "4. Top 10 sach duoc muon nhieu nhat\\n";
        cout << "5. Top 10 doc gia muon nhieu nhat\\n";
        cout << "6. Xuat bao cao ra file van ban\\n";
        cout << "0. Quay lai menu chinh\\n";
        cout << "==============================================\\n";

        luaChon = nhapLuaChon(0, 6);

        switch (luaChon)
        {
            case 1:
                // TODO: Goi ham dem luot muon theo thang.
                break;

            case 2:
                // TODO: Goi ham dem luot muon theo the loai.
                break;

            case 3:
                // TODO: Goi ham dem luot muon theo doc gia.
                break;

            case 4:
                // TODO: Goi ham hien thi Top 10 sach duoc muon nhieu nhat.
                break;

            case 5:
                // TODO: Goi ham hien thi Top 10 doc gia muon nhieu nhat.
                break;

            case 6:
                // TODO: Goi ham xuat bao cao ra file van ban.
                break;

            case 0:
                break;
        }
    }
    while (luaChon != 0);
}
