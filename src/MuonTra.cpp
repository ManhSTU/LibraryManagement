#include "MuonTra.h"

// ============================================================
//                  KHOI TAO & GIAI PHONG
// ============================================================
QuanLyMuonTra::QuanLyMuonTra(const string& filePM, const string& fileLS, const string& fileLog) {
    khoiTaoThuMucHeThong();
    headPM = NULL;
    dsLichSu = NULL;
    soLuongLS = 0;
    sucChuaLS = 0;
    filePhieuMacDinh = chuanHoaDuongDan(filePM, DIR_MAC_DINH);
    fileLichSuMacDinh = chuanHoaDuongDan(fileLS, DIR_MAC_DINH);
    fileLogVanBan = chuanHoaDuongDan(fileLog, DIR_MAC_DINH);
}

QuanLyMuonTra::~QuanLyMuonTra() {
    giaiPhongDSPM();
    giaiPhongLichSu();
}

void QuanLyMuonTra::giaiPhongDSPM() {
    while (headPM != NULL) {
        NodePM* tmp = headPM;
        headPM = headPM->next;
        delete tmp;
    }
}

void QuanLyMuonTra::giaiPhongLichSu() {
    delete[] dsLichSu;
    dsLichSu = NULL;
    soLuongLS = 0;
    sucChuaLS = 0;
}

// ============================================================
//            TIEN ICH DSLK DON & MANG DONG
// ============================================================
void QuanLyMuonTra::chenCuoiDSPM(const PhieuMuon& pm) {
    NodePM* p = new NodePM;
    p->data = pm;
    p->next = NULL;

    if (headPM == NULL) {
        headPM = p;
    }
    else {
        NodePM* cur = headPM;
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = p;
    }
}

void QuanLyMuonTra::themLichSu(const LichSuGD& gd) {
    if (soLuongLS >= sucChuaLS) {
        int sucChuaMoi = (sucChuaLS == 0) ? 10 : sucChuaLS * 2;
        LichSuGD* mangMoi = new LichSuGD[sucChuaMoi];
        for (int i = 0; i < soLuongLS; i++) {
            mangMoi[i] = dsLichSu[i];
        }
        delete[] dsLichSu;
        dsLichSu = mangMoi;
        sucChuaLS = sucChuaMoi;
    }
    dsLichSu[soLuongLS++] = gd;
}

NodePM* QuanLyMuonTra::layHeadPhieuMuon() const {
    return headPM;
}

const LichSuGD* QuanLyMuonTra::layMangLichSu() const {
    return dsLichSu;
}

int QuanLyMuonTra::laySoLuongLichSu() const {
    return soLuongLS;
}

// ============================================================
//              TIEN ICH NGAY THANG & RANG BUOC
// ============================================================
bool QuanLyMuonTra::ngayHopLe(int yyyymmdd) const {
    int y = yyyymmdd / 10000;
    int m = (yyyymmdd / 100) % 100;
    int d = yyyymmdd % 100;
    if (y < 1900 || y > 2100 || m < 1 || m > 12 || d < 1) return false;

    int ngayTrongThang[] = { 0,31,28,31,30,31,30,31,31,30,31,30,31 };
    bool namNhuan = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    if (namNhuan) ngayTrongThang[2] = 29;

    return d <= ngayTrongThang[m];
}

long long QuanLyMuonTra::sangSoNgay(int yyyymmdd) const {
    int y = yyyymmdd / 10000;
    int m = (yyyymmdd / 100) % 100;
    int d = yyyymmdd % 100;
    if (m <= 2) {
        y -= 1;
        m += 12;
    }
    return 365LL * y + y / 4 - y / 100 + y / 400 + (153 * m - 457) / 5 + d - 306;
}

NodePM* QuanLyMuonTra::timPhieuMuon(const string& maPhieu) const {
    NodePM* p = headPM;
    while (p != NULL) {
        if (p->data.MaPhieu == maPhieu) return p;
        p = p->next;
    }
    return NULL;
}

int QuanLyMuonTra::demSachDangMuon(const string& cmnd) const {
    int dem = 0;
    NodePM* p = headPM;
    while (p != NULL) {
        if (!p->data.DaTra && p->data.CMND == cmnd) {
            dem++;
        }
        p = p->next;
    }
    return dem;
}

bool QuanLyMuonTra::coPhieuQuaHan(const string& cmnd, int ngayHienTai) const {
    NodePM* p = headPM;
    while (p != NULL) {
        if (!p->data.DaTra && p->data.CMND == cmnd) {
            if (sangSoNgay(ngayHienTai) > sangSoNgay(p->data.NgayHenTra)) {
                return true;
            }
        }
        p = p->next;
    }
    return false;
}

// ============================================================
//              YEU CAU 1: LAP PHIEU MUON SACH
// ============================================================
void QuanLyMuonTra::lapPhieuMuon(const QuanLyDocGia& qlDG, AVLSach& dmsach) {
    cout << "\n  --- LAP PHIEU MUON SACH ---\n";
    if (dmsach == NULL) {
        cout << "  [!] Danh muc sach dang rong.\n";
        return;
    }
    if (qlDG.laySoLuong() == 0) {
        cout << "  [!] Danh sach doc gia dang rong.\n";
        return;
    }

    PhieuMuon pm;
    pm.NgayTraThucTe = 0;
    pm.DaTra = false;
    pm.TienPhat = 0.0;

    cout << "  Nhap Ma phieu muon: ";
    getline(cin, pm.MaPhieu);
    if (pm.MaPhieu.empty() || timPhieuMuon(pm.MaPhieu) != NULL) {
        cout << "  [!] Ma phieu rong hoac da ton tai trong he thong!\n";
        return;
    }

    cout << "  Nhap CMND doc gia: ";
    getline(cin, pm.CMND);
    NodeDG* dg = qlDG.timTheoCMND(pm.CMND);
    if (dg == NULL) {
        cout << "  [!] Khong tim thay doc gia co CMND " << pm.CMND << "\n";
        return;
    }

    cout << "  Nhap ISBN sach muon: ";
    getline(cin, pm.ISBN);
    Node* sachNode = TimISBN(dmsach, pm.ISBN);
    if (sachNode == NULL) {
        cout << "  [!] Khong tim thay sach co ISBN " << pm.ISBN << "\n";
        return;
    }

    string tam;
    cout << "  Nhap Ngay muon (YYYYMMDD, vd 20261209): ";
    getline(cin, tam);
    try { pm.NgayMuon = stoi(tam); }
    catch (...) { pm.NgayMuon = 0; }

    cout << "  Nhap Ngay hen tra (YYYYMMDD, vd 20261216): ";
    getline(cin, tam);
    try { pm.NgayHenTra = stoi(tam); }
    catch (...) { pm.NgayHenTra = 0; }

    if (!ngayHopLe(pm.NgayMuon) || !ngayHopLe(pm.NgayHenTra) ||
        sangSoNgay(pm.NgayHenTra) < sangSoNgay(pm.NgayMuon)) {
        cout << "  [!] Ngay muon / ngay hen tra khong hop le!\n";
        return;
    }

    if (coPhieuQuaHan(pm.CMND, pm.NgayMuon)) {
        cout << "  [TU CHOI] Doc gia " << dg->data.HoTen << " dang co sach qua han chua tra!\n";
        return;
    }

    if (demSachDangMuon(pm.CMND) >= MAX_MUON_TOI_DA) {
        cout << "  [TU CHOI] Doc gia da muon toi da " << MAX_MUON_TOI_DA << " cuon!\n";
        return;
    }

    if (sachNode->data.SoLuong <= 0) {
        cout << "  [TU CHOI] Sach \"" << sachNode->data.TenSach << "\" da het trong kho!\n";
        return;
    }

    chenCuoiDSPM(pm);
    sachNode->data.SoLuong--;

    LichSuGD gd{ pm.MaPhieu, pm.CMND, pm.ISBN, "MUON", pm.NgayMuon, 0.0 };
    themLichSu(gd);
    ghiLogGiaoDichTXT(gd);

    tuDongLuuDuLieu();
    xuatFile(dmsach, FILE_SACH_ASC_MAC_DINH, FILE_SACH_DESC_MAC_DINH, true);

    cout << "  [OK] Lap phieu muon thanh cong cho doc gia " << dg->data.HoTen << "!\n";
}

// ============================================================
//              YEU CAU 2: TRA SACH & TINH TIEN PHAT
// ============================================================
void QuanLyMuonTra::traSach(AVLSach& dmsach) {
    cout << "\n  --- TRA SACH & TINH TIEN PHAT ---\n";
    string maPhieu;
    cout << "  Nhap Ma phieu muon can tra: ";
    getline(cin, maPhieu);

    NodePM* p = timPhieuMuon(maPhieu);
    if (p == NULL) {
        cout << "  [!] Khong tim thay phieu muon ma " << maPhieu << "\n";
        return;
    }
    if (p->data.DaTra) {
        cout << "  [!] Phieu muon nay da duoc tra truoc do!\n";
        return;
    }

    string tam;
    int ngayTra = 0;
    cout << "  Nhap Ngay tra thuc te (YYYYMMDD): ";
    getline(cin, tam);
    try { ngayTra = stoi(tam); }
    catch (...) { ngayTra = 0; }

    if (!ngayHopLe(ngayTra) || sangSoNgay(ngayTra) < sangSoNgay(p->data.NgayMuon)) {
        cout << "  [!] Ngay tra khong hop le (phai >= ngay muon " << p->data.NgayMuon << ")!\n";
        return;
    }

    long long soNgayTre = sangSoNgay(ngayTra) - sangSoNgay(p->data.NgayHenTra);
    if (soNgayTre > 0) {
        p->data.TienPhat = (double)(soNgayTre * PHI_PHAT_MOI_NGAY);
    }
    else {
        soNgayTre = 0;
        p->data.TienPhat = 0.0;
    }

    p->data.NgayTraThucTe = ngayTra;
    p->data.DaTra = true;

    Node* sachNode = TimISBN(dmsach, p->data.ISBN);
    if (sachNode != NULL) {
        sachNode->data.SoLuong++;
    }

    LichSuGD gd{ p->data.MaPhieu, p->data.CMND, p->data.ISBN, "TRA", ngayTra, p->data.TienPhat };
    themLichSu(gd);
    ghiLogGiaoDichTXT(gd);

    tuDongLuuDuLieu();
    xuatFile(dmsach, FILE_SACH_ASC_MAC_DINH, FILE_SACH_DESC_MAC_DINH, true);

    cout << "  [OK] Tra sach thanh cong!\n";
    cout << "  So ngay tre han : " << soNgayTre << " ngay\n";
    cout << "  Tien phat       : " << fixed << setprecision(0) << p->data.TienPhat << " VND\n";
}

// ============================================================
//              HIEN THI PHIEU MUON, LICH SU & THONG KE
// ============================================================
void QuanLyMuonTra::inDanhSachPhieuMuon() const {
    cout << "\n  --- DANH SACH PHIEU MUON ---\n";
    if (headPM == NULL) {
        cout << "  Chua co phieu muon nao.\n";
        return;
    }

    cout << "  " << left << setw(12) << "Ma phieu"
        << setw(15) << "CMND"
        << setw(15) << "ISBN"
        << setw(11) << "Ngay muon"
        << setw(11) << "Hen tra"
        << setw(12) << "Trang thai"
        << setw(12) << "Tien phat" << "\n";
    cout << "  " << string(88, '-') << "\n";

    NodePM* p = headPM;
    while (p != NULL) {
        cout << "  " << left << setw(12) << p->data.MaPhieu
            << setw(15) << p->data.CMND
            << setw(15) << p->data.ISBN
            << setw(11) << p->data.NgayMuon
            << setw(11) << p->data.NgayHenTra
            << setw(12) << (p->data.DaTra ? "Da tra" : "Dang muon")
            << fixed << setprecision(0) << p->data.TienPhat << " VND\n";
        p = p->next;
    }
}

void QuanLyMuonTra::inPhieuMuonCaNhan(const string& cmnd) const {
    cout << "\n  --- PHIEU MUON CUA BAN (CMND: " << cmnd << ") ---\n";
    bool timThay = false;

    cout << "  " << left << setw(12) << "Ma phieu"
        << setw(15) << "ISBN"
        << setw(11) << "Ngay muon"
        << setw(11) << "Hen tra"
        << setw(12) << "Trang thai"
        << setw(12) << "Tien phat" << "\n";
    cout << "  " << string(73, '-') << "\n";

    NodePM* p = headPM;
    while (p != NULL) {
        if (p->data.CMND == cmnd) {
            cout << "  " << left << setw(12) << p->data.MaPhieu
                << setw(15) << p->data.ISBN
                << setw(11) << p->data.NgayMuon
                << setw(11) << p->data.NgayHenTra
                << setw(12) << (p->data.DaTra ? "Da tra" : "Dang muon")
                << fixed << setprecision(0) << p->data.TienPhat << " VND\n";
            timThay = true;
        }
        p = p->next;
    }

    if (!timThay) {
        cout << "  Ban chua co phieu muon nao trong he thong.\n";
    }
}

void QuanLyMuonTra::inLichSuGiaoDich() const {
    cout << "\n  --- LICH SU GIAO DICH (" << soLuongLS << " ban ghi) ---\n";
    if (soLuongLS == 0) {
        cout << "  Chua co giao dich nao.\n";
        return;
    }

    cout << "  " << left << setw(6) << "STT"
        << setw(10) << "Loai GD"
        << setw(12) << "Ma phieu"
        << setw(15) << "CMND"
        << setw(15) << "ISBN"
        << setw(11) << "Ngay GD"
        << setw(12) << "Tien phat" << "\n";
    cout << "  " << string(81, '-') << "\n";

    for (int i = 0; i < soLuongLS; i++) {
        cout << "  " << left << setw(6) << (i + 1)
            << setw(10) << dsLichSu[i].LoaiGD
            << setw(12) << dsLichSu[i].MaPhieu
            << setw(15) << dsLichSu[i].CMND
            << setw(15) << dsLichSu[i].ISBN
            << setw(11) << dsLichSu[i].NgayGD
            << fixed << setprecision(0) << dsLichSu[i].SoTienPhat << " VND\n";
    }
}

void QuanLyMuonTra::inLichSuCaNhan(const string& cmnd) const {
    cout << "\n  --- LICH SU GIAO DICH CA NHAN (CMND: " << cmnd << ") ---\n";
    int stt = 0;

    cout << "  " << left << setw(6) << "STT"
        << setw(10) << "Loai GD"
        << setw(12) << "Ma phieu"
        << setw(15) << "ISBN"
        << setw(11) << "Ngay GD"
        << setw(12) << "Tien phat" << "\n";
    cout << "  " << string(66, '-') << "\n";

    for (int i = 0; i < soLuongLS; i++) {
        if (dsLichSu[i].CMND == cmnd) {
            stt++;
            cout << "  " << left << setw(6) << stt
                << setw(10) << dsLichSu[i].LoaiGD
                << setw(12) << dsLichSu[i].MaPhieu
                << setw(15) << dsLichSu[i].ISBN
                << setw(11) << dsLichSu[i].NgayGD
                << fixed << setprecision(0) << dsLichSu[i].SoTienPhat << " VND\n";
        }
    }

    if (stt == 0) {
        cout << "  Ban chua co lich su giao dich nao.\n";
    }
}

void QuanLyMuonTra::thongKeMuonTra() const {
    cout << "\n  --- THONG KE MUON - TRA SACH ---\n";
    int tongPhieu = 0, dangMuon = 0, daTra = 0;
    double tongTienPhat = 0.0;

    NodePM* p = headPM;
    while (p != NULL) {
        tongPhieu++;
        if (p->data.DaTra) daTra++;
        else dangMuon++;
        tongTienPhat += p->data.TienPhat;
        p = p->next;
    }

    cout << "  - Tong so phieu muon      : " << tongPhieu << "\n";
    cout << "  - So phieu dang muon      : " << dangMuon << "\n";
    cout << "  - So phieu da tra         : " << daTra << "\n";
    cout << "  - Tong tien phat thu duoc : " << fixed << setprecision(0) << tongTienPhat << " VND\n";
}

// ============================================================
//              YEU CAU 3: GHI / DOC FILE & SAO LUU
// ============================================================
void QuanLyMuonTra::ghiMotPhieuMuon(ofstream& f, const PhieuMuon& pm) const {
    ghiString(f, pm.MaPhieu);
    ghiString(f, pm.CMND);
    ghiString(f, pm.ISBN);
    f.write(reinterpret_cast<const char*>(&pm.NgayMuon), sizeof(pm.NgayMuon));
    f.write(reinterpret_cast<const char*>(&pm.NgayHenTra), sizeof(pm.NgayHenTra));
    f.write(reinterpret_cast<const char*>(&pm.NgayTraThucTe), sizeof(pm.NgayTraThucTe));
    f.write(reinterpret_cast<const char*>(&pm.DaTra), sizeof(pm.DaTra));
    f.write(reinterpret_cast<const char*>(&pm.TienPhat), sizeof(pm.TienPhat));
}

bool QuanLyMuonTra::docMotPhieuMuon(ifstream& f, PhieuMuon& pm) const {
    if (!docString(f, pm.MaPhieu)) return false;
    if (!docString(f, pm.CMND)) return false;
    if (!docString(f, pm.ISBN)) return false;
    if (!f.read(reinterpret_cast<char*>(&pm.NgayMuon), sizeof(pm.NgayMuon))) return false;
    if (!f.read(reinterpret_cast<char*>(&pm.NgayHenTra), sizeof(pm.NgayHenTra))) return false;
    if (!f.read(reinterpret_cast<char*>(&pm.NgayTraThucTe), sizeof(pm.NgayTraThucTe))) return false;
    if (!f.read(reinterpret_cast<char*>(&pm.DaTra), sizeof(pm.DaTra))) return false;
    if (!f.read(reinterpret_cast<char*>(&pm.TienPhat), sizeof(pm.TienPhat))) return false;
    return true;
}

void QuanLyMuonTra::ghiMotLichSu(ofstream& f, const LichSuGD& gd) const {
    ghiString(f, gd.MaPhieu);
    ghiString(f, gd.CMND);
    ghiString(f, gd.ISBN);
    ghiString(f, gd.LoaiGD);
    f.write(reinterpret_cast<const char*>(&gd.NgayGD), sizeof(gd.NgayGD));
    f.write(reinterpret_cast<const char*>(&gd.SoTienPhat), sizeof(gd.SoTienPhat));
}

bool QuanLyMuonTra::docMotLichSu(ifstream& f, LichSuGD& gd) const {
    if (!docString(f, gd.MaPhieu)) return false;
    if (!docString(f, gd.CMND)) return false;
    if (!docString(f, gd.ISBN)) return false;
    if (!docString(f, gd.LoaiGD)) return false;
    if (!f.read(reinterpret_cast<char*>(&gd.NgayGD), sizeof(gd.NgayGD))) return false;
    if (!f.read(reinterpret_cast<char*>(&gd.SoTienPhat), sizeof(gd.SoTienPhat))) return false;
    return true;
}

void QuanLyMuonTra::ghiLogGiaoDichTXT(const LichSuGD& gd) const {
    khoiTaoThuMucHeThong();
    ofstream fLog(fileLogVanBan.c_str(), ios::app);
    if (!fLog) return;
    fLog << "[" << gd.NgayGD << "] [" << gd.LoaiGD << "] "
        << "Phieu=" << gd.MaPhieu << " | CMND=" << gd.CMND
        << " | ISBN=" << gd.ISBN << " | TienPhat=" << (long long)gd.SoTienPhat << " VND\n";
    fLog.close();
}

void QuanLyMuonTra::xuatFilePhieuMuon(const string& tenFile, bool tuDongGhiDe) const {
    khoiTaoThuMucHeThong();
    string duongDan = chuanHoaDuongDan(tenFile, tuDongGhiDe ? DIR_MAC_DINH : DIR_CHUYEN_BIET);

    vector<PhieuMuon> dsMoi;
    for (NodePM* p = headPM; p != NULL; p = p->next) {
        dsMoi.push_back(p->data);
    }

    if (tuDongGhiDe) {
        ofstream fOut(duongDan.c_str(), ios::out | ios::binary);
        if (!fOut) {
            cout << "[!] Khong ghi duoc " << duongDan << endl;
            return;
        }
        for (size_t i = 0; i < dsMoi.size(); ++i) {
            ghiMotPhieuMuon(fOut, dsMoi[i]);
        }
        fOut.close();
        cout << "[OK] Da tu dong luu " << dsMoi.size() << " phieu muon ra " << duongDan << "\n";
        return;
    }

    vector<PhieuMuon> dsCu;
    ifstream fIn(duongDan.c_str(), ios::in | ios::binary);
    if (fIn) {
        PhieuMuon tmp;
        while (docMotPhieuMuon(fIn, tmp)) {
            dsCu.push_back(tmp);
        }
        fIn.close();
    }

    int demTrung = 0;
    for (size_t i = 0; i < dsMoi.size(); ++i) {
        for (size_t j = 0; j < dsCu.size(); ++j) {
            if (dsMoi[i].MaPhieu == dsCu[j].MaPhieu) {
                demTrung++;
                break;
            }
        }
    }

    bool choPhepGhiDe = false;
    if (demTrung > 0) {
        cout << "File " << duongDan << " da co " << demTrung << " phieu muon trung Ma phieu.\n";
        cout << "Co ghi de du lieu cu khong? (y/n): ";
        string traloi;
        getline(cin, traloi);
        if (!traloi.empty() && (traloi[0] == 'y' || traloi[0] == 'Y')) {
            choPhepGhiDe = true;
        }
    }

    for (size_t i = 0; i < dsMoi.size(); ++i) {
        bool timThay = false;
        for (size_t j = 0; j < dsCu.size(); ++j) {
            if (dsMoi[i].MaPhieu == dsCu[j].MaPhieu) {
                timThay = true;
                if (choPhepGhiDe) {
                    dsCu[j] = dsMoi[i];
                }
                break;
            }
        }
        if (!timThay) {
            dsCu.push_back(dsMoi[i]);
        }
    }

    ofstream fOut(duongDan.c_str(), ios::out | ios::binary);
    if (!fOut) {
        cout << "[!] Khong ghi duoc file " << duongDan << "!\n";
        return;
    }
    for (size_t i = 0; i < dsCu.size(); ++i) {
        ghiMotPhieuMuon(fOut, dsCu[i]);
    }
    fOut.close();
    cout << "[OK] Da luu " << dsCu.size() << " phieu muon ra " << duongDan << endl;
}

void QuanLyMuonTra::docFilePhieuMuon(const string& tenFile, bool ghiDeDanhSachHienTai) {
    string duongDan = tenFile;
    ifstream f(duongDan.c_str(), ios::in | ios::binary);
    if (!f) {
        string duongDanCB = chuanHoaDuongDan(tenFile, DIR_CHUYEN_BIET);
        f.open(duongDanCB.c_str(), ios::in | ios::binary);
        if (!f) {
            cout << "[!] Khong thay file " << tenFile << endl;
            return;
        }
        duongDan = duongDanCB;
    }

    if (ghiDeDanhSachHienTai) {
        giaiPhongDSPM();
    }

    PhieuMuon pm;
    int dem = 0;
    while (docMotPhieuMuon(f, pm)) {
        if (pm.MaPhieu.empty()) continue;
        if (timPhieuMuon(pm.MaPhieu) == NULL) {
            chenCuoiDSPM(pm);
            dem++;
        }
    }
    f.close();
    cout << "[OK] Da nap " << dem << " phieu muon tu file " << duongDan << endl;
}

void QuanLyMuonTra::xuatFileLichSu(const string& tenFile) const {
    khoiTaoThuMucHeThong();
    string duongDan = chuanHoaDuongDan(tenFile, DIR_MAC_DINH);
    ofstream fOut(duongDan.c_str(), ios::out | ios::binary);
    if (!fOut) return;
    for (int i = 0; i < soLuongLS; i++) {
        ghiMotLichSu(fOut, dsLichSu[i]);
    }
    fOut.close();
}

void QuanLyMuonTra::docFileLichSu(const string& tenFile) {
    string duongDan = chuanHoaDuongDan(tenFile, DIR_MAC_DINH);
    ifstream f(duongDan.c_str(), ios::in | ios::binary);
    if (!f) return;

    giaiPhongLichSu();
    LichSuGD gd;
    while (docMotLichSu(f, gd)) {
        themLichSu(gd);
    }
    f.close();
    cout << "[OK] Da nap " << soLuongLS << " lich su giao dich tu file " << duongDan << endl;
}

void QuanLyMuonTra::saoLuuTheoNgay() const {
    saoLuuMotFileTheoNgay(filePhieuMacDinh);
    saoLuuMotFileTheoNgay(fileLichSuMacDinh);
    saoLuuMotFileTheoNgay(fileLogVanBan);
}

void QuanLyMuonTra::tuDongKhoiDongDuLieu() {
    khoiTaoThuMucHeThong();
    ifstream kiemTra(filePhieuMacDinh.c_str(), ios::in | ios::binary);
    if (kiemTra.good()) {
        kiemTra.close();
        docFilePhieuMuon(filePhieuMacDinh, true);
        docFileLichSu(fileLichSuMacDinh);
    }
    else {
        kiemTra.close();
        cout << "[!] Chua co file " << filePhieuMacDinh << ", bat dau voi danh sach phieu muon rong.\n";
    }
}

void QuanLyMuonTra::tuDongLuuDuLieu() const {
    xuatFilePhieuMuon(filePhieuMacDinh, true);
    xuatFileLichSu(fileLichSuMacDinh);
}

// ============================================================
//         MENU PHAN QUYEN QUAN LY MUON - TRA (KHONG CLEAR)
// ============================================================
void QuanLyMuonTra::MenuMuonTra(const QuanLyDocGia& qlDG, AVLSach& dmsach, int quyen, const string& cmndHienTai) {
    datMauTheoQuyen(quyen);
    int chon;

    if (quyen == QUYEN_DOC_GIA) {
        do {
            cout << "\n+====================================================+\n";
            cout << "|          MUON - TRA SACH CUA BAN (DOC GIA)         |\n";
            cout << "+====================================================+\n";
            cout << "|  1. Xem danh sach phieu muon cua toi               |\n";
            cout << "|  2. Xem lich su giao dich muon - tra cua toi       |\n";
            cout << "|  0. Quay lai menu chinh                            |\n";
            cout << "+====================================================+\n";
            cout << " Chon chuc nang: ";
            cin >> chon;
            cin.ignore();

            switch (chon) {
            case 0:
                break;
            case 1:
                inPhieuMuonCaNhan(cmndHienTai);
                break;
            case 2:
                inLichSuCaNhan(cmndHienTai);
                break;
            default:
                cout << "  [!] Lua chon khong hop le, chon lai.\n";
            }
        } while (chon != 0);
        return;
    }

    do {
        cout << "\n+====================================================+\n";
        cout << "|               QUAN LY MUON - TRA SACH              |\n";
        cout << "+====================================================+\n";
        cout << "|  1. Lap phieu muon sach                            |\n";
        cout << "|  2. Tra sach & Tinh tien phat                      |\n";
        cout << "|  3. Xem danh sach phieu muon                       |\n";
        cout << "|  4. Xem lich su giao dich                          |\n";
        cout << "|  5. Thong ke tong quan muon - tra                  |\n";
        if (quyen == QUYEN_ADMIN) {
            cout << "|  6. Xuat danh sach phieu muon ra file (Chi Admin)  |\n";
            cout << "|  7. Nhap danh sach phieu muon tu file (Chi Admin)  |\n";
        }
        cout << "|  0. Quay lai menu chinh                            |\n";
        cout << "+====================================================+\n";
        cout << " Chon chuc nang: ";
        cin >> chon;
        cin.ignore();

        switch (chon) {
        case 0:
            tuDongLuuDuLieu();
            break;
        case 1:
            lapPhieuMuon(qlDG, dmsach);
            break;
        case 2:
            traSach(dmsach);
            break;
        case 3:
            inDanhSachPhieuMuon();
            break;
        case 4:
            inLichSuGiaoDich();
            break;
        case 5:
            thongKeMuonTra();
            break;
        case 6: {
            if (quyen != QUYEN_ADMIN) {
                cout << "  [TU CHOI] Chuc nang nay chi danh cho Admin!\n";
                break;
            }
            string tenFile;
            cout << "  Ten file xuat (luu trong FileChuyenBiet) [Enter = PhieuMuon_xuat.bin]: ";
            getline(cin, tenFile);
            if (tenFile.empty()) tenFile = "PhieuMuon_xuat.bin";
            xuatFilePhieuMuon(chuanHoaDuongDan(tenFile, DIR_CHUYEN_BIET), false);
            break;
        }
        case 7: {
            if (quyen != QUYEN_ADMIN) {
                cout << "  [TU CHOI] Chuc nang nay chi danh cho Admin!\n";
                break;
            }
            string tenFile;
            cout << "  Nhap ten file can nap (tim trong FileChuyenBiet) [Enter = PhieuMuon_xuat.bin]: ";
            getline(cin, tenFile);
            if (tenFile.empty()) tenFile = "PhieuMuon_xuat.bin";
            string duongDan = chuanHoaDuongDan(tenFile, DIR_CHUYEN_BIET);

            ifstream kiemTraNhap(duongDan.c_str(), ios::in | ios::binary);
            if (!kiemTraNhap.good()) {
                cout << "  [!] Khong the mo file " << duongDan << ".\n";
                kiemTraNhap.close();
                break;
            }
            kiemTraNhap.close();

            docFilePhieuMuon(duongDan, true);
            tuDongLuuDuLieu();
            break;
        }
        default:
            cout << "  [!] Lua chon khong hop le, chon lai.\n";
        }
    } while (chon != 0);
}
