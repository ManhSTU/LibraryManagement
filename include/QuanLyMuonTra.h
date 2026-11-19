#pragma once

#include <iostream>
#include <string>

using namespace std;

// Cau truc ngay thang nam
struct Date {
    int day, month, year;

    long toDays() const;
    static int khoangCachNgay(Date d1, Date d2);
};

// Dynamic array quan ly lich su giao dich
struct GiaoDich {
    string maGD;
    string loaiGD;
    string cmnd;
    string isbn;
    string ngayGD;
};

class DynamicArrayLichSu {
private:
    GiaoDich* data;
    int size;
    int capacity;

    void resize();

public:
    DynamicArrayLichSu(int cap = 10);
    ~DynamicArrayLichSu();

    void themGiaoDich(string maGD, string loaiGD, string cmnd, string isbn, string ngayGD);
    void hienThiLichSu() const;
    int getSize() const;
};

// Linked list quan ly phieu muon
struct PhieuMuon {
    string maPhieu;
    string cmnd;
    string isbn;
    Date ngayMuon;
    Date ngayHenTra;
    int trangThai;
    long tienPhat;
};

struct NodePhieuMuon {
    PhieuMuon data;
    NodePhieuMuon* next;
};

class LinkedListPhieuMuon {
private:
    NodePhieuMuon* head;

public:
    LinkedListPhieuMuon();
    ~LinkedListPhieuMuon();

    int demSoSachDangMuon(string cmnd) const;
    bool kiemTraSachDaMuon(string isbn) const;
    bool lapPhieuMuon(string maPhieu, string cmnd, string isbn, Date ngayMuon, Date ngayHenTra, int maxChoPhep = 3);
    bool traSach(string maPhieu, Date ngayThucTeTra, long tienPhatMoiNgay = 5000);
    void hienThiPhieuMuon() const;
};
 = 0;
        capacity = cap;
        data = new GiaoDich[capacity];
    }

    ~DynamicArrayLichSu() {
        delete[] data;
    }

    void themGiaoDich(string maGD, string loaiGD, string cmnd, string isbn, string ngayGD) {
        if (size >= capacity) {
            resize();
        }
        data[size++] = { maGD, loaiGD, cmnd, isbn, ngayGD };
    }

    void hienThiLichSu() const {
        cout << "\n--- LICH SU GIAO DICH (DYNAMIC ARRAY) ---\n";
        for (int i = 0; i < size; i++) {
            cout << i + 1 << ". Ma GD: " << data[i].maGD
                << " | Loai: " << data[i].loaiGD
                << " | CMND: " << data[i].cmnd
                << " | ISBN: " << data[i].isbn
                << " | Ngay: " << data[i].ngayGD << "\n";
        }
    }

    int getSize() const { return size; }
};


// =========================================================================
// PHAN 3: LINKED LIST - Quan ly Phieu muon (Borrow Tickets)
// =========================================================================
struct PhieuMuon {
    string maPhieu;
    string cmnd;
    string isbn;
    Date ngayMuon;
    Date ngayHenTra;
    int trangThai; // 0: Dang muon, 1: Da tra dung han, 2: Qua han/Phat
    long tienPhat;
};

struct NodePhieuMuon {
    PhieuMuon data;
    NodePhieuMuon* next;
};

class LinkedListPhieuMuon {
private:
    NodePhieuMuon* head;

public:
    LinkedListPhieuMuon() {
        head = nullptr;
    }

    ~LinkedListPhieuMuon() {
        NodePhieuMuon* current = head;
        while (current != nullptr) {
            NodePhieuMuon* next = current->next;
            delete current;
            current = next;
        }
    }

    // Dem so sach dang muon cua doc gia (Kiem tra vuot so luong cho phep)
    int demSoSachDangMuon(string cmnd) const {
        int count = 0;
        NodePhieuMuon* curr = head;
        while (curr != nullptr) {
            if (curr->data.cmnd == cmnd && curr->data.trangThai == 0) {
                count++;
            }
            curr = curr->next;
        }
        return count;
    }

    // Kiem tra sach da co ai muon chua tra (Sach da muon het)
    bool kiemTraSachDaMuon(string isbn) const {
        NodePhieuMuon* curr = head;
        while (curr != nullptr) {
            if (curr->data.isbn == isbn && curr->data.trangThai == 0) {
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    // Lap phieu muon (Tich hop kiem tra rang buoc: qua han, vuot so luong, sach da muon het)
    bool lapPhieuMuon(string maPhieu, string cmnd, string isbn, Date ngayMuon, Date ngayHenTra, int maxChoPhep = 3) {
        if (kiemTraSachDaMuon(isbn)) {
            cout << "[LOI] Sach (ISBN: " << isbn << ") da co nguoi muon va chua tra!\n";
            return false;
        }

        if (demSoSachDangMuon(cmnd) >= maxChoPhep) {
            cout << "[LOI] Doc gia (CMND: " << cmnd << ") da dat toi da so sach cho phep (" << maxChoPhep << ")!\n";
            return false;
        }

        NodePhieuMuon* newNode = new NodePhieuMuon();
        newNode->data = { maPhieu, cmnd, isbn, ngayMuon, ngayHenTra, 0, 0 };
        newNode->next = head;
        head = newNode;

        cout << "[THANH CONG] Lap phieu muon thanh cong!\n";
        return true;
    }

    // Tra sach, cap nhat trang thai, tinh tien phat qua han
    bool traSach(string maPhieu, Date ngayThucTeTra, long tienPhatMoiNgay = 5000) {
        NodePhieuMuon* curr = head;
        while (curr != nullptr) {
            if (curr->data.maPhieu == maPhieu) {
                if (curr->data.trangThai != 0) {
                    cout << "[LOI] Phieu nay da duoc tra truoc do hoac khong hop le!\n";
                    return false;
                }

                int soNgayTre = Date::khoangCachNgay(curr->data.ngayHenTra, ngayThucTeTra);
                if (soNgayTre > 0) {
                    curr->data.trangThai = 2;
                    curr->data.tienPhat = (long)soNgayTre * tienPhatMoiNgay;
                    cout << "[THONG BAO] Tra qua han " << soNgayTre << " ngay. Tien phat: " << curr->data.tienPhat << " VND\n";
                }
                else {
                    curr->data.trangThai = 1;
                    curr->data.tienPhat = 0;
                    cout << "[THONG BAO] Tra dung han. Khong co tien phat.\n";
                }
                return true;
            }
            curr = curr->next;
        }
        cout << "[LOI] Khong tim thay ma phieu muon!\n";
        return false;
    }

    // Hien thi danh sach phieu muon
    void hienThiPhieuMuon() const {
        cout << "\n--- DANH SACH PHIEU MUON (LINKED LIST) ---\n";
        NodePhieuMuon* curr = head;
        while (curr != nullptr) {
            cout << "Ma Phieu: " << curr->data.maPhieu
                << " | CMND: " << curr->data.cmnd
                << " | ISBN: " << curr->data.isbn
                << " | Trang thai: " << (curr->data.trangThai == 0 ? "Dang muon" : (curr->data.trangThai == 1 ? "Da tra" : "Qua han"))
                << " | Tien phat: " << curr->data.tienPhat << " VND\n";
            curr = curr->next;
        }
    }
};