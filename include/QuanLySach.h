#pragma once
#include <iostream>
#include <windows.h>
#include <fstream>
#include <sstream>
#include <string>
#include <cctype>
#include <algorithm>
#include <vector>
#include <ctime>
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

// ================== CAU TRUC CAY TRIE ==================
struct TrieSachNode {
    Sach data;
    TrieSachNode* tiep;
};

struct TrieNode {
    TrieNode* con[256];  // moi vi tri ung voi mot ky tu trong ten sach
    TrieSachNode* dsSach;
};

// ================== CAU TRUC DO THI DANH SACH KE ==================
struct NutKe {
    int dinhKe;          // vi tri dinh sach co cung the loai
    NutKe* tiep;         // nut ke tiep trong danh sach ke
};

struct DinhDoThi {
    Sach data;           // thong tin sach tai dinh hien tai
    NutKe* dsKe;         // danh sach cac dinh sach cung the loai
};

struct DoThiSach {
    DinhDoThi* dsDinh;   // mang cac dinh cua do thi
    int soDinh;          // tong so dinh trong do thi
};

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

// ================== YEU CAU 4: TIM THEO TIEN TO TEN SACH BANG TRIE ==================
TrieNode* taoNutTrie();
void chenTrie(TrieNode* goc, const Sach& sach);
void inKetQuaTrie(TrieNode* nut);
void TimTheoTienToTrie(AVLSach dmsach, const string& tienTo);
void giaiPhongDanhSachTrie(TrieSachNode*& dsSach);
void napAVLTrie(AVLSach root, TrieNode* goc);
void giaiPhongTrie(TrieNode* goc);

// ================== YEU CAU 5: GOI Y SACH CUNG THE LOAI BANG DO THI ==================
void khoiTaoDoThi(DoThiSach& doThi, int soLuong);
void demSach(AVLSach root, int& dem);
void napSachVaoDoThi(AVLSach root, DoThiSach& doThi, int& viTri);
void themCanh(DoThiSach& doThi, int dinh1, int dinh2);
void xayDungDoThi(AVLSach dmsach, DoThiSach& doThi);
void BFS_GoiYSach(DoThiSach& doThi, const string& theLoai);
void DFS_DeQuy(DoThiSach& doThi, int dinh, bool* daTham, bool& timThay);
void DFS_GoiYSach(DoThiSach& doThi, const string& theLoai);
void giaiPhongDanhSachKe(NutKe*& dsKe);
void giaiPhongDoThi(DoThiSach& doThi);
void MenuGoiYSach(AVLSach dmsach);

// ================== YEU CAU 6 ==================
void ghiString(ofstream& f,const string& str);
bool docString(ifstream& f, string& str);
void ghiMotSach(ofstream& f,const Sach& s);
bool docMotSach(ifstream& f, Sach& s);
void xuatFile(AVLSach dmsach, const string& tenFileASC, const string& tenFileDESC,bool tuDongGhiDe=false);
AVLSach docFile(const string& tenFile);

// ================== TIEN ICH KHAC ==================
void giaiPhong(AVLSach& root);
void saoLuuTheoNgay(const string& tenFile);
