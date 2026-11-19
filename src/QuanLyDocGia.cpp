#include "QuanLyDocGia.h"

// ==========================================
//       HAM HO TRO DOC / GHI STRING NHI PHAN
// ==========================================
namespace {
    void ghiStringNhiPhan(ofstream& out, const string& s) {
        size_t len = s.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        if (len > 0) {
            out.write(s.data(), len);
        }
    }

    bool docStringNhiPhan(ifstream& in, string& s) {
        size_t len = 0;
        if (!in.read(reinterpret_cast<char*>(&len), sizeof(len))) {
            return false;
        }
        s.resize(len);
        if (len > 0) {
            if (!in.read(&s[0], len)) {
                return false;
            }
        }
        return true;
    }
}

// ==========================================
//          DINH NGHIA CHI TIET HAM
// ==========================================

int hashFunction(string cmnd, int capacity) {
    unsigned long hash = 0;
    for (char c : cmnd) {
        hash = (hash * 31) + c;
    }
    return hash % capacity;
}

void khoiTaoHashTable(HashTable& ht, int size) {
    ht.capacity = size;
    ht.table.resize(ht.capacity, nullptr);
}

void giaiPhongHashTable(HashTable& ht) {
    for (int i = 0; i < ht.capacity; ++i) {
        DocGia* current = ht.table[i];
        while (current != nullptr) {
            DocGia* temp = current;
            current = current->next;
            delete temp;
        }
        ht.table[i] = nullptr;
    }
}

DocGia* taoDocGia(string cmnd, string hoTen, string email, string sdt, string loaiThe) {
    DocGia* p = new DocGia;
    p->cmnd = cmnd;
    p->hoTen = hoTen;
    p->email = email;
    p->sdt = sdt;
    p->loaiThe = loaiThe;
    p->next = nullptr;
    return p;
}

void insert(HashTable& ht, string cmnd, string hoTen, string email, string sdt, string loaiThe) {
    int index = hashFunction(cmnd, ht.capacity);
    DocGia* current = ht.table[index];

    while (current != nullptr) {
        if (current->cmnd == cmnd) {
            cout << "-> Doc gia voi CMND " << cmnd << " da ton tai!\n";
            return;
        }
        current = current->next;
    }

    DocGia* newNode = taoDocGia(cmnd, hoTen, email, sdt, loaiThe);
    newNode->next = ht.table[index];
    ht.table[index] = newNode;
    cout << "-> Them doc gia thanh cong!\n";
}

DocGia* searchByCMND(HashTable& ht, string cmnd, int& steps) {
    int index = hashFunction(cmnd, ht.capacity);
    DocGia* current = ht.table[index];
    steps = 0;

    while (current != nullptr) {
        steps++;
        if (current->cmnd == cmnd) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void update(HashTable& ht, string cmnd, string hoTen, string email, string sdt, string loaiThe) {
    int steps = 0;
    DocGia* docGia = searchByCMND(ht, cmnd, steps);
    if (docGia != nullptr) {
        docGia->hoTen = hoTen;
        docGia->email = email;
        docGia->sdt = sdt;
        docGia->loaiThe = loaiThe;
        cout << "-> Cap nhat thong tin doc gia thanh cong!\n";
    }
    else {
        cout << "-> Khong tim thay doc gia co CMND nay!\n";
    }
}

void remove(HashTable& ht, string cmnd) {
    int index = hashFunction(cmnd, ht.capacity);
    DocGia* current = ht.table[index];
    DocGia* prev = nullptr;

    while (current != nullptr) {
        if (current->cmnd == cmnd) {
            if (prev == nullptr) {
                ht.table[index] = current->next;
            }
            else {
                prev->next = current->next;
            }
            delete current;
            cout << "-> Xoa doc gia thanh cong!\n";
            return;
        }
        prev = current;
        current = current->next;
    }
    cout << "-> Khong tim thay doc gia de xoa!\n";
}

void thongKeTheoLoaiThe(HashTable& ht, string loaiThe) {
    cout << "\n================ THONG KE DOC GIA THEO LOAI THE: " << loaiThe << " ================\n";
    int count = 0;
    for (int i = 0; i < ht.capacity; ++i) {
        DocGia* current = ht.table[i];
        while (current != nullptr) {
            if (current->loaiThe == loaiThe) {
                count++;
                cout << count << ". CMND: " << current->cmnd << " | Ten: " << current->hoTen << "\n";
            }
            current = current->next;
        }
    }
    cout << "-> Tong so doc gia: " << count << "\n";
    cout << "=================================================================================\n";
}

void display(HashTable& ht) {
    cout << "\n======================== DANH SACH HASH TABLE ========================\n";
    for (int i = 0; i < ht.capacity; ++i) {
        cout << "Bucket [" << i << "]: ";
        DocGia* current = ht.table[i];
        if (current == nullptr) {
            cout << "NULL";
        }
        else {
            while (current != nullptr) {
                cout << "[CMND: " << current->cmnd << ", Ten: " << current->hoTen << "] -> ";
                current = current->next;
            }
            cout << "NULL";
        }
        cout << "\n";
    }
    cout << "======================================================================\n";
}

// Ghi file nhi phan: luu capacity + tong so doc gia + tung ban ghi DocGia
bool ghiFileNhiPhan(const HashTable& ht, const string& tenFile) {
    ofstream out(tenFile, ios::binary | ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    int totalRecords = 0;
    for (int i = 0; i < ht.capacity; ++i) {
        DocGia* current = ht.table[i];
        while (current != nullptr) {
            totalRecords++;
            current = current->next;
        }
    }

    out.write(reinterpret_cast<const char*>(&ht.capacity), sizeof(ht.capacity));
    out.write(reinterpret_cast<const char*>(&totalRecords), sizeof(totalRecords));

    for (int i = 0; i < ht.capacity; ++i) {
        DocGia* current = ht.table[i];
        while (current != nullptr) {
            ghiStringNhiPhan(out, current->cmnd);
            ghiStringNhiPhan(out, current->hoTen);
            ghiStringNhiPhan(out, current->email);
            ghiStringNhiPhan(out, current->sdt);
            ghiStringNhiPhan(out, current->loaiThe);
            current = current->next;
        }
    }

    out.close();
    return out.good();
}

// Doc file nhi phan: khoi tao lai bang bam va chen tung DocGia (giu dung bucket/hash)
bool docFileNhiPhan(HashTable& ht, const string& tenFile) {
    ifstream in(tenFile, ios::binary);
    if (!in.is_open()) {
        return false;
    }

    int savedCapacity = 0;
    int totalRecords = 0;
    if (!in.read(reinterpret_cast<char*>(&savedCapacity), sizeof(savedCapacity)) ||
        !in.read(reinterpret_cast<char*>(&totalRecords), sizeof(totalRecords)) ||
        savedCapacity <= 0 || totalRecords < 0) {
        in.close();
        return false;
    }

    giaiPhongHashTable(ht);
    khoiTaoHashTable(ht, savedCapacity);

    for (int i = 0; i < totalRecords; ++i) {
        string cmnd, hoTen, email, sdt, loaiThe;
        if (!docStringNhiPhan(in, cmnd) ||
            !docStringNhiPhan(in, hoTen) ||
            !docStringNhiPhan(in, email) ||
            !docStringNhiPhan(in, sdt) ||
            !docStringNhiPhan(in, loaiThe)) {
            giaiPhongHashTable(ht);
            khoiTaoHashTable(ht, savedCapacity);
            in.close();
            return false;
        }

        int index = hashFunction(cmnd, ht.capacity);
        DocGia* newNode = taoDocGia(cmnd, hoTen, email, sdt, loaiThe);
        newNode->next = ht.table[index];
        ht.table[index] = newNode;
    }

    in.close();
    return true;
}

// ==========================================
//          HAM MENU CHINH
// ==========================================
void runMenu(HashTable& ht) {
    int choice;
    const string defaultFile = "docgia.bin";

    do {
        cout << "\n==================== MENU QUAN LY DOC GIA ====================\n";
        cout << "1. Them doc gia moi\n";
        cout << "2. Tim kiem doc gia theo CMND\n";
        cout << "3. Sua thong tin doc gia\n";
        cout << "4. Xoa doc gia\n";
        cout << "5. Thong ke theo loai the\n";
        cout << "6. Hien thi danh sach DOC GIA\n";
        cout << "7. Ghi danh sach ra file nhi phan\n";
        cout << "8. Doc danh sach tu file nhi phan\n";
        cout << "9. Thoat\n";
        cout << "===============================================================\n";
        cout << "Nhap lua chon (1-9): ";
        cin >> choice;

        switch (choice) {
        case 1: {
            string cmnd, ten, email, sdt, loaiThe;
            cout << "CMND: "; cin >> cmnd;
            cin.ignore();
            cout << "Ho ten: "; getline(cin, ten);
            cout << "Email: "; getline(cin, email);
            cout << "SDT: "; getline(cin, sdt);
            cout << "Loai the: "; getline(cin, loaiThe);
            insert(ht, cmnd, ten, email, sdt, loaiThe);
            break;
        }
        case 2: {
            string cmnd; int steps = 0;
            cout << "CMND can tim: "; cin >> cmnd;
            DocGia* found = searchByCMND(ht, cmnd, steps);
            if (found) {
                cout << "-> Tim thay: " << found->hoTen << " (So buoc: " << steps << ")\n";
            }
            else {
                cout << "-> Khong tim thay!\n";
            }
            break;
        }
        case 3: {
            string cmnd, ten, email, sdt, loaiThe;
            cout << "CMND can sua: "; cin >> cmnd;
            cin.ignore();
            cout << "Ho ten moi: "; getline(cin, ten);
            cout << "Email moi: "; getline(cin, email);
            cout << "SDT moi: "; getline(cin, sdt);
            cout << "Loai the moi: "; getline(cin, loaiThe);
            update(ht, cmnd, ten, email, sdt, loaiThe);
            break;
        }
        case 4: {
            string cmnd;
            cout << "CMND can xoa: "; cin >> cmnd;
            remove(ht, cmnd);
            break;
        }
        case 5: {
            string loaiThe;
            cout << "Loai the thong ke: "; cin.ignore(); getline(cin, loaiThe);
            thongKeTheoLoaiThe(ht, loaiThe);
            break;
        }
        case 6:
            display(ht);
            break;
        case 7: {
            string tenFile;
            cout << "Nhap ten file (Enter de dung '" << defaultFile << "'): ";
            cin.ignore();
            getline(cin, tenFile);
            if (tenFile.empty()) tenFile = defaultFile;

            if (ghiFileNhiPhan(ht, tenFile)) {
                cout << "-> Ghi file nhi phan '" << tenFile << "' thanh cong!\n";
            }
            else {
                cout << "-> Loi khi ghi file nhi phan!\n";
            }
            break;
        }
        case 8: {
            string tenFile;
            cout << "Nhap ten file (Enter de dung '" << defaultFile << "'): ";
            cin.ignore();
            getline(cin, tenFile);
            if (tenFile.empty()) tenFile = defaultFile;

            if (docFileNhiPhan(ht, tenFile)) {
                cout << "-> Doc file nhi phan '" << tenFile << "' thanh cong!\n";
            }
            else {
                cout << "-> Loi khi doc file nhi phan (file khong ton tai hoac du lieu loi)!\n";
            }
            break;
        }
        case 9:
            giaiPhongHashTable(ht);
            cout << "Thoat chuong trinh!\n";
            break;
        default:
            cout << "Lua chon khong hop le!\n";
        }
    } while (choice != 9);
}