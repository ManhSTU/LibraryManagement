#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

// Cau truc Doc gia
struct DocGia {
    string cmnd, hoTen, email, sdt, loaiThe;
    DocGia* next;
};

// Cau truc Bang bam
struct HashTable {
    int capacity;
    vector<DocGia*> table;
};

// Nguyen mau ham
int hashFunction(string cmnd, int cap);
void khoiTaoHashTable(HashTable& ht, int size);
void giaiPhongHashTable(HashTable& ht);
void insert(HashTable& ht, string cmnd, string hoTen, string email, string sdt, string loaiThe);
DocGia* searchByCMND(HashTable& ht, string cmnd, int& steps);
void update(HashTable& ht, string cmnd, string hoTen, string email, string sdt, string loaiThe);
void remove(HashTable& ht, string cmnd);
void thongKeTheoLoaiThe(HashTable& ht, string loaiThe);
void display(HashTable& ht);

// Doc / ghi file nhi phan
bool ghiFileNhiPhan(const HashTable& ht, const string& tenFile);
bool docFileNhiPhan(HashTable& ht, const string& tenFile);

void runMenu(HashTable& ht);
