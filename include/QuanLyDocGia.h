#pragma once
#include "QuanLySach.h"
#include "DangNhap.h"
#include <iomanip>
#include <chrono>

class QuanLyMuonTra;

// ================== CAU TRUC DU LIEU DOC GIA ==================
struct DocGia {
    string CMND;         // ma dinh danh (khoa chinh bam)
    string HoTen;        // ho va ten doc gia
    string Email;        // dia chi email
    string SDT;          // so dien thoai
    string LoaiThe;      // loai the (Sinh vien / Giang vien / VIP)
};

struct NodeDG {
    DocGia data;
    NodeDG* next;
};

// ================== LOP QUAN LY DOC GIA ==================
class QuanLyDocGia {
private:
    static const int HASH_SIZE = 101;
    NodeDG* buckets[HASH_SIZE];
    int soLuong;
    string fileMacDinh;                    // mac dinh "DataMacDinh\\DocGia.bin"

    int hamBamCMND(const string& cmnd) const;
    void chenVaoBangBam(const DocGia& dg);
    void giaiPhongBangBam();

    void ghiMotDocGia(ofstream& f, const DocGia& dg) const;
    bool docMotDocGia(ifstream& f, DocGia& dg) const;

public:
    QuanLyDocGia(const string& tenFileMacDinh = "DataMacDinh\\DocGia.bin");
    ~QuanLyDocGia();

    bool cmndHopLe(const string& cmnd) const;
    NodeDG* timTheoCMND(const string& cmnd) const;
    int laySoLuong() const;
    string layFileMacDinh() const;

    bool nhapThongTinDocGiaMoi(DocGia& dg) const;
    void themDocGia();
    void xoaDocGia(const QuanLyMuonTra& qlMT);
    void suaDocGia();
    void suaThongTinCaNhan(const string& cmndCaNhan);

    void timKiemDocGia() const;
    void inDanhSachDocGia() const;
    void thongKeTheoLoaiThe() const;
    void soSanhHieuNangTimKiem() const;

    void saoLuuTheoNgay() const;
    void xuatFile(const string& tenFile, bool tuDongGhiDe = false) const;
    void docFile(const string& tenFile, bool ghiDeDanhSachHienTai = true);
    void tuDongKhoiDongDuLieu();
    void tuDongLuuDuLieu() const;

    void MenuQuanLyDocGia(const QuanLyMuonTra& qlMT, int quyen, const string& cmndHienTai = "");
};
