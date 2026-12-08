#include "MuonTra.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
#include <limits>

using namespace std;

QuanLyMuonTra::QuanLyMuonTra()
    : soLuongSach(3), headPhieu(nullptr),
    dsLichSu(nullptr), soLuongLS(0), sucChuaLS(0) {
    dsSach = new SachKho[soLuongSach]{
        { "ISBN001", "Cau truc du lieu va giai thuat", 5, 0 },
        { "ISBN002", "Lap trinh huong doi tuong C++", 3, 0 },
        { "ISBN003", "He dieu hanh co ban", 1, 0 }
    };
}

QuanLyMuonTra::~QuanLyMuonTra() {
    delete[] dsSach;
    delete[] dsLichSu;
    while (headPhieu != nullptr) {
        PhieuMuon* temp = headPhieu;
        headPhieu = headPhieu->next;
        delete temp;
    }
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

int QuanLyMuonTra::timIndexSach(const char* isbn) const {
    for (int i = 0; i < soLuongSach; ++i) {
        if (strcmp(dsSach[i].isbn, isbn) == 0) return i;
    }
    return -1;
}

void QuanLyMuonTra::themLichSu(const char* maPhieu, const char* cmnd, const char* isbn,
    const char* loaiGD, int ngayGD, double tienPhat) {
    if (soLuongLS >= sucChuaLS) {
        int moi = (sucChuaLS == 0) ? 10 : sucChuaLS * 2;
        LichSuGD* temp = new LichSuGD[moi];
        for (int i = 0; i < soLuongLS; ++i) temp[i] = dsLichSu[i];
        delete[] dsLichSu;
        dsLichSu = temp;
        sucChuaLS = moi;
    }

    LichSuGD ls{};
    strncpy(ls.maPhieu, maPhieu, sizeof(ls.maPhieu) - 1);
    strncpy(ls.cmnd, cmnd, sizeof(ls.cmnd) - 1);
    strncpy(ls.isbn, isbn, sizeof(ls.isbn) - 1);
    strncpy(ls.loaiGD, loaiGD, sizeof(ls.loaiGD) - 1);
    ls.ngayGD = ngayGD;
    ls.soTienPhat = tienPhat;
    dsLichSu[soLuongLS++] = ls;
}

int QuanLyMuonTra::demSachDangMuon(const char* cmnd) const {
    int dem = 0;
    PhieuMuon* p = headPhieu;
    while (p != nullptr) {
        if (!p->daTra && strcmp(p->cmnd, cmnd) == 0) {
            dem++;
        }
        p = p->next;
    }
    return dem;
}

bool QuanLyMuonTra::coPhieuQuaHan(const char* cmnd, int ngayHienTai) const {
    PhieuMuon* p = headPhieu;
    while (p != nullptr) {
        if (!p->daTra && strcmp(p->cmnd, cmnd) == 0) {
            if (sangSoNgay(ngayHienTai) > sangSoNgay(p->ngayHenTra)) {
                return true;
            }
        }
        p = p->next;
    }
    return false;
}

void QuanLyMuonTra::hienThiKhoSach() const {
    cout << "\n--- KHO SACH HIEN CO ---\n";
    for (int i = 0; i < soLuongSach; ++i) {
        cout << dsSach[i].isbn << " | " << dsSach[i].tenSach
            << " | Con lai: " << (dsSach[i].tongSoLuong - dsSach[i].dangMuon)
            << "/" << dsSach[i].tongSoLuong << "\n";
    }
}

void QuanLyMuonTra::lapPhieuMuon(const QuanLyDocGia& qlDG) {
    hienThiKhoSach();
    PhieuMuon* pm = new PhieuMuon{};
    pm->daTra = false;
    pm->ngayTraThucTe = 0;
    pm->tienPhat = 0.0;
    pm->next = nullptr;

    cout << "\n--- LAP PHIEU MUON SACH ---\n";
    cout << "Nhap Ma phieu: ";
    cin.getline(pm->maPhieu, sizeof(pm->maPhieu));

    PhieuMuon* cur = headPhieu;
    while (cur != nullptr) {
        if (strcmp(cur->maPhieu, pm->maPhieu) == 0) {
            cout << "[!] Ma phieu da ton tai!\n";
            delete pm;
            return;
        }
        cur = cur->next;
    }

    cout << "Nhap CMND doc gia: ";
    cin.getline(pm->cmnd, sizeof(pm->cmnd));
    if (!qlDG.tonTaiDocGia(pm->cmnd)) {
        cout << "[!] Khong tim thay doc gia trong he thong!\n";
        delete pm;
        return;
    }

    cout << "Nhap ISBN sach: ";
    cin.getline(pm->isbn, sizeof(pm->isbn));
    int idxSach = timIndexSach(pm->isbn);
    if (idxSach == -1) {
        cout << "[!] Khong tim thay sach co ISBN nay!\n";
        delete pm;
        return;
    }

    cout << "Nhap Ngay muon (YYYYMMDD, vd 20261208): ";
    cin >> pm->ngayMuon;
    cout << "Nhap Ngay hen tra (YYYYMMDD, vd 20261215): ";
    cin >> pm->ngayHenTra;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Rang buoc 1: Qua han
    if (coPhieuQuaHan(pm->cmnd, pm->ngayMuon)) {
        cout << "[TU CHOI] Doc gia dang co phieu qua han chua tra!\n";
        delete pm;
        return;
    }

    // Rang buoc 2: Vuot so luong cho phep
    if (demSachDangMuon(pm->cmnd) >= MAX_MUON_TOI_DA) {
        cout << "[TU CHOI] Doc gia da muon toi da " << MAX_MUON_TOI_DA << " cuon!\n";
        delete pm;
        return;
    }

    // Rang buoc 3: Sach da muon het
    SachKho& sach = dsSach[idxSach];
    if (sach.dangMuon >= sach.tongSoLuong) {
        cout << "[TU CHOI] Sach \"" << sach.tenSach << "\" da het trong kho!\n";
        delete pm;
        return;
    }

    pm->next = headPhieu;
    headPhieu = pm;
    sach.dangMuon++;

    themLichSu(pm->maPhieu, pm->cmnd, pm->isbn, "MUON", pm->ngayMuon, 0.0);
    cout << "[OK] Lap phieu muon thanh cong!\n";
}

void QuanLyMuonTra::traSach() {
    char maPhieu[20];
    int ngayTra;
    cout << "\n--- TRA SACH & TINH TIEN PHAT ---\n";
    cout << "Nhap Ma phieu muon: ";
    cin.getline(maPhieu, sizeof(maPhieu));

    PhieuMuon* p = headPhieu;
    while (p != nullptr && strcmp(p->maPhieu, maPhieu) != 0) {
        p = p->next;
    }

    if (p == nullptr) {
        cout << "[!] Khong tim thay phieu muon!\n";
        return;
    }
    if (p->daTra) {
        cout << "[!] Phieu nay da duoc tra truoc do!\n";
        return;
    }

    cout << "Nhap Ngay tra thuc te (YYYYMMDD): ";
    cin >> ngayTra;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    long long soNgayTre = sangSoNgay(ngayTra) - sangSoNgay(p->ngayHenTra);
    if (soNgayTre > 0) {
        p->tienPhat = soNgayTre * PHI_PHAT_MOI_NGAY;
    }
    else {
        soNgayTre = 0;
        p->tienPhat = 0.0;
    }

    p->ngayTraThucTe = ngayTra;
    p->daTra = true;

    int idxSach = timIndexSach(p->isbn);
    if (idxSach != -1 && dsSach[idxSach].dangMuon > 0) {
        dsSach[idxSach].dangMuon--;
    }

    themLichSu(p->maPhieu, p->cmnd, p->isbn, "TRA", ngayTra, p->tienPhat);

    cout << "[OK] Tra sach thanh cong.\n";
    cout << "So ngay tre han : " << soNgayTre << " ngay\n";
    cout << "Tien phat       : " << fixed << setprecision(0) << p->tienPhat << " VND\n";
}

void QuanLyMuonTra::xemDanhSachPhieuMuon() const {
    cout << "\n--- DANH SACH PHIEU MUON (LINKED LIST) ---\n";
    if (headPhieu == nullptr) {
        cout << "Chua co phieu muon nao.\n";
        return;
    }
    PhieuMuon* p = headPhieu;
    while (p != nullptr) {
        cout << "Ma phieu: " << p->maPhieu
            << " | CMND: " << p->cmnd
            << " | ISBN: " << p->isbn
            << " | Muon: " << p->ngayMuon
            << " | Hen tra: " << p->ngayHenTra
            << " | Trang thai: " << (p->daTra ? "Da tra" : "Dang muon")
            << " | Phat: " << fixed << setprecision(0) << p->tienPhat << " VND\n";
        p = p->next;
    }
}

void QuanLyMuonTra::xemLichSuGiaoDich() const {
    cout << "\n--- LICH SU GIAO DICH (DYNAMIC ARRAY) ---\n";
    if (soLuongLS == 0) {
        cout << "Chua co giao dich nao.\n";
        return;
    }
    for (int i = 0; i < soLuongLS; ++i) {
        cout << (i + 1) << ". [" << dsLichSu[i].loaiGD << "] Phieu: " << dsLichSu[i].maPhieu
            << " | CMND: " << dsLichSu[i].cmnd
            << " | ISBN: " << dsLichSu[i].isbn
            << " | Ngay: " << dsLichSu[i].ngayGD
            << " | Phat: " << fixed << setprecision(0) << dsLichSu[i].soTienPhat << " VND\n";
    }
}

void QuanLyMuonTra::luuFile() const {
    ofstream fPM(FILE_PHIEU, ios::binary);
    if (fPM) {
        int dem = 0;
        for (PhieuMuon* p = headPhieu; p != nullptr; p = p->next) dem++;
        fPM.write(reinterpret_cast<const char*>(&dem), sizeof(dem));
        for (PhieuMuon* p = headPhieu; p != nullptr; p = p->next) {
            PhieuMuon banGhi = *p;
            banGhi.next = nullptr;
            fPM.write(reinterpret_cast<const char*>(&banGhi), sizeof(PhieuMuon));
        }
    }

    ofstream fLS(FILE_LICHSU, ios::binary);
    if (fLS) {
        fLS.write(reinterpret_cast<const char*>(&soLuongLS), sizeof(soLuongLS));
        if (soLuongLS > 0) {
            fLS.write(reinterpret_cast<const char*>(dsLichSu), sizeof(LichSuGD) * soLuongLS);
        }
    }
}

void QuanLyMuonTra::docFile() {
    ifstream fPM(FILE_PHIEU, ios::binary);
    if (fPM) {
        int n = 0;
        fPM.read(reinterpret_cast<char*>(&n), sizeof(n));
        PhieuMuon* tail = nullptr;
        headPhieu = nullptr;
        for (int i = 0; i < n; ++i) {
            PhieuMuon* node = new PhieuMuon;
            fPM.read(reinterpret_cast<char*>(node), sizeof(PhieuMuon));
            node->next = nullptr;
            if (!node->daTra) {
                int idxSach = timIndexSach(node->isbn);
                if (idxSach != -1) dsSach[idxSach].dangMuon++;
            }
            if (headPhieu == nullptr) {
                headPhieu = tail = node;
            }
            else {
                tail->next = node;
                tail = node;
            }
        }
    }

    ifstream fLS(FILE_LICHSU, ios::binary);
    if (fLS) {
        int n = 0;
        fLS.read(reinterpret_cast<char*>(&n), sizeof(n));
        if (n > 0) {
            delete[] dsLichSu;
            soLuongLS = n;
            sucChuaLS = n;
            dsLichSu = new LichSuGD[sucChuaLS];
            fLS.read(reinterpret_cast<char*>(dsLichSu), sizeof(LichSuGD) * soLuongLS);
        }
    }
}