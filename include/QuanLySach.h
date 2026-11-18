#pragma once
#include <iostream>
#include <windows.h>
#include <fstream>
#include <sstream>
#include <string>
#include <cctype>
#include <algorithm>
#include <vector>
using namespace std;

// ================== CAU TRUC DU LIEU ==================
struct Sach {
    string TenSach;      // ten sach
    string ISBN;         // ma ISBN - dung string de giu so 0 dau
    string TacGia;       // tac gia
    string TheLoai;      // the loai
    int NamXB;           // nam xuat ban
    int SoLuong;         // so luong
};

struct Node {
    Sach data;
    Node* left;
    Node* right;
    int h;               // chieu cao
};

typedef Node* AVLSach;

// ================== CAU TRUC CAY BST DON THUAN ==================
struct BSTNode {
    Sach data;
    BSTNode* left;
    BSTNode* right;
};

typedef BSTNode* BSTSach;

// ================== MENU ==================
void MenuQuanLySach();

// ================== TIEN ICH CAY AVL ==================
int DoCao(Node* root);
int CanBang(Node* root);
Node* taoNode(const Sach& sach);
Node* insert(Node* root, const Sach& sach);

// cac ham xoay cay
Node* xoayPhai(Node* y);
Node* xoayTrai(Node* x);

Node* nodeNhoNhat(Node* root);

// ================== YEU CAU 1 ==================
Node* Xoa(AVLSach dmsach, const string& ISBN);
Node* Sua(AVLSach dmsach, const string& ISBN);
bool Them(AVLSach dmsach,Sach& s);
bool isbnHopLe(const string& ISBN);

// ================== YEU CAU 2 ==================
Node* TimISBN(AVLSach dmsach, const string& ISBN);

// ================== YEU CAU 3 ==================
BSTNode* taoNodeBST(const Sach& sach);
BSTNode* insertBST(BSTNode* root, const Sach& sach);
void chuyenAVLSangBST(AVLSach avlRoot, BSTSach& bstRoot);
void InISBN_BST(BSTSach root);
void giaiPhongBST(BSTSach& root);

// ================== YEU CAU 4 ==================
void TimTheoTienToTen(AVLSach dmsach, const string& TienTo);

// ================== YEU CAU 5 ==================
void ghiString(ofstream& f,const string& str);
bool docString(ifstream& f, string& str);
void ghiMotSach(ofstream& f,const Sach& s);
bool docMotSach(ifstream& f, Sach& s);
void xuatFile(AVLSach dmsach, const string& tenFileASC, const string& tenFileDESC,bool tuDongGhiDe=false);
AVLSach docFile(const string& tenFile);

// ================== TIEN ICH KHAC ==================
void giaiPhong(AVLSach& root);
