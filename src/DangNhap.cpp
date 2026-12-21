#include "DangNhap.h"
#include <ctime>

// ============================================================
//            TIEN ICH QUAN LY THU MUC & SAO LUU
// ============================================================
void khoiTaoThuMucHeThong() {
    CreateDirectoryA("DataMacDinh", NULL);
    CreateDirectoryA("Backup", NULL);
    CreateDirectoryA("FileChuyenBiet", NULL);
}

string layTenFileCoBan(const string& duongDan) {
    size_t pos = duongDan.find_last_of("\\/");
    if (pos == string::npos) return duongDan;
    return duongDan.substr(pos + 1);
}

string chuanHoaDuongDan(const string& tenFile, const string& thuMucMacDinh) {
    if (tenFile.empty()) return "";
    if (tenFile.find('\\') != string::npos ||
        tenFile.find('/') != string::npos ||
        tenFile.find(':') != string::npos) {
        return tenFile;
    }
    return thuMucMacDinh + tenFile;
}

void saoLuuMotFileTheoNgay(const string& duongDanNguon) {
    if (duongDanNguon.empty()) return;
    DWORD trangThai = GetFileAttributesA(duongDanNguon.c_str());
    if (trangThai == INVALID_FILE_ATTRIBUTES) return;

    khoiTaoThuMucHeThong();

    string tenCoBan = layTenFileCoBan(duongDanNguon);
    string phanTen = tenCoBan;
    string phanMoRong = "";
    size_t dotPos = tenCoBan.find_last_of('.');
    if (dotPos != string::npos) {
        phanTen = tenCoBan.substr(0, dotPos);
        phanMoRong = tenCoBan.substr(dotPos);
    }

    time_t bayGio = time(NULL);
    tm ngay;
    localtime_s(&ngay, &bayGio);

    char tenBackup[260];
    sprintf_s(tenBackup, sizeof(tenBackup),
        "Backup\\%s_%04d-%02d-%02d%s",
        phanTen.c_str(),
        ngay.tm_year + 1900,
        ngay.tm_mon + 1,
        ngay.tm_mday,
        phanMoRong.c_str());

    if (GetFileAttributesA(tenBackup) != INVALID_FILE_ATTRIBUTES) return;

    if (CopyFileA(duongDanNguon.c_str(), tenBackup, TRUE)) {
        cout << "[+] Da sao luu: " << tenBackup << "\n";
    }
}

void saoLuuToanBoHeThongTheoNgay() {
    saoLuuMotFileTheoNgay("DataMacDinh\\accounts.txt");
    saoLuuMotFileTheoNgay("DataMacDinh\\MaThuThu.txt");
    saoLuuMotFileTheoNgay("DataMacDinh\\dmSachisbnASC.bin");
    saoLuuMotFileTheoNgay("DataMacDinh\\dmSachisbnDESC.bin");
    saoLuuMotFileTheoNgay("DataMacDinh\\DocGia.bin");
    saoLuuMotFileTheoNgay("DataMacDinh\\PhieuMuon.bin");
    saoLuuMotFileTheoNgay("DataMacDinh\\LichSuGD.bin");
    saoLuuMotFileTheoNgay("DataMacDinh\\log_giaodich.txt");
}

// ============================================================
//                  TIEN ICH MAU SAC CONSOLE
// ============================================================
void datMauConsole(int maMau) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, (WORD)maMau);
}

void datMauTheoQuyen(int quyen) {
    switch (quyen) {
    case QUYEN_ADMIN:
        datMauConsole(MAU_ADMIN);
        break;
    case QUYEN_THU_THU:
        datMauConsole(MAU_THU_THU);
        break;
    case QUYEN_DOC_GIA:
        datMauConsole(MAU_DOC_GIA);
        break;
    default:
        datMauConsole(MAU_MAC_DINH);
        break;
    }
}

void khoiPhucMauMacDinh() {
    datMauConsole(MAU_MAC_DINH);
}

// ============================================================
//             KHOI TAO & TAI KHOAN / MA MAC DINH
// ============================================================
QuanLyTaiKhoan::QuanLyTaiKhoan(const string& tenFile, const string& tenFileMaTT) {
    khoiTaoThuMucHeThong();
    fileTaiKhoan = chuanHoaDuongDan(tenFile, DIR_MAC_DINH);
    fileMaThuThu = chuanHoaDuongDan(tenFileMaTT, DIR_MAC_DINH);
    taiKhoanHienTai = { "", "", QUYEN_CHUA_DANG_NHAP, "" };
}

QuanLyTaiKhoan::~QuanLyTaiKhoan() {
    ghiFileTaiKhoan();
    ghiFileMaThuThu();
}

void QuanLyTaiKhoan::khoiTaoTaiKhoanMacDinh() {
    dsTaiKhoan.clear();

    // 1. Tai khoan Admin co dinh
    dsTaiKhoan.push_back({ "ManhNghia", "doantinhoc2026", QUYEN_ADMIN, "ADMIN" });

    // 2. Hai tai khoan Thu thu co dinh (gan ma THUTHU1 va THUTHU2)
    dsTaiKhoan.push_back({ "NDManh", "manhmeo", QUYEN_THU_THU, "THUTHU1" });
    dsTaiKhoan.push_back({ "LTNghia", "Nghialazy", QUYEN_THU_THU, "THUTHU2" });

    // 3. 20 tai khoan Doc gia tuong ung 20 doc gia mac dinh (mat khau rieng biet)
    dsTaiKhoan.push_back({ "docgia1",  "dg123",     QUYEN_DOC_GIA, "001000000001" });
    dsTaiKhoan.push_back({ "docgia2",  "dg234",     QUYEN_DOC_GIA, "001000000002" });
    dsTaiKhoan.push_back({ "docgia3",  "dg345",     QUYEN_DOC_GIA, "001000000003" });
    dsTaiKhoan.push_back({ "docgia4",  "dg456",     QUYEN_DOC_GIA, "001000000004" });
    dsTaiKhoan.push_back({ "docgia5",  "huy2026",   QUYEN_DOC_GIA, "001000000005" });
    dsTaiKhoan.push_back({ "docgia6",  "lan998",    QUYEN_DOC_GIA, "001000000006" });
    dsTaiKhoan.push_back({ "docgia7",  "kiet741",   QUYEN_DOC_GIA, "001000000007" });
    dsTaiKhoan.push_back({ "docgia8",  "thao552",   QUYEN_DOC_GIA, "001000000008" });
    dsTaiKhoan.push_back({ "docgia9",  "minh809",   QUYEN_DOC_GIA, "001000000009" });
    dsTaiKhoan.push_back({ "docgia10", "linh310",   QUYEN_DOC_GIA, "001000000010" });
    dsTaiKhoan.push_back({ "docgia11", "thang611",  QUYEN_DOC_GIA, "001000000011" });
    dsTaiKhoan.push_back({ "docgia12", "vy412",     QUYEN_DOC_GIA, "001000000012" });
    dsTaiKhoan.push_back({ "docgia13", "hung913",   QUYEN_DOC_GIA, "001000000013" });
    dsTaiKhoan.push_back({ "docgia14", "phuong214", QUYEN_DOC_GIA, "001000000014" });
    dsTaiKhoan.push_back({ "docgia15", "tung715",   QUYEN_DOC_GIA, "001000000015" });
    dsTaiKhoan.push_back({ "docgia16", "ngan816",   QUYEN_DOC_GIA, "001000000016" });
    dsTaiKhoan.push_back({ "docgia17", "chau517",   QUYEN_DOC_GIA, "001000000017" });
    dsTaiKhoan.push_back({ "docgia18", "dang318",   QUYEN_DOC_GIA, "001000000018" });
    dsTaiKhoan.push_back({ "docgia19", "truong119", QUYEN_DOC_GIA, "001000000019" });
    dsTaiKhoan.push_back({ "docgia20", "trang920",  QUYEN_DOC_GIA, "001000000020" });
}

void QuanLyTaiKhoan::khoiTaoMaThuThuMacDinh() {
    dsMaThuThu.clear();
    dsMaThuThu.push_back({ "TTmot", false, "THUTHU1" });
    dsMaThuThu.push_back({ "TT2",   false, "THUTHU2" });
    dsMaThuThu.push_back({ "TTba",  true,  "CHUA_GAN" });
}

// ============================================================
//              DOC / GHI FILE TXT AN TOAN & SAO LUU
// ============================================================
void QuanLyTaiKhoan::docFileTaiKhoan() {
    khoiTaoThuMucHeThong();
    ifstream f(fileTaiKhoan.c_str());
    if (!f.good()) {
        f.close();
        khoiTaoTaiKhoanMacDinh();
        ghiFileTaiKhoan();
        cout << "[+] Khoi tao file tai khoan mac dinh: " << fileTaiKhoan << "\n";
        return;
    }

    dsTaiKhoan.clear();
    string dong;
    while (getline(f, dong)) {
        if (dong.empty() || dong[0] == '#') continue;

        stringstream ss(dong);
        string user, pass, strQuyen, cmnd;
        if (getline(ss, user, '|') &&
            getline(ss, pass, '|') &&
            getline(ss, strQuyen, '|')) {
            getline(ss, cmnd);
            int q = QUYEN_DOC_GIA;
            try { q = stoi(strQuyen); }
            catch (...) { q = QUYEN_DOC_GIA; }

            if (!user.empty() && !pass.empty()) {
                dsTaiKhoan.push_back({ user, pass, q, cmnd });
            }
        }
    }
    f.close();

    if (dsTaiKhoan.empty()) {
        khoiTaoTaiKhoanMacDinh();
        ghiFileTaiKhoan();
    }
    else {
        cout << "[OK] Da nap " << dsTaiKhoan.size() << " tai khoan tu " << fileTaiKhoan << "\n";
    }
}

void QuanLyTaiKhoan::ghiFileTaiKhoan() const {
    khoiTaoThuMucHeThong();
    string fileTam = fileTaiKhoan + ".tmp";
    ofstream fOut(fileTam.c_str(), ios::out | ios::trunc);
    if (!fOut) {
        cout << "[!] Khong the ghi file tai khoan!\n";
        return;
    }

    fOut << "# Dinh dang: username|password|quyen(1:Admin,2:ThuThu,3:DocGia)|cmndLienKet\n";
    for (size_t i = 0; i < dsTaiKhoan.size(); i++) {
        fOut << dsTaiKhoan[i].username << "|"
            << dsTaiKhoan[i].password << "|"
            << dsTaiKhoan[i].quyen << "|"
            << dsTaiKhoan[i].cmndLienKet << "\n";
    }
    fOut.close();

    remove(fileTaiKhoan.c_str());
    rename(fileTam.c_str(), fileTaiKhoan.c_str());
}

void QuanLyTaiKhoan::docFileMaThuThu() {
    khoiTaoThuMucHeThong();
    ifstream f(fileMaThuThu.c_str());
    if (!f.good()) {
        f.close();
        khoiTaoMaThuThuMacDinh();
        ghiFileMaThuThu();
        cout << "[+] Khoi tao file ma xac nhan Thu thu mac dinh: " << fileMaThuThu << "\n";
        return;
    }

    dsMaThuThu.clear();
    string dong;
    while (getline(f, dong)) {
        if (dong.empty() || dong[0] == '#') continue;

        stringstream ss(dong);
        string ma, trangThaiStr, lienKet;
        if (getline(ss, ma, '|') && getline(ss, trangThaiStr, '|')) {
            getline(ss, lienKet);
            if (lienKet.empty()) lienKet = "CHUA_GAN";
            if (!ma.empty()) {
                bool chuaDung = (trangThaiStr == "true" || trangThaiStr == "1");
                dsMaThuThu.push_back({ ma, chuaDung, lienKet });
            }
        }
    }
    f.close();

    if (dsMaThuThu.empty()) {
        khoiTaoMaThuThuMacDinh();
        ghiFileMaThuThu();
    }
    else {
        cout << "[OK] Da nap " << dsMaThuThu.size() << " ma xac nhan Thu thu tu " << fileMaThuThu << "\n";
    }
}

void QuanLyTaiKhoan::ghiFileMaThuThu() const {
    khoiTaoThuMucHeThong();
    string fileTam = fileMaThuThu + ".tmp";
    ofstream fOut(fileTam.c_str(), ios::out | ios::trunc);
    if (!fOut) {
        cout << "[!] Khong the ghi file ma xac nhan Thu thu!\n";
        return;
    }

    fOut << "# Dinh dang: maAdminCap|trangThai(true:chua dung, false:da dung)|maThuThuLienKet\n";
    for (size_t i = 0; i < dsMaThuThu.size(); i++) {
        fOut << dsMaThuThu[i].ma << "|"
            << (dsMaThuThu[i].chuaDung ? "true" : "false") << "|"
            << dsMaThuThu[i].maThuThuLienKet << "\n";
    }
    fOut.close();

    remove(fileMaThuThu.c_str());
    rename(fileTam.c_str(), fileMaThuThu.c_str());
}

void QuanLyTaiKhoan::saoLuuTaiKhoanTheoNgay() const {
    saoLuuMotFileTheoNgay(fileTaiKhoan);
    saoLuuMotFileTheoNgay(fileMaThuThu);
}

string QuanLyTaiKhoan::layFileTaiKhoan() const {
    return fileTaiKhoan;
}

string QuanLyTaiKhoan::layFileMaThuThu() const {
    return fileMaThuThu;
}

// ============================================================
//       NGHIEP VU TAO & QUAN LY MA ADMIN CAP CHO THU THU
// ============================================================
bool QuanLyTaiKhoan::tonTaiMaThuThu(const string& ma) const {
    for (size_t i = 0; i < dsMaThuThu.size(); i++) {
        if (dsMaThuThu[i].ma == ma) return true;
    }
    return false;
}

void QuanLyTaiKhoan::xemDanhSachMaThuThu() const {
    cout << "\n  --- DANH SACH MA XAC NHAN DANG KY THU THU ---\n";
    cout << "  " << left << setw(18) << "Ma xac nhan"
        << setw(22) << "Trang thai"
        << setw(16) << "Thu thu gan" << "\n";
    cout << "  " << string(56, '-') << "\n";
    for (size_t i = 0; i < dsMaThuThu.size(); i++) {
        cout << "  " << left << setw(18) << dsMaThuThu[i].ma
            << setw(22) << (dsMaThuThu[i].chuaDung ? "true (Chua dung)" : "false (Da dung)")
            << setw(16) << dsMaThuThu[i].maThuThuLienKet << "\n";
    }
}

void QuanLyTaiKhoan::taoMaAdminChoThuThu() {
    if (taiKhoanHienTai.quyen != QUYEN_ADMIN) {
        cout << "  [TU CHOI] Chi Admin moi co quyen tao ma xac nhan Thu thu!\n";
        return;
    }

    xemDanhSachMaThuThu();

    cout << "\n  --- TAO MA XAC NHAN MOI CHO THU THU ---\n";
    string maMoi;
    cout << "  Nhap ma xac nhan moi (khong chua dau '|', Enter de huy): ";
    getline(cin, maMoi);

    if (maMoi.empty()) {
        cout << "  Da huy thao tac.\n";
        return;
    }
    if (maMoi.find('|') != string::npos) {
        cout << "  [!] Ma xac nhan khong duoc chua ky tu '|'!\n";
        return;
    }
    if (tonTaiMaThuThu(maMoi)) {
        cout << "  [!] Ma \"" << maMoi << "\" da ton tai trong he thong!\n";
        return;
    }

    dsMaThuThu.push_back({ maMoi, true, "CHUA_GAN" });
    ghiFileMaThuThu();
    cout << "  [OK] Da tao ma xac nhan \"" << maMoi << "\" (trang thai: true - chua dung) va luu vao " << fileMaThuThu << "!\n";
}

// ============================================================
//              NGHIEP VU DANG NHAP / DANG KY / DOI PASS
// ============================================================
bool QuanLyTaiKhoan::tonTaiUsername(const string& user) const {
    for (size_t i = 0; i < dsTaiKhoan.size(); i++) {
        if (dsTaiKhoan[i].username == user) return true;
    }
    return false;
}

bool QuanLyTaiKhoan::dangNhap() {
    int chonQuyen = 0;
    while (true) {
        khoiPhucMauMacDinh();
        cout << "\n+----------------------------------------------------+\n";
        cout << "|              CHON VAI TRO DANG NHAP                |\n";
        cout << "+----------------------------------------------------+\n";
        cout << "|  1. Dang nhap voi quyen Admin                      |\n";
        cout << "|  2. Dang nhap voi quyen Thu thu                    |\n";
        cout << "|  3. Dang nhap voi quyen Doc gia                    |\n";
        cout << "|  0. Quay lai menu chinh                            |\n";
        cout << "+----------------------------------------------------+\n";
        cout << " Chon vai tro (0-3): ";

        if (!(cin >> chonQuyen)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "  [!] Lua chon khong hop le! Vui long nhap so tu 0 den 3.\n";
            continue;
        }
        cin.ignore(10000, '\n');

        if (chonQuyen == 0) {
            return false;
        }
        if (chonQuyen < QUYEN_ADMIN || chonQuyen > QUYEN_DOC_GIA) {
            cout << "  [!] Vui long chon dung vai tro (1: Admin, 2: Thu thu, 3: Doc gia).\n";
            continue;
        }
        break;
    }

    datMauTheoQuyen(chonQuyen);
    string tenVaiTro = layTenQuyen(chonQuyen);
    cout << "\n  --- DANG NHAP QUYEN " << tenVaiTro << " ---\n";

    string user, pass;
    if (chonQuyen == QUYEN_DOC_GIA) {
        cout << "  Username (hoac CMND) : ";
    }
    else {
        cout << "  Username             : ";
    }
    getline(cin, user);

    cout << "  Password             : ";
    getline(cin, pass);

    for (size_t i = 0; i < dsTaiKhoan.size(); i++) {
        bool khopTaiKhoan = (dsTaiKhoan[i].username == user);
        if (chonQuyen == QUYEN_DOC_GIA && !dsTaiKhoan[i].cmndLienKet.empty() && dsTaiKhoan[i].cmndLienKet == user) {
            khopTaiKhoan = true;
        }

        if (khopTaiKhoan && dsTaiKhoan[i].password == pass) {
            if (dsTaiKhoan[i].quyen != chonQuyen) {
                khoiPhucMauMacDinh();
                cout << "  [!] Tai khoan nay thuoc quyen " << layTenQuyen(dsTaiKhoan[i].quyen)
                    << ", khong phai quyen " << tenVaiTro << "!\n";
                return false;
            }

            taiKhoanHienTai = dsTaiKhoan[i];
            datMauTheoQuyen(taiKhoanHienTai.quyen);
            cout << "\n  [OK] Dang nhap thanh cong! Xin chao " << taiKhoanHienTai.username
                << " (" << layTenQuyen(taiKhoanHienTai.quyen) << ")\n";

            // Tu dong sao luu file accounts.txt theo ngay khi dang nhap bang bat ky quyen nao
            saoLuuMotFileTheoNgay(fileTaiKhoan);

            // Neu la Admin hoac Thu thu thi sao luu them toan bo cac file du lieu con lai
            if (taiKhoanHienTai.quyen == QUYEN_ADMIN || taiKhoanHienTai.quyen == QUYEN_THU_THU) {
                saoLuuToanBoHeThongTheoNgay();
            }
            return true;
        }
    }

    khoiPhucMauMacDinh();
    cout << "  [!] Sai thong tin dang nhap cho quyen " << tenVaiTro << "!\n";
    return false;
}

void QuanLyTaiKhoan::dangXuat() {
    taiKhoanHienTai = { "", "", QUYEN_CHUA_DANG_NHAP, "" };
    khoiPhucMauMacDinh();
    cout << "\n  [OK] Da dang xuat khoi he thong.\n";
}

void QuanLyTaiKhoan::dangKyDocGia() {
    cout << "\n  --- DANG KY TAI KHOAN DOC GIA ---\n";
    string user, pass, cmnd;

    cout << "  Nhap Username moi (khong chua dau '|'): ";
    getline(cin, user);
    if (user.empty() || user.find('|') != string::npos) {
        cout << "  [!] Username khong hop le!\n";
        return;
    }
    if (tonTaiUsername(user)) {
        cout << "  [!] Username da ton tai, vui long chon ten khac!\n";
        return;
    }

    cout << "  Nhap Password moi (khong chua dau '|'): ";
    getline(cin, pass);
    if (pass.empty() || pass.find('|') != string::npos) {
        cout << "  [!] Password khong hop le!\n";
        return;
    }

    cout << "  Nhap so CMND/CCCD cua ban (de tra cuu phieu muon): ";
    getline(cin, cmnd);
    if (cmnd.empty() || cmnd.find('|') != string::npos) {
        cout << "  [!] So CMND khong hop le!\n";
        return;
    }

    dsTaiKhoan.push_back({ user, pass, QUYEN_DOC_GIA, cmnd });
    ghiFileTaiKhoan();
    cout << "  [OK] Dang ky tai khoan Doc gia thanh cong! Ban co the dang nhap ngay.\n";
}

void QuanLyTaiKhoan::dangKyThuThu() {
    cout << "\n  --- DANG KY TAI KHOAN THU THU ---\n";

    string maCode;
    cout << "  Nhap ma xac nhan cua Admin cap: ";
    getline(cin, maCode);

    int viTriMa = -1;
    for (size_t i = 0; i < dsMaThuThu.size(); i++) {
        if (dsMaThuThu[i].ma == maCode) {
            viTriMa = (int)i;
            break;
        }
    }

    if (viTriMa == -1) {
        cout << "  [TU CHOI] Ma xac nhan khong ton tai!\n";
        return;
    }
    if (!dsMaThuThu[viTriMa].chuaDung) {
        cout << "  [TU CHOI] Ma xac nhan \"" << maCode << "\" da duoc su dung cho "
            << dsMaThuThu[viTriMa].maThuThuLienKet << "!\n";
        return;
    }

    string user, pass;
    cout << "  Nhap Username Thu thu moi (khong chua dau '|'): ";
    getline(cin, user);
    if (user.empty() || user.find('|') != string::npos) {
        cout << "  [!] Username khong hop le!\n";
        return;
    }
    if (tonTaiUsername(user)) {
        cout << "  [!] Username da ton tai, vui long chon ten khac!\n";
        return;
    }

    cout << "  Nhap Password moi (khong chua dau '|'): ";
    getline(cin, pass);
    if (pass.empty() || pass.find('|') != string::npos) {
        cout << "  [!] Password khong hop le!\n";
        return;
    }

    int soThuTuTT = 1;
    for (size_t i = 0; i < dsTaiKhoan.size(); i++) {
        if (dsTaiKhoan[i].quyen == QUYEN_THU_THU) soThuTuTT++;
    }
    string maDinhDanhTT = "THUTHU" + to_string(soThuTuTT);

    // Cap nhat trang thai ma sang false (da dung) va gan ma Thu thu tuong ung
    dsMaThuThu[viTriMa].chuaDung = false;
    dsMaThuThu[viTriMa].maThuThuLienKet = maDinhDanhTT;
    ghiFileMaThuThu();

    dsTaiKhoan.push_back({ user, pass, QUYEN_THU_THU, maDinhDanhTT });
    ghiFileTaiKhoan();
    cout << "  [OK] Dang ky tai khoan Thu thu thanh cong! (Ma \"" << maCode
        << "\" da gan cho " << maDinhDanhTT << ")\n";
}

void QuanLyTaiKhoan::doiMatKhau() {
    cout << "\n  --- DOI MAT KHAU TAI KHOAN ---\n";
    string user, passCu, passMoi;

    cout << "  Nhap Username     : ";
    getline(cin, user);
    cout << "  Nhap Mat khau cu  : ";
    getline(cin, passCu);

    for (size_t i = 0; i < dsTaiKhoan.size(); i++) {
        if (dsTaiKhoan[i].username == user && dsTaiKhoan[i].password == passCu) {
            cout << "  Nhap Mat khau moi : ";
            getline(cin, passMoi);
            if (passMoi.empty() || passMoi.find('|') != string::npos) {
                cout << "  [!] Mat khau moi khong hop le!\n";
                return;
            }

            // Tu dong sao luu file accounts.txt theo ngay truoc khi ghi de mat khau moi
            saoLuuMotFileTheoNgay(fileTaiKhoan);

            dsTaiKhoan[i].password = passMoi;
            if (taiKhoanHienTai.username == user) {
                taiKhoanHienTai.password = passMoi;
            }
            ghiFileTaiKhoan();
            cout << "  [OK] Doi mat khau thanh cong va da luu vao file " << fileTaiKhoan << "!\n";
            return;
        }
    }

    cout << "  [!] Khong tim thay tai khoan hoac mat khau cu khong dung!\n";
}

// ============================================================
//                  TRUY XUAT THONG TIN QUYEN
// ============================================================
bool QuanLyTaiKhoan::daDangNhap() const {
    return taiKhoanHienTai.quyen != QUYEN_CHUA_DANG_NHAP;
}

int QuanLyTaiKhoan::layQuyenHienTai() const {
    return taiKhoanHienTai.quyen;
}

string QuanLyTaiKhoan::layUsernameHienTai() const {
    return taiKhoanHienTai.username;
}

string QuanLyTaiKhoan::layCMNDHienTai() const {
    return taiKhoanHienTai.cmndLienKet;
}

string QuanLyTaiKhoan::layTenQuyen(int quyen) const {
    switch (quyen) {
    case QUYEN_ADMIN:   return "ADMIN";
    case QUYEN_THU_THU: return "THU THU";
    case QUYEN_DOC_GIA: return "DOC GIA";
    default:            return "KHACH";
    }
}

// ============================================================
//                  MENU MAN HINH DANG NHAP
// ============================================================
bool QuanLyTaiKhoan::MenuDangNhap() {
    int chon;
    do {
        khoiPhucMauMacDinh();
        cout << "\n+====================================================+\n";
        cout << "|         HE THONG QUAN LY THU VIEN - DANG NHAP      |\n";
        cout << "+====================================================+\n";
        cout << "|  1. Dang nhap he thong (Admin / Thu thu / Doc gia) |\n";
        cout << "|  2. Dang ky tai khoan Doc gia                      |\n";
        cout << "|  3. Dang ky tai khoan Thu thu (Can ma Admin cap)   |\n";
        cout << "|  4. Doi mat khau                                   |\n";
        cout << "|  0. Thoat chuong trinh                             |\n";
        cout << "+====================================================+\n";
        cout << " Chon chuc nang: ";
        if (!(cin >> chon)) {
            cin.clear();
            cin.ignore(10000, '\n');
            chon = -1;
        }
        else {
            cin.ignore(10000, '\n');
        }

        switch (chon) {
        case 1:
            if (dangNhap()) return true;
            break;
        case 2:
            dangKyDocGia();
            break;
        case 3:
            dangKyThuThu();
            break;
        case 4:
            doiMatKhau();
            break;
        case 0:
            ghiFileTaiKhoan();
            ghiFileMaThuThu();
            return false;
        default:
            cout << "  [!] Lua chon khong hop le, vui long chon lai.\n";
        }
    } while (true);
}
