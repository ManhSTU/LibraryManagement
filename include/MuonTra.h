#pragma once
#include "QuanLySach.h"
#include "QuanLyDocGia.h"
#include "DangNhap.h"
#include <iomanip>

// ================== CAU TRUC PHIEU MUON ==================
struct PhieuMuon {
    string MaPhieu;      // ma phieu muon
    string CMND;         // CMND doc gia muon
    string ISBN;         // ma ISBN sach muon
    int NgayMuon;        // dinh dang YYYYMMDD
    int NgayHenTra;      // dinh dang YYYYMMDD
    int NgayTraThucTe;   // 0 neu chua tra
    bool DaTra;          // trang thai da tra hay chua
    double TienPhat;     // tien phat tre han (VND)
};

struct NodePM {
    PhieuMuon data;
    NodePM* next;
};

// ================== CAU TRUC LICH SU GIAO DICH ==================
struct LichSuGD {
    string MaPhieu;
    string CMND;
    string ISBN;
    string LoaiGD;       // "MUON" hoac "TRA"
    int NgayGD;          // dinh dang YYYYMMDD
    double SoTienPhat;
};

// ================== LOP QUAN LY MUON - TRA SACH ==================
class QuanLyMuonTra {
private:
    NodePM* headPM;

    LichSuGD* dsLichSu;
    int soLuongLS;
    int sucChuaLS;

    string filePhieuMacDinh;      // mac dinh "DataMacDinh\\PhieuMuon.bin"
    string fileLichSuMacDinh;     // mac dinh "DataMacDinh\\LichSuGD.bin"
    string fileLogVanBan;         // mac dinh "DataMacDinh\\log_giaodich.txt"
    static const int MAX_MUON_TOI_DA = 5;
    static const int PHI_PHAT_MOI_NGAY = 5000;

    void chenCuoiDSPM(const PhieuMuon& pm);
    void giaiPhongDSPM();
    void themLichSu(const LichSuGD& gd);
    void giaiPhongLichSu();

    bool ngayHopLe(int yyyymmdd) const;
    long long sangSoNgay(int yyyymmdd) const;

    void ghiMotPhieuMuon(ofstream& f, const PhieuMuon& pm) const;
    bool docMotPhieuMuon(ifstream& f, PhieuMuon& pm) const;
    void ghiMotLichSu(ofstream& f, const LichSuGD& gd) const;
    bool docMotLichSu(ifstream& f, LichSuGD& gd) const;
    void ghiLogGiaoDichTXT(const LichSuGD& gd) const;

public:
    QuanLyMuonTra(const string& filePM = "DataMacDinh\\PhieuMuon.bin",
                  const string& fileLS = "DataMacDinh\\LichSuGD.bin",
                  const string& fileLog = "DataMacDinh\\log_giaodich.txt");
    ~QuanLyMuonTra();

    NodePM* layHeadPhieuMuon() const;
    const LichSuGD* layMangLichSu() const;
    int laySoLuongLichSu() const;

    NodePM* timPhieuMuon(const string& maPhieu) const;
    int demSachDangMuon(const string& cmnd) const;
    bool coPhieuQuaHan(const string& cmnd, int ngayHienTai) const;

    void lapPhieuMuon(const QuanLyDocGia& qlDG, AVLSach& dmsach);
    void traSach(AVLSach& dmsach);
    void inDanhSachPhieuMuon() const;
    void inPhieuMuonCaNhan(const string& cmnd) const;
    void inLichSuGiaoDich() const;
    void inLichSuCaNhan(const string& cmnd) const;
    void thongKeMuonTra() const;

    void saoLuuTheoNgay() const;
    void xuatFilePhieuMuon(const string& tenFile, bool tuDongGhiDe = false) const;
    void docFilePhieuMuon(const string& tenFile, bool ghiDeDanhSachHienTai = true);
    void xuatFileLichSu(const string& tenFile) const;
    void docFileLichSu(const string& tenFile);
    void tuDongKhoiDongDuLieu();
    void tuDongLuuDuLieu() const;

    void MenuMuonTra(const QuanLyDocGia& qlDG, AVLSach& dmsach, int quyen, const string& cmndHienTai = "");
};
