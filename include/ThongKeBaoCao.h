#pragma once
#include "QuanLySach.h"
#include "QuanLyDocGia.h"
#include "MuonTra.h"
#include "DangNhap.h"
#include <iomanip>

// ================== CAU TRUC DU LIEU THONG KE ==================
struct ThongKeNhom {
    string khoa;         // Thang (MM/YYYY), The loai, hoac CMND
    string moTa;         // Ten the loai hoac Ho ten doc gia
    int soLuotMuon;      // Tong so luot muon
};

struct ThongKeSachMuon {
    string ISBN;
    string TenSach;
    string TacGia;
    string TheLoai;
    int soLuotMuon;
};

struct ThongKeDocGiaMuon {
    string CMND;
    string HoTen;
    string LoaiThe;
    int soLuotMuon;
};

// ================== LOP THONG KE - BAO CAO ==================
class QuanLyThongKeBaoCao {
private:
    string fileBaoCaoTXT;       // mac dinh "FileChuyenBiet\\BaoCao_ThuVien.txt"
    string fileBaoCaoCSV;       // mac dinh "FileChuyenBiet\\BaoCao_ThuVien.csv"
    string fileTKThang;         // mac dinh "FileChuyenBiet\\TK_LuotMuon_Thang.txt"
    string fileTKTheLoai;       // mac dinh "FileChuyenBiet\\TK_LuotMuon_TheLoai.txt"
    string fileTKDocGia;        // mac dinh "FileChuyenBiet\\TK_LuotMuon_DocGia.txt"
    string fileTop10Sach;       // mac dinh "FileChuyenBiet\\Top10_SachMuon.txt"
    string fileTop10DocGia;     // mac dinh "FileChuyenBiet\\Top10_DocGiaMuon.txt"

    // Cac ham tong hop du lieu noi bo
    vector<ThongKeNhom> tongHopTheoThang(const QuanLyMuonTra& qlMT) const;
    vector<ThongKeNhom> tongHopTheoTheLoai(const QuanLyMuonTra& qlMT, AVLSach dmsach) const;
    vector<ThongKeNhom> tongHopTheoDocGia(const QuanLyMuonTra& qlMT, const QuanLyDocGia& qlDG) const;
    vector<ThongKeSachMuon> tongHopTop10Sach(const QuanLyMuonTra& qlMT, AVLSach dmsach) const;
    vector<ThongKeDocGiaMuon> tongHopTop10DocGia(const QuanLyMuonTra& qlMT, const QuanLyDocGia& qlDG) const;

    // Sao luu file bao cao theo ngay vao thu muc Backup
    void saoLuuFileBaoCao(const string& tenFile) const;

public:
    QuanLyThongKeBaoCao();
    ~QuanLyThongKeBaoCao();

    // ================== CAC CHUC NANG THONG KE & LUU FILE RIENG ==================
    void thongKeLuotMuonTheoThang(const QuanLyMuonTra& qlMT, bool tuDongLuu = true) const;
    void thongKeLuotMuonTheoTheLoai(const QuanLyMuonTra& qlMT, AVLSach dmsach, bool tuDongLuu = true) const;
    void thongKeLuotMuonTheoDocGia(const QuanLyMuonTra& qlMT, const QuanLyDocGia& qlDG, bool tuDongLuu = true) const;
    void thongKeTop10Sach(const QuanLyMuonTra& qlMT, AVLSach dmsach, bool tuDongLuu = true) const;
    void thongKeTop10DocGia(const QuanLyMuonTra& qlMT, const QuanLyDocGia& qlDG, bool tuDongLuu = true) const;

    // ================== XUAT BAO CAO TONG HOP TXT & CSV ==================
    void xuatBaoCaoTongHopTXT(const QuanLyMuonTra& qlMT, const QuanLyDocGia& qlDG, AVLSach dmsach, const string& tenFile = "") const;
    void xuatBaoCaoTongHopCSV(const QuanLyMuonTra& qlMT, const QuanLyDocGia& qlDG, AVLSach dmsach, const string& tenFile = "") const;
    void tuDongCapNhatTatCaBaoCao(const QuanLyMuonTra& qlMT, const QuanLyDocGia& qlDG, AVLSach dmsach) const;

    // ================== MENU THONG KE - BAO CAO ==================
    void MenuThongKeBaoCao(const QuanLyMuonTra& qlMT, const QuanLyDocGia& qlDG, AVLSach dmsach, int quyen);
};
