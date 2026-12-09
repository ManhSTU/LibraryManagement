#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <windows.h>

using namespace std;

// ================== CAU HINH THU MUC LUU TRU ==================
const string DIR_MAC_DINH    = "DataMacDinh\\";
const string DIR_BACKUP      = "Backup\\";
const string DIR_CHUYEN_BIET = "FileChuyenBiet\\";

void khoiTaoThuMucHeThong();
string layTenFileCoBan(const string& duongDan);
string chuanHoaDuongDan(const string& tenFile, const string& thuMucMacDinh);
void saoLuuMotFileTheoNgay(const string& duongDanNguon);
void saoLuuToanBoHeThongTheoNgay();

// ================== HANG SO QUYEN & MAU SAC CONSOLE ==================
enum QuyenHan {
    QUYEN_CHUA_DANG_NHAP = 0,
    QUYEN_ADMIN = 1,
    QUYEN_THU_THU = 2,
    QUYEN_DOC_GIA = 3
};

// Ma xac nhan de dang ky tai khoan Thu thu (Admin cap)
const string CODE_ADMIN_TAO_THU_THU = "chophep";

// Mau sac console dac trung cho tung quyen
const int MAU_MAC_DINH = 7;   // Trang xam mac dinh
const int MAU_ADMIN = 12;     // Do sang (Admin - Toan quyen)
const int MAU_THU_THU = 11;   // Xanh ngoc sang (Thu thu - Nghiep vu)
const int MAU_DOC_GIA = 10;   // Xanh la sang (Doc gia - Tra cuu)

// ================== CAU TRUC TAI KHOAN ==================
struct TaiKhoan {
    string username;     // ten dang nhap
    string password;     // mat khau
    int quyen;           // 1: Admin, 2: Thu thu, 3: Doc gia
    string cmndLienKet;  // CMND tuong ung (dung cho Doc gia de truy xuat phieu muon ca nhan)
};

// ================== TIEN ICH MAU SAC CONSOLE ==================
void datMauConsole(int maMau);
void datMauTheoQuyen(int quyen);
void khoiPhucMauMacDinh();

// ================== QUAN LY TAI KHOAN & FILE ==================
class QuanLyTaiKhoan {
private:
    vector<TaiKhoan> dsTaiKhoan;
    string fileTaiKhoan;       // Mac dinh: "DataMacDinh\\accounts.txt"
    TaiKhoan taiKhoanHienTai;

    void khoiTaoTaiKhoanMacDinh();

public:
    QuanLyTaiKhoan(const string& tenFile = "DataMacDinh\\accounts.txt");
    ~QuanLyTaiKhoan();

    // Doc / Ghi file txt an toan
    void docFileTaiKhoan();
    void ghiFileTaiKhoan() const;
    void saoLuuTaiKhoanTheoNgay() const;
    string layFileTaiKhoan() const;

    // Nghiep vu tai khoan
    bool tonTaiUsername(const string& user) const;
    bool dangNhap();
    void dangXuat();
    void dangKyDocGia();
    void dangKyThuThu();
    void doiMatKhau();

    // Truy xuat thong tin dang nhap hien tai
    bool daDangNhap() const;
    int layQuyenHienTai() const;
    string layUsernameHienTai() const;
    string layCMNDHienTai() const;
    string layTenQuyen(int quyen) const;

    // Menu man hinh dang nhap / dang ky
    bool MenuDangNhap();
};
