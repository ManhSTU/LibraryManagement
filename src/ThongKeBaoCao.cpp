#include "ThongKeBaoCao.h"

// ============================================================
//                  KHOI TAO & HUY
// ============================================================
QuanLyThongKeBaoCao::QuanLyThongKeBaoCao() {
    khoiTaoThuMucHeThong();
    fileBaoCaoTXT   = chuanHoaDuongDan("BaoCao_ThuVien.txt", DIR_CHUYEN_BIET);
    fileBaoCaoCSV   = chuanHoaDuongDan("BaoCao_ThuVien.csv", DIR_CHUYEN_BIET);
    fileTKThang     = chuanHoaDuongDan("TK_LuotMuon_Thang.txt", DIR_CHUYEN_BIET);
    fileTKTheLoai   = chuanHoaDuongDan("TK_LuotMuon_TheLoai.txt", DIR_CHUYEN_BIET);
    fileTKDocGia    = chuanHoaDuongDan("TK_LuotMuon_DocGia.txt", DIR_CHUYEN_BIET);
    fileTop10Sach   = chuanHoaDuongDan("Top10_SachMuon.txt", DIR_CHUYEN_BIET);
    fileTop10DocGia = chuanHoaDuongDan("Top10_DocGiaMuon.txt", DIR_CHUYEN_BIET);
}

QuanLyThongKeBaoCao::~QuanLyThongKeBaoCao() {}

void QuanLyThongKeBaoCao::saoLuuFileBaoCao(const string& tenFile) const {
    string duongDan = chuanHoaDuongDan(tenFile, DIR_CHUYEN_BIET);
    saoLuuMotFileTheoNgay(duongDan);
}

// ============================================================
//              CAC HAM TONG HOP DU LIEU THONG KE
// ============================================================
vector<ThongKeNhom> QuanLyThongKeBaoCao::tongHopTheoThang(const QuanLyMuonTra& qlMT) const {
    vector<ThongKeNhom> kq;
    const LichSuGD* dsLS = qlMT.layMangLichSu();
    int n = qlMT.laySoLuongLichSu();

    for (int i = 0; i < n; i++) {
        if (dsLS[i].LoaiGD != "MUON") continue;

        int nam = dsLS[i].NgayGD / 10000;
        int thang = (dsLS[i].NgayGD / 100) % 100;
        char buf[20];
        sprintf_s(buf, sizeof(buf), "%02d/%04d", thang, nam);
        string key = buf;

        bool timThay = false;
        for (size_t j = 0; j < kq.size(); j++) {
            if (kq[j].khoa == key) {
                kq[j].soLuotMuon++;
                timThay = true;
                break;
            }
        }
        if (!timThay) {
            kq.push_back({ key, "Thang " + key, 1 });
        }
    }

    sort(kq.begin(), kq.end(), [](const ThongKeNhom& a, const ThongKeNhom& b) {
        return a.khoa < b.khoa;
    });
    return kq;
}

vector<ThongKeNhom> QuanLyThongKeBaoCao::tongHopTheoTheLoai(const QuanLyMuonTra& qlMT, AVLSach dmsach) const {
    vector<ThongKeNhom> kq;
    const LichSuGD* dsLS = qlMT.layMangLichSu();
    int n = qlMT.laySoLuongLichSu();

    for (int i = 0; i < n; i++) {
        if (dsLS[i].LoaiGD != "MUON") continue;

        Node* s = TimISBN(dmsach, dsLS[i].ISBN);
        string theLoai = (s != NULL && !s->data.TheLoai.empty()) ? s->data.TheLoai : "Khac / Da xoa";

        bool timThay = false;
        for (size_t j = 0; j < kq.size(); j++) {
            if (kq[j].khoa == theLoai) {
                kq[j].soLuotMuon++;
                timThay = true;
                break;
            }
        }
        if (!timThay) {
            kq.push_back({ theLoai, theLoai, 1 });
        }
    }

    sort(kq.begin(), kq.end(), [](const ThongKeNhom& a, const ThongKeNhom& b) {
        return a.soLuotMuon > b.soLuotMuon;
    });
    return kq;
}

vector<ThongKeNhom> QuanLyThongKeBaoCao::tongHopTheoDocGia(const QuanLyMuonTra& qlMT, const QuanLyDocGia& qlDG) const {
    vector<ThongKeNhom> kq;
    const LichSuGD* dsLS = qlMT.layMangLichSu();
    int n = qlMT.laySoLuongLichSu();

    for (int i = 0; i < n; i++) {
        if (dsLS[i].LoaiGD != "MUON") continue;

        string cmnd = dsLS[i].CMND;
        NodeDG* dg = qlDG.timTheoCMND(cmnd);
        string hoTen = (dg != NULL && !dg->data.HoTen.empty()) ? dg->data.HoTen : "Doc gia chua cap nhat";

        bool timThay = false;
        for (size_t j = 0; j < kq.size(); j++) {
            if (kq[j].khoa == cmnd) {
                kq[j].soLuotMuon++;
                timThay = true;
                break;
            }
        }
        if (!timThay) {
            kq.push_back({ cmnd, hoTen, 1 });
        }
    }

    sort(kq.begin(), kq.end(), [](const ThongKeNhom& a, const ThongKeNhom& b) {
        return a.soLuotMuon > b.soLuotMuon;
    });
    return kq;
}

vector<ThongKeSachMuon> QuanLyThongKeBaoCao::tongHopTop10Sach(const QuanLyMuonTra& qlMT, AVLSach dmsach) const {
    vector<ThongKeSachMuon> ds;
    const LichSuGD* dsLS = qlMT.layMangLichSu();
    int n = qlMT.laySoLuongLichSu();

    for (int i = 0; i < n; i++) {
        if (dsLS[i].LoaiGD != "MUON") continue;

        string isbn = dsLS[i].ISBN;
        bool timThay = false;
        for (size_t j = 0; j < ds.size(); j++) {
            if (ds[j].ISBN == isbn) {
                ds[j].soLuotMuon++;
                timThay = true;
                break;
            }
        }
        if (!timThay) {
            Node* s = TimISBN(dmsach, isbn);
            if (s != NULL) {
                ds.push_back({ isbn, s->data.TenSach, s->data.TacGia, s->data.TheLoai, 1 });
            }
            else {
                ds.push_back({ isbn, "(Sach khong con trong kho)", "-", "-", 1 });
            }
        }
    }

    sort(ds.begin(), ds.end(), [](const ThongKeSachMuon& a, const ThongKeSachMuon& b) {
        return a.soLuotMuon > b.soLuotMuon;
    });

    if (ds.size() > 10) ds.resize(10);
    return ds;
}

vector<ThongKeDocGiaMuon> QuanLyThongKeBaoCao::tongHopTop10DocGia(const QuanLyMuonTra& qlMT, const QuanLyDocGia& qlDG) const {
    vector<ThongKeDocGiaMuon> ds;
    const LichSuGD* dsLS = qlMT.layMangLichSu();
    int n = qlMT.laySoLuongLichSu();

    for (int i = 0; i < n; i++) {
        if (dsLS[i].LoaiGD != "MUON") continue;

        string cmnd = dsLS[i].CMND;
        bool timThay = false;
        for (size_t j = 0; j < ds.size(); j++) {
            if (ds[j].CMND == cmnd) {
                ds[j].soLuotMuon++;
                timThay = true;
                break;
            }
        }
        if (!timThay) {
            NodeDG* dg = qlDG.timTheoCMND(cmnd);
            if (dg != NULL) {
                ds.push_back({ cmnd, dg->data.HoTen, dg->data.LoaiThe, 1 });
            }
            else {
                ds.push_back({ cmnd, "(Doc gia da xoa)", "-", 1 });
            }
        }
    }

    sort(ds.begin(), ds.end(), [](const ThongKeDocGiaMuon& a, const ThongKeDocGiaMuon& b) {
        return a.soLuotMuon > b.soLuotMuon;
    });

    if (ds.size() > 10) ds.resize(10);
    return ds;
}

// ============================================================
//         CAC CHUC NANG THONG KE & LUU FILE RIENG TUNG MUC
// ============================================================
void QuanLyThongKeBaoCao::thongKeLuotMuonTheoThang(const QuanLyMuonTra& qlMT, bool tuDongLuu) const {
    vector<ThongKeNhom> kq = tongHopTheoThang(qlMT);

    cout << "\n  --- THONG KE LUOT MUON THEO THANG ---\n";
    if (kq.empty()) {
        cout << "  Chua co du lieu muon sach.\n";
    }
    else {
        cout << "  " << left << setw(15) << "Thang/Nam" << setw(15) << "So luot muon" << "\n";
        cout << "  " << string(30, '-') << "\n";
        for (size_t i = 0; i < kq.size(); i++) {
            cout << "  " << left << setw(15) << kq[i].khoa << setw(15) << kq[i].soLuotMuon << "\n";
        }
    }

    if (tuDongLuu) {
        khoiTaoThuMucHeThong();
        saoLuuFileBaoCao(fileTKThang);
        ofstream f(fileTKThang.c_str(), ios::out | ios::trunc);
        if (f) {
            f << "========== THONG KE LUOT MUON THEO THANG ==========\n";
            f << left << setw(18) << "Thang/Nam" << setw(18) << "So luot muon" << "\n";
            f << string(36, '-') << "\n";
            for (size_t i = 0; i < kq.size(); i++) {
                f << left << setw(18) << kq[i].khoa << setw(18) << kq[i].soLuotMuon << "\n";
            }
            f.close();
            cout << "  [OK] Da luu thong ke ra file " << fileTKThang << "\n";
        }
    }
}

void QuanLyThongKeBaoCao::thongKeLuotMuonTheoTheLoai(const QuanLyMuonTra& qlMT, AVLSach dmsach, bool tuDongLuu) const {
    vector<ThongKeNhom> kq = tongHopTheoTheLoai(qlMT, dmsach);

    cout << "\n  --- THONG KE LUOT MUON THEO THE LOAI ---\n";
    if (kq.empty()) {
        cout << "  Chua co du lieu muon sach.\n";
    }
    else {
        cout << "  " << left << setw(25) << "The loai" << setw(15) << "So luot muon" << "\n";
        cout << "  " << string(40, '-') << "\n";
        for (size_t i = 0; i < kq.size(); i++) {
            cout << "  " << left << setw(25) << kq[i].khoa << setw(15) << kq[i].soLuotMuon << "\n";
        }
    }

    if (tuDongLuu) {
        khoiTaoThuMucHeThong();
        saoLuuFileBaoCao(fileTKTheLoai);
        ofstream f(fileTKTheLoai.c_str(), ios::out | ios::trunc);
        if (f) {
            f << "========== THONG KE LUOT MUON THEO THE LOAI ==========\n";
            f << left << setw(28) << "The loai" << setw(18) << "So luot muon" << "\n";
            f << string(46, '-') << "\n";
            for (size_t i = 0; i < kq.size(); i++) {
                f << left << setw(28) << kq[i].khoa << setw(18) << kq[i].soLuotMuon << "\n";
            }
            f.close();
            cout << "  [OK] Da luu thong ke ra file " << fileTKTheLoai << "\n";
        }
    }
}

void QuanLyThongKeBaoCao::thongKeLuotMuonTheoDocGia(const QuanLyMuonTra& qlMT, const QuanLyDocGia& qlDG, bool tuDongLuu) const {
    vector<ThongKeNhom> kq = tongHopTheoDocGia(qlMT, qlDG);

    cout << "\n  --- THONG KE LUOT MUON THEO DOC GIA ---\n";
    if (kq.empty()) {
        cout << "  Chua co du lieu muon sach.\n";
    }
    else {
        cout << "  " << left << setw(16) << "CMND"
            << setw(28) << "Ho ten doc gia"
            << setw(15) << "So luot muon" << "\n";
        cout << "  " << string(59, '-') << "\n";
        for (size_t i = 0; i < kq.size(); i++) {
            cout << "  " << left << setw(16) << kq[i].khoa
                << setw(28) << kq[i].moTa
                << setw(15) << kq[i].soLuotMuon << "\n";
        }
    }

    if (tuDongLuu) {
        khoiTaoThuMucHeThong();
        saoLuuFileBaoCao(fileTKDocGia);
        ofstream f(fileTKDocGia.c_str(), ios::out | ios::trunc);
        if (f) {
            f << "========== THONG KE LUOT MUON THEO DOC GIA ==========\n";
            f << left << setw(18) << "CMND"
                << setw(28) << "Ho ten doc gia"
                << setw(15) << "So luot muon" << "\n";
            f << string(61, '-') << "\n";
            for (size_t i = 0; i < kq.size(); i++) {
                f << left << setw(18) << kq[i].khoa
                    << setw(28) << kq[i].moTa
                    << setw(15) << kq[i].soLuotMuon << "\n";
            }
            f.close();
            cout << "  [OK] Da luu thong ke ra file " << fileTKDocGia << "\n";
        }
    }
}

void QuanLyThongKeBaoCao::thongKeTop10Sach(const QuanLyMuonTra& qlMT, AVLSach dmsach, bool tuDongLuu) const {
    vector<ThongKeSachMuon> top = tongHopTop10Sach(qlMT, dmsach);

    cout << "\n  --- TOP 10 SACH DUOC MUON NHIEU NHAT ---\n";
    if (top.empty()) {
        cout << "  Chua co du lieu muon sach.\n";
    }
    else {
        cout << "  " << left << setw(6) << "Hang"
            << setw(15) << "ISBN"
            << setw(28) << "Ten sach"
            << setw(18) << "The loai"
            << setw(10) << "Luot muon" << "\n";
        cout << "  " << string(77, '-') << "\n";
        for (size_t i = 0; i < top.size(); i++) {
            cout << "  " << left << setw(6) << (i + 1)
                << setw(15) << top[i].ISBN
                << setw(28) << top[i].TenSach
                << setw(18) << top[i].TheLoai
                << setw(10) << top[i].soLuotMuon << "\n";
        }
    }

    if (tuDongLuu) {
        khoiTaoThuMucHeThong();
        saoLuuFileBaoCao(fileTop10Sach);
        ofstream f(fileTop10Sach.c_str(), ios::out | ios::trunc);
        if (f) {
            f << "========== TOP 10 SACH DUOC MUON NHIEU NHAT ==========\n";
            f << left << setw(6) << "Hang"
                << setw(15) << "ISBN"
                << setw(28) << "Ten sach"
                << setw(18) << "The loai"
                << setw(10) << "Luot muon" << "\n";
            f << string(77, '-') << "\n";
            for (size_t i = 0; i < top.size(); i++) {
                f << left << setw(6) << (i + 1)
                    << setw(15) << top[i].ISBN
                    << setw(28) << top[i].TenSach
                    << setw(18) << top[i].TheLoai
                    << setw(10) << top[i].soLuotMuon << "\n";
            }
            f.close();
            cout << "  [OK] Da luu Top 10 sach ra file " << fileTop10Sach << "\n";
        }
    }
}

void QuanLyThongKeBaoCao::thongKeTop10DocGia(const QuanLyMuonTra& qlMT, const QuanLyDocGia& qlDG, bool tuDongLuu) const {
    vector<ThongKeDocGiaMuon> top = tongHopTop10DocGia(qlMT, qlDG);

    cout << "\n  --- TOP 10 DOC GIA MUON NHIEU NHAT ---\n";
    if (top.empty()) {
        cout << "  Chua co du lieu muon sach.\n";
    }
    else {
        cout << "  " << left << setw(6) << "Hang"
            << setw(16) << "CMND"
            << setw(26) << "Ho ten"
            << setw(15) << "Loai the"
            << setw(10) << "Luot muon" << "\n";
        cout << "  " << string(73, '-') << "\n";
        for (size_t i = 0; i < top.size(); i++) {
            cout << "  " << left << setw(6) << (i + 1)
                << setw(16) << top[i].CMND
                << setw(26) << top[i].HoTen
                << setw(15) << top[i].LoaiThe
                << setw(10) << top[i].soLuotMuon << "\n";
        }
    }

    if (tuDongLuu) {
        khoiTaoThuMucHeThong();
        saoLuuFileBaoCao(fileTop10DocGia);
        ofstream f(fileTop10DocGia.c_str(), ios::out | ios::trunc);
        if (f) {
            f << "========== TOP 10 DOC GIA MUON NHIEU NHAT ==========\n";
            f << left << setw(6) << "Hang"
                << setw(16) << "CMND"
                << setw(26) << "Ho ten"
                << setw(15) << "Loai the"
                << setw(10) << "Luot muon" << "\n";
            f << string(73, '-') << "\n";
            for (size_t i = 0; i < top.size(); i++) {
                f << left << setw(6) << (i + 1)
                    << setw(16) << top[i].CMND
                    << setw(26) << top[i].HoTen
                    << setw(15) << top[i].LoaiThe
                    << setw(10) << top[i].soLuotMuon << "\n";
            }
            f.close();
            cout << "  [OK] Da luu Top 10 doc gia ra file " << fileTop10DocGia << "\n";
        }
    }
}

// ============================================================
//              XUAT BAO CAO TONG HOP TXT & CSV
// ============================================================
void QuanLyThongKeBaoCao::xuatBaoCaoTongHopTXT(const QuanLyMuonTra& qlMT, const QuanLyDocGia& qlDG, AVLSach dmsach, const string& tenFile) const {
    khoiTaoThuMucHeThong();
    string fileXuat = tenFile.empty() ? fileBaoCaoTXT : chuanHoaDuongDan(tenFile, DIR_CHUYEN_BIET);
    saoLuuFileBaoCao(fileXuat);

    ofstream f(fileXuat.c_str(), ios::out | ios::trunc);
    if (!f) {
        cout << "  [!] Khong the ghi file bao cao " << fileXuat << "\n";
        return;
    }

    time_t bayGio = time(NULL);
    tm ngay;
    localtime_s(&ngay, &bayGio);

    int tongPhieu = 0, dangMuon = 0, daTra = 0;
    double tongPhat = 0.0;
    for (NodePM* p = qlMT.layHeadPhieuMuon(); p != NULL; p = p->next) {
        tongPhieu++;
        if (p->data.DaTra) daTra++;
        else dangMuon++;
        tongPhat += p->data.TienPhat;
    }

    f << "=====================================================================\n";
    f << "                 BAO CAO THONG KE HOAT DONG THU VIEN                 \n";
    f << "  Ngay xuat bao cao: " << setfill('0') << setw(2) << ngay.tm_mday << "/"
        << setw(2) << (ngay.tm_mon + 1) << "/" << (ngay.tm_year + 1900) << setfill(' ') << "\n";
    f << "=====================================================================\n\n";

    f << "I. TONG QUAN HOAT DONG MUON - TRA\n";
    f << "  - Tong so doc gia dang ky : " << qlDG.laySoLuong() << "\n";
    f << "  - Tong so phieu muon      : " << tongPhieu << "\n";
    f << "  - So phieu dang muon      : " << dangMuon << "\n";
    f << "  - So phieu da tra         : " << daTra << "\n";
    f << "  - Tong tien phat qua han  : " << fixed << setprecision(0) << tongPhat << " VND\n\n";

    vector<ThongKeNhom> tkThang = tongHopTheoThang(qlMT);
    f << "II. THONG KE LUOT MUON THEO THANG\n";
    f << "  " << left << setw(18) << "Thang/Nam" << setw(18) << "So luot muon" << "\n";
    f << "  " << string(36, '-') << "\n";
    for (size_t i = 0; i < tkThang.size(); i++) {
        f << "  " << left << setw(18) << tkThang[i].khoa << setw(18) << tkThang[i].soLuotMuon << "\n";
    }
    f << "\n";

    vector<ThongKeNhom> tkTheLoai = tongHopTheoTheLoai(qlMT, dmsach);
    f << "III. THONG KE LUOT MUON THEO THE LOAI\n";
    f << "  " << left << setw(28) << "The loai" << setw(18) << "So luot muon" << "\n";
    f << "  " << string(46, '-') << "\n";
    for (size_t i = 0; i < tkTheLoai.size(); i++) {
        f << "  " << left << setw(28) << tkTheLoai[i].khoa << setw(18) << tkTheLoai[i].soLuotMuon << "\n";
    }
    f << "\n";

    vector<ThongKeNhom> tkDocGia = tongHopTheoDocGia(qlMT, qlDG);
    f << "IV. THONG KE LUOT MUON THEO DOC GIA\n";
    f << "  " << left << setw(18) << "CMND" << setw(28) << "Ho ten" << setw(15) << "So luot muon" << "\n";
    f << "  " << string(61, '-') << "\n";
    for (size_t i = 0; i < tkDocGia.size(); i++) {
        f << "  " << left << setw(18) << tkDocGia[i].khoa << setw(28) << tkDocGia[i].moTa << setw(15) << tkDocGia[i].soLuotMuon << "\n";
    }
    f << "\n";

    vector<ThongKeSachMuon> topSach = tongHopTop10Sach(qlMT, dmsach);
    f << "V. TOP 10 SACH DUOC MUON NHIEU NHAT\n";
    f << "  " << left << setw(6) << "Hang" << setw(15) << "ISBN" << setw(28) << "Ten sach" << setw(18) << "The loai" << setw(10) << "Luot muon" << "\n";
    f << "  " << string(77, '-') << "\n";
    for (size_t i = 0; i < topSach.size(); i++) {
        f << "  " << left << setw(6) << (i + 1) << setw(15) << topSach[i].ISBN << setw(28) << topSach[i].TenSach << setw(18) << topSach[i].TheLoai << setw(10) << topSach[i].soLuotMuon << "\n";
    }
    f << "\n";

    vector<ThongKeDocGiaMuon> topDG = tongHopTop10DocGia(qlMT, qlDG);
    f << "VI. TOP 10 DOC GIA MUON NHIEU NHAT\n";
    f << "  " << left << setw(6) << "Hang" << setw(16) << "CMND" << setw(26) << "Ho ten" << setw(15) << "Loai the" << setw(10) << "Luot muon" << "\n";
    f << "  " << string(73, '-') << "\n";
    for (size_t i = 0; i < topDG.size(); i++) {
        f << "  " << left << setw(6) << (i + 1) << setw(16) << topDG[i].CMND << setw(26) << topDG[i].HoTen << setw(15) << topDG[i].LoaiThe << setw(10) << topDG[i].soLuotMuon << "\n";
    }

    f.close();
    cout << "  [OK] Da xuat bao cao van ban tong hop ra file " << fileXuat << "\n";
}

void QuanLyThongKeBaoCao::xuatBaoCaoTongHopCSV(const QuanLyMuonTra& qlMT, const QuanLyDocGia& qlDG, AVLSach dmsach, const string& tenFile) const {
    khoiTaoThuMucHeThong();
    string fileXuat = tenFile.empty() ? fileBaoCaoCSV : chuanHoaDuongDan(tenFile, DIR_CHUYEN_BIET);
    saoLuuFileBaoCao(fileXuat);

    ofstream f(fileXuat.c_str(), ios::out | ios::trunc);
    if (!f) {
        cout << "  [!] Khong the ghi file CSV " << fileXuat << "\n";
        return;
    }

    unsigned char bom[] = { 0xEF, 0xBB, 0xBF };
    f.write(reinterpret_cast<char*>(bom), sizeof(bom));

    f << "PHAN I: THONG KE LUOT MUON THEO THANG\n";
    f << "Thang/Nam,So luot muon\n";
    vector<ThongKeNhom> tkThang = tongHopTheoThang(qlMT);
    for (size_t i = 0; i < tkThang.size(); i++) {
        f << "\"" << tkThang[i].khoa << "\"," << tkThang[i].soLuotMuon << "\n";
    }
    f << "\n";

    f << "PHAN II: THONG KE LUOT MUON THEO THE LOAI\n";
    f << "The loai,So luot muon\n";
    vector<ThongKeNhom> tkTheLoai = tongHopTheoTheLoai(qlMT, dmsach);
    for (size_t i = 0; i < tkTheLoai.size(); i++) {
        f << "\"" << tkTheLoai[i].khoa << "\"," << tkTheLoai[i].soLuotMuon << "\n";
    }
    f << "\n";

    f << "PHAN III: THONG KE LUOT MUON THEO DOC GIA\n";
    f << "CMND,Ho ten,So luot muon\n";
    vector<ThongKeNhom> tkDocGia = tongHopTheoDocGia(qlMT, qlDG);
    for (size_t i = 0; i < tkDocGia.size(); i++) {
        f << "\"" << tkDocGia[i].khoa << "\",\"" << tkDocGia[i].moTa << "\"," << tkDocGia[i].soLuotMuon << "\n";
    }
    f << "\n";

    f << "PHAN IV: TOP 10 SACH DUOC MUON NHIEU NHAT\n";
    f << "Hang,ISBN,Ten sach,Tac gia,The loai,So luot muon\n";
    vector<ThongKeSachMuon> topSach = tongHopTop10Sach(qlMT, dmsach);
    for (size_t i = 0; i < topSach.size(); i++) {
        f << (i + 1) << ",\"" << topSach[i].ISBN << "\",\"" << topSach[i].TenSach << "\",\""
            << topSach[i].TacGia << "\",\"" << topSach[i].TheLoai << "\"," << topSach[i].soLuotMuon << "\n";
    }
    f << "\n";

    f << "PHAN V: TOP 10 DOC GIA MUON NHIEU NHAT\n";
    f << "Hang,CMND,Ho ten,Loai the,So luot muon\n";
    vector<ThongKeDocGiaMuon> topDG = tongHopTop10DocGia(qlMT, qlDG);
    for (size_t i = 0; i < topDG.size(); i++) {
        f << (i + 1) << ",\"" << topDG[i].CMND << "\",\"" << topDG[i].HoTen << "\",\""
            << topDG[i].LoaiThe << "\"," << topDG[i].soLuotMuon << "\n";
    }

    f.close();
    cout << "  [OK] Da xuat bao cao CSV ra file " << fileXuat << "\n";
}

// Tu dong cap nhat toan bo file thong ke & bao cao
void QuanLyThongKeBaoCao::tuDongCapNhatTatCaBaoCao(const QuanLyMuonTra& qlMT, const QuanLyDocGia& qlDG, AVLSach dmsach) const {
    khoiTaoThuMucHeThong();
    vector<ThongKeNhom> tkThang = tongHopTheoThang(qlMT);
    ofstream f1(fileTKThang.c_str(), ios::out | ios::trunc);
    if (f1) {
        f1 << "Thang/Nam|SoLuotMuon\n";
        for (size_t i = 0; i < tkThang.size(); i++) f1 << tkThang[i].khoa << "|" << tkThang[i].soLuotMuon << "\n";
        f1.close();
    }

    vector<ThongKeNhom> tkTL = tongHopTheoTheLoai(qlMT, dmsach);
    ofstream f2(fileTKTheLoai.c_str(), ios::out | ios::trunc);
    if (f2) {
        f2 << "TheLoai|SoLuotMuon\n";
        for (size_t i = 0; i < tkTL.size(); i++) f2 << tkTL[i].khoa << "|" << tkTL[i].soLuotMuon << "\n";
        f2.close();
    }

    vector<ThongKeNhom> tkDG = tongHopTheoDocGia(qlMT, qlDG);
    ofstream f3(fileTKDocGia.c_str(), ios::out | ios::trunc);
    if (f3) {
        f3 << "CMND|HoTen|SoLuotMuon\n";
        for (size_t i = 0; i < tkDG.size(); i++) f3 << tkDG[i].khoa << "|" << tkDG[i].moTa << "|" << tkDG[i].soLuotMuon << "\n";
        f3.close();
    }

    vector<ThongKeSachMuon> topS = tongHopTop10Sach(qlMT, dmsach);
    ofstream f4(fileTop10Sach.c_str(), ios::out | ios::trunc);
    if (f4) {
        f4 << "Hang|ISBN|TenSach|TheLoai|SoLuotMuon\n";
        for (size_t i = 0; i < topS.size(); i++) f4 << (i + 1) << "|" << topS[i].ISBN << "|" << topS[i].TenSach << "|" << topS[i].TheLoai << "|" << topS[i].soLuotMuon << "\n";
        f4.close();
    }

    vector<ThongKeDocGiaMuon> topD = tongHopTop10DocGia(qlMT, qlDG);
    ofstream f5(fileTop10DocGia.c_str(), ios::out | ios::trunc);
    if (f5) {
        f5 << "Hang|CMND|HoTen|LoaiThe|SoLuotMuon\n";
        for (size_t i = 0; i < topD.size(); i++) f5 << (i + 1) << "|" << topD[i].CMND << "|" << topD[i].HoTen << "|" << topD[i].LoaiThe << "|" << topD[i].soLuotMuon << "\n";
        f5.close();
    }

    xuatBaoCaoTongHopTXT(qlMT, qlDG, dmsach, fileBaoCaoTXT);
    xuatBaoCaoTongHopCSV(qlMT, qlDG, dmsach, fileBaoCaoCSV);
}

// ============================================================
//            MENU PHAN QUYEN THONG KE - BAO CAO (KHONG CLEAR)
// ============================================================
void QuanLyThongKeBaoCao::MenuThongKeBaoCao(const QuanLyMuonTra& qlMT, const QuanLyDocGia& qlDG, AVLSach dmsach, int quyen) {
    datMauTheoQuyen(quyen);
    int chon;
    do {
        cout << "\n+====================================================+\n";
        cout << "|                THONG KE - BAO CAO                  |\n";
        cout << "+====================================================+\n";
        cout << "|  1. Thong ke luot muon theo thang                  |\n";
        cout << "|  2. Thong ke luot muon theo the loai               |\n";
        cout << "|  3. Thong ke luot muon theo doc gia                |\n";
        cout << "|  4. Top 10 sach duoc muon nhieu nhat               |\n";
        cout << "|  5. Top 10 doc gia muon nhieu nhat                 |\n";
        if (quyen == QUYEN_ADMIN || quyen == QUYEN_THU_THU) {
            cout << "|  6. Xuat bao cao tong hop ra file van ban (.txt)   |\n";
            cout << "|  7. Xuat bao cao tong hop ra file Excel (.csv)     |\n";
        }
        cout << "|  0. Quay lai menu chinh                            |\n";
        cout << "+====================================================+\n";
        cout << " Chon chuc nang: ";
        cin >> chon;
        cin.ignore();

        bool choPhepGhiFile = (quyen == QUYEN_ADMIN || quyen == QUYEN_THU_THU);

        switch (chon) {
        case 0:
            if (choPhepGhiFile) {
                tuDongCapNhatTatCaBaoCao(qlMT, qlDG, dmsach);
            }
            break;
        case 1:
            thongKeLuotMuonTheoThang(qlMT, choPhepGhiFile);
            break;
        case 2:
            thongKeLuotMuonTheoTheLoai(qlMT, dmsach, choPhepGhiFile);
            break;
        case 3:
            if (quyen == QUYEN_DOC_GIA) {
                cout << "  [TU CHOI] Doc gia khong duoc xem thong ke luot muon cua nguoi khac!\n";
                break;
            }
            thongKeLuotMuonTheoDocGia(qlMT, qlDG, choPhepGhiFile);
            break;
        case 4:
            thongKeTop10Sach(qlMT, dmsach, choPhepGhiFile);
            break;
        case 5:
            if (quyen == QUYEN_DOC_GIA) {
                cout << "  [TU CHOI] Doc gia khong duoc xem bang xep hang ca nhan doc gia khac!\n";
                break;
            }
            thongKeTop10DocGia(qlMT, qlDG, choPhepGhiFile);
            break;
        case 6: {
            if (!choPhepGhiFile) {
                cout << "  [TU CHOI] Chuc nang nay chi danh cho Admin va Thu thu!\n";
                break;
            }
            string tenFile;
            cout << "  Nhap ten file TXT [Enter = " << fileBaoCaoTXT << "]: ";
            getline(cin, tenFile);
            xuatBaoCaoTongHopTXT(qlMT, qlDG, dmsach, tenFile);
            break;
        }
        case 7: {
            if (!choPhepGhiFile) {
                cout << "  [TU CHOI] Chuc nang nay chi danh cho Admin va Thu thu!\n";
                break;
            }
            string tenFile;
            cout << "  Nhap ten file CSV [Enter = " << fileBaoCaoCSV << "]: ";
            getline(cin, tenFile);
            xuatBaoCaoTongHopCSV(qlMT, qlDG, dmsach, tenFile);
            break;
        }
        default:
            cout << "  [!] Lua chon khong hop le, chon lai.\n";
        }
    } while (chon != 0);
}
