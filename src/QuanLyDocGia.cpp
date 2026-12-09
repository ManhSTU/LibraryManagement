#include "QuanLyDocGia.h"
#include "MuonTra.h"

// ============================================================
//                  KHOI TAO & GIAI PHONG
// ============================================================
QuanLyDocGia::QuanLyDocGia(const string& tenFileMacDinh) {
    khoiTaoThuMucHeThong();
    for (int i = 0; i < HASH_SIZE; i++) {
        buckets[i] = NULL;
    }
    soLuong = 0;
    fileMacDinh = chuanHoaDuongDan(tenFileMacDinh, DIR_MAC_DINH);
}

QuanLyDocGia::~QuanLyDocGia() {
    giaiPhongBangBam();
}

void QuanLyDocGia::giaiPhongBangBam() {
    for (int i = 0; i < HASH_SIZE; i++) {
        NodeDG* cur = buckets[i];
        while (cur != NULL) {
            NodeDG* tmp = cur;
            cur = cur->next;
            delete tmp;
        }
        buckets[i] = NULL;
    }
    soLuong = 0;
}

// ============================================================
//            TIEN ICH BANG BAM (SEPARATE CHAINING)
// ============================================================
int QuanLyDocGia::hamBamCMND(const string& cmnd) const {
    unsigned long hash = 5381;
    for (size_t i = 0; i < cmnd.size(); i++) {
        hash = ((hash << 5) + hash) + (unsigned char)cmnd[i];
    }
    return (int)(hash % HASH_SIZE);
}

void QuanLyDocGia::chenVaoBangBam(const DocGia& dg) {
    int idx = hamBamCMND(dg.CMND);
    NodeDG* p = new NodeDG;
    p->data = dg;
    p->next = buckets[idx];
    buckets[idx] = p;
    soLuong++;
}

bool QuanLyDocGia::cmndHopLe(const string& cmnd) const {
    if (cmnd.empty() || cmnd.size() > 15) return false;
    for (size_t i = 0; i < cmnd.size(); i++) {
        if (!isdigit((unsigned char)cmnd[i])) return false;
    }
    return true;
}

NodeDG* QuanLyDocGia::timTheoCMND(const string& cmnd) const {
    if (!cmndHopLe(cmnd)) return NULL;
    int idx = hamBamCMND(cmnd);
    NodeDG* cur = buckets[idx];
    while (cur != NULL) {
        if (cur->data.CMND == cmnd) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

int QuanLyDocGia::laySoLuong() const {
    return soLuong;
}

string QuanLyDocGia::layFileMacDinh() const {
    return fileMacDinh;
}

// ============================================================
//              YEU CAU 1: THEM / XOA / SUA DOC GIA
// ============================================================
bool QuanLyDocGia::nhapThongTinDocGiaMoi(DocGia& dg) const {
    do {
        cout << "  Nhap CMND/CCCD (chi nhap so, toi da 15 ky tu): ";
        getline(cin, dg.CMND);
        if (!cmndHopLe(dg.CMND)) {
            cout << "  [!] CMND khong hop le, chi duoc nhap so va toi da 15 ky tu.\n";
        }
    } while (!cmndHopLe(dg.CMND));

    if (timTheoCMND(dg.CMND) != NULL) {
        cout << "  [!] CMND " << dg.CMND << " da ton tai, khong nhan.\n";
        return false;
    }

    cout << "  Ho ten   : "; getline(cin, dg.HoTen);
    cout << "  Email    : "; getline(cin, dg.Email);
    cout << "  SDT      : "; getline(cin, dg.SDT);
    cout << "  Loai the (Sinh vien / Giang vien / VIP): ";
    getline(cin, dg.LoaiThe);
    if (dg.LoaiThe.empty()) dg.LoaiThe = "Sinh vien";

    return true;
}

void QuanLyDocGia::themDocGia() {
    DocGia dg;
    if (nhapThongTinDocGiaMoi(dg)) {
        chenVaoBangBam(dg);
        cout << "  [OK] Da them doc gia.\n";
        tuDongLuuDuLieu();
    }
}

void QuanLyDocGia::xoaDocGia(const QuanLyMuonTra& qlMT) {
    string cmnd;
    cout << "  Nhap CMND can xoa: ";
    getline(cin, cmnd);

    if (timTheoCMND(cmnd) == NULL) {
        cout << "  [!] Khong tim thay doc gia co CMND " << cmnd << "\n";
        return;
    }

    if (qlMT.demSachDangMuon(cmnd) > 0) {
        cout << "  [!] Khong the xoa: Doc gia nay dang muon sach chua tra!\n";
        return;
    }

    int idx = hamBamCMND(cmnd);
    NodeDG* cur = buckets[idx];
    NodeDG* prev = NULL;

    while (cur != NULL) {
        if (cur->data.CMND == cmnd) {
            if (prev == NULL) {
                buckets[idx] = cur->next;
            }
            else {
                prev->next = cur->next;
            }
            delete cur;
            soLuong--;
            cout << "  [OK] Da xoa doc gia.\n";
            tuDongLuuDuLieu();
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

void QuanLyDocGia::suaDocGia() {
    string cmnd;
    cout << "  Nhap CMND can sua: ";
    getline(cin, cmnd);

    NodeDG* p = timTheoCMND(cmnd);
    if (p == NULL) {
        cout << "  [!] Khong tim thay doc gia co CMND " << cmnd << "\n";
        return;
    }

    cout << "  --- Thong tin hien tai ---\n";
    cout << "  CMND     : " << p->data.CMND << "\n";
    cout << "  Ho ten   : " << p->data.HoTen << "\n";
    cout << "  Email    : " << p->data.Email << "\n";
    cout << "  SDT      : " << p->data.SDT << "\n";
    cout << "  Loai the : " << p->data.LoaiThe << "\n";

    cout << "\n  --- Nhap moi (Enter de giu nguyen) ---\n";
    string tam;

    cout << "  Ho ten   : "; getline(cin, tam);
    if (!tam.empty()) p->data.HoTen = tam;

    cout << "  Email    : "; getline(cin, tam);
    if (!tam.empty()) p->data.Email = tam;

    cout << "  SDT      : "; getline(cin, tam);
    if (!tam.empty()) p->data.SDT = tam;

    cout << "  Loai the : "; getline(cin, tam);
    if (!tam.empty()) p->data.LoaiThe = tam;

    cout << "  [OK] Da cap nhat doc gia CMND " << p->data.CMND << "\n";
    tuDongLuuDuLieu();
}

void QuanLyDocGia::suaThongTinCaNhan(const string& cmndCaNhan) {
    NodeDG* p = timTheoCMND(cmndCaNhan);
    if (p == NULL) {
        cout << "  [!] Ho so doc gia cua CMND " << cmndCaNhan << " chua co trong he thong thu vien.\n";
        cout << "  Vui long lien he Thu thu tai quay de cap the doc gia!\n";
        return;
    }

    cout << "  --- HO SO CA NHAN HIEN TAI ---\n";
    cout << "  CMND     : " << p->data.CMND << "\n";
    cout << "  Ho ten   : " << p->data.HoTen << "\n";
    cout << "  Email    : " << p->data.Email << "\n";
    cout << "  SDT      : " << p->data.SDT << "\n";
    cout << "  Loai the : " << p->data.LoaiThe << "\n";

    cout << "\n  --- Cap nhat lien he (Enter de giu nguyen) ---\n";
    string tam;
    cout << "  Email moi : "; getline(cin, tam);
    if (!tam.empty()) p->data.Email = tam;

    cout << "  SDT moi   : "; getline(cin, tam);
    if (!tam.empty()) p->data.SDT = tam;

    cout << "  [OK] Da cap nhat thong tin ca nhan.\n";
    tuDongLuuDuLieu();
}

// ============================================================
//              YEU CAU 2 & 3: TIM KIEM & THONG KE
// ============================================================
void QuanLyDocGia::timKiemDocGia() const {
    string cmnd;
    cout << "  Nhap CMND can tim: ";
    getline(cin, cmnd);

    NodeDG* p = timTheoCMND(cmnd);
    if (p == NULL) {
        cout << "  [!] Khong tim thay doc gia co CMND " << cmnd << "\n";
    }
    else {
        cout << "  " << left << setw(16) << "CMND"
            << setw(25) << "Ho ten"
            << setw(26) << "Email"
            << setw(14) << "SDT"
            << setw(15) << "Loai the" << "\n";
        cout << "  " << string(96, '-') << "\n";
        cout << "  " << left << setw(16) << p->data.CMND
            << setw(25) << p->data.HoTen
            << setw(26) << p->data.Email
            << setw(14) << p->data.SDT
            << setw(15) << p->data.LoaiThe << "\n";
    }
}

void QuanLyDocGia::inDanhSachDocGia() const {
    if (soLuong == 0) {
        cout << "  Danh sach doc gia dang rong.\n";
        return;
    }

    cout << "\n  --- DANH SACH DOC GIA (" << soLuong << " doc gia) ---\n";
    cout << "  " << left << setw(16) << "CMND"
        << setw(25) << "Ho ten"
        << setw(26) << "Email"
        << setw(14) << "SDT"
        << setw(15) << "Loai the" << "\n";
    cout << "  " << string(96, '-') << "\n";

    for (int i = 0; i < HASH_SIZE; i++) {
        NodeDG* cur = buckets[i];
        while (cur != NULL) {
            cout << "  " << left << setw(16) << cur->data.CMND
                << setw(25) << cur->data.HoTen
                << setw(26) << cur->data.Email
                << setw(14) << cur->data.SDT
                << setw(15) << cur->data.LoaiThe << "\n";
            cur = cur->next;
        }
    }
}

void QuanLyDocGia::thongKeTheoLoaiThe() const {
    cout << "\n  --- THONG KE DOC GIA THEO LOAI THE ---\n";
    if (soLuong == 0) {
        cout << "  Chua co du lieu doc gia.\n";
        return;
    }

    vector<string> dsLoai;
    vector<int> dsDem;

    for (int i = 0; i < HASH_SIZE; i++) {
        NodeDG* cur = buckets[i];
        while (cur != NULL) {
            bool timThay = false;
            for (size_t j = 0; j < dsLoai.size(); j++) {
                if (dsLoai[j] == cur->data.LoaiThe) {
                    dsDem[j]++;
                    timThay = true;
                    break;
                }
            }
            if (!timThay) {
                dsLoai.push_back(cur->data.LoaiThe);
                dsDem.push_back(1);
            }
            cur = cur->next;
        }
    }

    cout << "  " << left << setw(25) << "Loai the" << setw(15) << "So luong" << "\n";
    cout << "  " << string(40, '-') << "\n";
    for (size_t i = 0; i < dsLoai.size(); i++) {
        cout << "  " << left << setw(25) << dsLoai[i] << setw(15) << dsDem[i] << "\n";
    }
    cout << "  " << string(40, '-') << "\n";
    cout << "  Tong cong: " << soLuong << " doc gia.\n";
}

// ============================================================
//                 SO SANH HIEU NANG TIM KIEM
// ============================================================
void QuanLyDocGia::soSanhHieuNangTimKiem() const {
    if (soLuong == 0) {
        cout << "  [!] Danh sach doc gia dang rong, khong the do hieu nang.\n";
        return;
    }

    DocGia* mangTuanTu = new DocGia[soLuong];
    int k = 0;
    for (int i = 0; i < HASH_SIZE; i++) {
        NodeDG* cur = buckets[i];
        while (cur != NULL) {
            mangTuanTu[k++] = cur->data;
            cur = cur->next;
        }
    }

    string cmndCanTim = mangTuanTu[soLuong - 1].CMND;
    const int SO_LAN_LAP = 100000;

    auto t1 = chrono::high_resolution_clock::now();
    for (int i = 0; i < SO_LAN_LAP; i++) {
        NodeDG* res = timTheoCMND(cmndCanTim);
        (void)res;
    }
    auto t2 = chrono::high_resolution_clock::now();
    double timeHash = chrono::duration<double, milli>(t2 - t1).count();

    auto t3 = chrono::high_resolution_clock::now();
    for (int i = 0; i < SO_LAN_LAP; i++) {
        int found = -1;
        for (int j = 0; j < soLuong; j++) {
            if (mangTuanTu[j].CMND == cmndCanTim) {
                found = j;
                break;
            }
        }
        (void)found;
    }
    auto t4 = chrono::high_resolution_clock::now();
    double timeSeq = chrono::duration<double, milli>(t4 - t3).count();

    cout << "\n  --- SO SANH HIEU NANG TIM KIEM (" << SO_LAN_LAP << " lan truy van) ---\n";
    cout << "  So luong doc gia : " << soLuong << "\n";
    cout << "  CMND kiem thu    : " << cmndCanTim << "\n";
    cout << "  1. Tim kiem theo bang bam   : " << fixed << setprecision(3) << timeHash << " ms\n";
    cout << "  2. Tim kiem tuan tu         : " << fixed << setprecision(3) << timeSeq << " ms\n";

    delete[] mangTuanTu;
}

// ============================================================
//              YEU CAU 4: GHI / DOC FILE & SAO LUU
// ============================================================
void QuanLyDocGia::ghiMotDocGia(ofstream& f, const DocGia& dg) const {
    ghiString(f, dg.CMND);
    ghiString(f, dg.HoTen);
    ghiString(f, dg.Email);
    ghiString(f, dg.SDT);
    ghiString(f, dg.LoaiThe);
}

bool QuanLyDocGia::docMotDocGia(ifstream& f, DocGia& dg) const {
    if (!docString(f, dg.CMND)) return false;
    if (!docString(f, dg.HoTen)) return false;
    if (!docString(f, dg.Email)) return false;
    if (!docString(f, dg.SDT)) return false;
    if (!docString(f, dg.LoaiThe)) return false;
    return true;
}

void QuanLyDocGia::xuatFile(const string& tenFile, bool tuDongGhiDe) const {
    khoiTaoThuMucHeThong();
    string duongDan = chuanHoaDuongDan(tenFile, tuDongGhiDe ? DIR_MAC_DINH : DIR_CHUYEN_BIET);

    vector<DocGia> dsMoi;
    for (int i = 0; i < HASH_SIZE; i++) {
        NodeDG* cur = buckets[i];
        while (cur != NULL) {
            dsMoi.push_back(cur->data);
            cur = cur->next;
        }
    }

    if (tuDongGhiDe) {
        ofstream fOut(duongDan.c_str(), ios::out | ios::binary);
        if (!fOut) {
            cout << "[!] Khong ghi duoc " << duongDan << endl;
            return;
        }
        for (size_t i = 0; i < dsMoi.size(); ++i) {
            ghiMotDocGia(fOut, dsMoi[i]);
        }
        fOut.close();
        cout << "[OK] Da tu dong luu " << dsMoi.size() << " doc gia ra " << duongDan << "\n";
        return;
    }

    vector<DocGia> dsCu;
    ifstream fIn(duongDan.c_str(), ios::in | ios::binary);
    if (fIn) {
        DocGia tmp;
        while (docMotDocGia(fIn, tmp)) {
            dsCu.push_back(tmp);
        }
        fIn.close();
    }

    int demTrung = 0;
    for (size_t i = 0; i < dsMoi.size(); ++i) {
        for (size_t j = 0; j < dsCu.size(); ++j) {
            if (dsMoi[i].CMND == dsCu[j].CMND) {
                demTrung++;
                break;
            }
        }
    }

    bool choPhepGhiDe = false;
    if (demTrung > 0) {
        cout << "File " << duongDan << " da co " << demTrung << " doc gia trung CMND.\n";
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
            if (dsMoi[i].CMND == dsCu[j].CMND) {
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
        ghiMotDocGia(fOut, dsCu[i]);
    }
    fOut.close();
    cout << "[OK] Da luu " << dsCu.size() << " doc gia ra " << duongDan << endl;
}

void QuanLyDocGia::docFile(const string& tenFile, bool ghiDeDanhSachHienTai) {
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
        giaiPhongBangBam();
    }

    DocGia dg;
    int dem = 0;
    while (docMotDocGia(f, dg)) {
        if (!cmndHopLe(dg.CMND)) continue;
        if (timTheoCMND(dg.CMND) == NULL) {
            chenVaoBangBam(dg);
            dem++;
        }
    }
    f.close();
    cout << "[OK] Da nap " << dem << " doc gia tu file " << duongDan << endl;
}

void QuanLyDocGia::saoLuuTheoNgay() const {
    saoLuuMotFileTheoNgay(fileMacDinh);
}

void QuanLyDocGia::tuDongKhoiDongDuLieu() {
    khoiTaoThuMucHeThong();
    ifstream kiemTra(fileMacDinh.c_str(), ios::in | ios::binary);
    if (kiemTra.good()) {
        kiemTra.close();
        docFile(fileMacDinh, true);
    }
    else {
        kiemTra.close();
        cout << "[!] Chua co file " << fileMacDinh << ", bat dau voi danh sach doc gia rong.\n";
    }
}

void QuanLyDocGia::tuDongLuuDuLieu() const {
    xuatFile(fileMacDinh, true);
}

// ============================================================
//         MENU PHAN QUYEN QUAN LY DOC GIA (KHONG CLEAR)
// ============================================================
void QuanLyDocGia::MenuQuanLyDocGia(const QuanLyMuonTra& qlMT, int quyen, const string& cmndHienTai) {
    datMauTheoQuyen(quyen);
    int chon;

    if (quyen == QUYEN_DOC_GIA) {
        do {
            cout << "\n+====================================================+\n";
            cout << "|              HO SO DOC GIA CA NHAN                 |\n";
            cout << "+====================================================+\n";
            cout << "|  1. Xem thong tin the doc gia cua toi              |\n";
            cout << "|  2. Cap nhat Email / So dien thoai                 |\n";
            cout << "|  0. Quay lai menu chinh                            |\n";
            cout << "+====================================================+\n";
            cout << " Chon chuc nang: ";
            cin >> chon;
            cin.ignore();

            switch (chon) {
            case 0:
                tuDongLuuDuLieu();
                break;
            case 1: {
                NodeDG* p = timTheoCMND(cmndHienTai);
                if (p == NULL) {
                    cout << "  [!] Chua tim thay ho so the doc gia gan voi CMND: " << cmndHienTai << "\n";
                    cout << "  Vui long lien he Thu thu tai quay de cap the doc gia!\n";
                }
                else {
                    cout << "\n  --- THONG TIN THE DOC GIA ---\n";
                    cout << "  CMND     : " << p->data.CMND << "\n";
                    cout << "  Ho ten   : " << p->data.HoTen << "\n";
                    cout << "  Email    : " << p->data.Email << "\n";
                    cout << "  SDT      : " << p->data.SDT << "\n";
                    cout << "  Loai the : " << p->data.LoaiThe << "\n";
                }
                break;
            }
            case 2:
                suaThongTinCaNhan(cmndHienTai);
                break;
            default:
                cout << "  [!] Lua chon khong hop le, chon lai.\n";
            }
        } while (chon != 0);
        return;
    }

    do {
        cout << "\n+====================================================+\n";
        cout << "|                  QUAN LY DOC GIA                   |\n";
        cout << "+====================================================+\n";
        cout << "|  1. Them doc gia moi                               |\n";
        if (quyen == QUYEN_ADMIN) {
            cout << "|  2. Xoa doc gia theo CMND (Chi Admin)              |\n";
        }
        cout << "|  3. Sua thong tin doc gia theo CMND                |\n";
        cout << "|  4. Tim doc gia theo CMND                          |\n";
        cout << "|  5. In danh sach doc gia                           |\n";
        cout << "|  6. Thong ke doc gia theo loai the                 |\n";
        if (quyen == QUYEN_ADMIN) {
            cout << "|  7. So sanh hieu nang tim kiem (Chi Admin)         |\n";
            cout << "|  8. Xuat danh sach doc gia ra file (Chi Admin)     |\n";
            cout << "|  9. Nhap danh sach doc gia tu file (Chi Admin)     |\n";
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
            themDocGia();
            break;
        case 2:
            if (quyen != QUYEN_ADMIN) {
                cout << "  [TU CHOI] Chi Admin moi co quyen xoa doc gia!\n";
                break;
            }
            xoaDocGia(qlMT);
            break;
        case 3:
            suaDocGia();
            break;
        case 4:
            timKiemDocGia();
            break;
        case 5:
            inDanhSachDocGia();
            break;
        case 6:
            thongKeTheoLoaiThe();
            break;
        case 7:
            if (quyen != QUYEN_ADMIN) {
                cout << "  [TU CHOI] Chuc nang nay chi danh cho Admin!\n";
                break;
            }
            soSanhHieuNangTimKiem();
            break;
        case 8: {
            if (quyen != QUYEN_ADMIN) {
                cout << "  [TU CHOI] Chuc nang nay chi danh cho Admin!\n";
                break;
            }
            string tenFile;
            cout << "  Ten file xuat (luu trong FileChuyenBiet) [Enter = DocGia_xuat.bin]: ";
            getline(cin, tenFile);
            if (tenFile.empty()) tenFile = "DocGia_xuat.bin";
            xuatFile(chuanHoaDuongDan(tenFile, DIR_CHUYEN_BIET), false);
            break;
        }
        case 9: {
            if (quyen != QUYEN_ADMIN) {
                cout << "  [TU CHOI] Chuc nang nay chi danh cho Admin!\n";
                break;
            }
            string tenFile;
            cout << "  Nhap ten file can nap (tim trong FileChuyenBiet) [Enter = DocGia_xuat.bin]: ";
            getline(cin, tenFile);
            if (tenFile.empty()) tenFile = "DocGia_xuat.bin";
            string duongDan = chuanHoaDuongDan(tenFile, DIR_CHUYEN_BIET);

            ifstream kiemTraNhap(duongDan.c_str(), ios::in | ios::binary);
            if (!kiemTraNhap.good()) {
                cout << "  [!] Khong the mo file " << duongDan << ".\n";
                kiemTraNhap.close();
                break;
            }
            kiemTraNhap.close();

            docFile(duongDan, true);
            tuDongLuuDuLieu();
            break;
        }
        default:
            cout << "  [!] Lua chon khong hop le, chon lai.\n";
        }
    } while (chon != 0);
}
