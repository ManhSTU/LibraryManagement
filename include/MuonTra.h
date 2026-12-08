#ifndef MUONTRA_H
#define MUONTRA_H

#define _CRT_SECURE_NO_WARNINGS
#include "QuanLyDocGia.h"
#include <string>

struct SachKho {
    char isbn[25];
    char tenSach[60];
    int tongSoLuong;
    int dangMuon;
};

struct PhieuMuon {
    char maPhieu[20];
    char cmnd[20];
    char isbn[25];
    int ngayMuon;      // YYYYMMDD
    int ngayHenTra;    // YYYYMMDD
    int ngayTraThucTe; // 0 neu chua tra
    bool daTra;
    double tienPhat;
    PhieuMuon* next;
};

struct LichSuGD {
    char maPhieu[20];
    char cmnd[20];
    char isbn[25];
    char loaiGD[20];   // MUON hoac TRA
    int ngayGD;
    double soTienPhat;
};

class QuanLyMuonTra {
private:
    SachKho* dsSach;
    int soLuongSach;

    // Linked List cho phieu muon
    PhieuMuon* headPhieu;

    // Dynamic Array cho lich su giao dich
    LichSuGD* dsLichSu;
    int soLuongLS;
    int sucChuaLS;

    const std::string FILE_PHIEU = "phieumuon.bin";
    const std::string FILE_LICHSU = "lichsu.bin";
    const int MAX_MUON_TOI_DA = 5;
    const double PHI_PHAT_MOI_NGAY = 5000.0;

    long long sangSoNgay(int yyyymmdd) const;
    int timIndexSach(const char* isbn) const;
    void themLichSu(const char* maPhieu, const char* cmnd, const char* isbn,
        const char* loaiGD, int ngayGD, double tienPhat);

public:
    QuanLyMuonTra();
    ~QuanLyMuonTra();

    int demSachDangMuon(const char* cmnd) const;
    bool coPhieuQuaHan(const char* cmnd, int ngayHienTai) const;

    void hienThiKhoSach() const;
    void lapPhieuMuon(const QuanLyDocGia& qlDG);
    void traSach();
    void xemDanhSachPhieuMuon() const;
    void xemLichSuGiaoDich() const;

    void luuFile() const;
    void docFile();
};

#endif
