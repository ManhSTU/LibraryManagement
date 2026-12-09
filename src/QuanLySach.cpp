#include "QuanLySach.h"

// ============================================================
//                      TIEN ICH CAY AVL
// ============================================================
int DoCao(Node* root) {
    return root ? root->h : 0;
}

int CanBang(Node* root) {
    return root ? DoCao(root->left) - DoCao(root->right) : 0;
}

Node* taoNode(const Sach& sach) {
    Node* p = new Node;
    p->data = sach;
    p->left = NULL;
    p->right = NULL;
    p->h = 1;
    return p;
}

Node* xoayPhai(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->h = 1 + max(DoCao(y->left), DoCao(y->right));
    x->h = 1 + max(DoCao(x->left), DoCao(x->right));
    return x;
}

Node* xoayTrai(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->h = 1 + max(DoCao(x->left), DoCao(x->right));
    y->h = 1 + max(DoCao(y->left), DoCao(y->right));
    return y;
}

Node* nodeNhoNhat(Node* root) {
    Node* p = root;
    while (p != NULL && p->left != NULL) p = p->left;
    return p;
}

// ============================================================
//                   YEU CAU 1: THEM SACH
// ============================================================
Node* insert(Node* root, const Sach& sach) {
    if (root == NULL) return taoNode(sach);

    if (sach.ISBN < root->data.ISBN)
        root->left = insert(root->left, sach);
    else if (sach.ISBN > root->data.ISBN)
        root->right = insert(root->right, sach);
    else {
        return root;
    }

    root->h = 1 + max(DoCao(root->left), DoCao(root->right));
    int bal = CanBang(root);

    if (bal > 1 && sach.ISBN < root->left->data.ISBN)
        return xoayPhai(root);
    if (bal < -1 && sach.ISBN > root->right->data.ISBN)
        return xoayTrai(root);
    if (bal > 1 && sach.ISBN > root->left->data.ISBN) {
        root->left = xoayTrai(root->left);
        return xoayPhai(root);
    }
    if (bal < -1 && sach.ISBN < root->right->data.ISBN) {
        root->right = xoayPhai(root->right);
        return xoayTrai(root);
    }
    return root;
}

// ============================================================
//                   YEU CAU 1: XOA SACH
// ============================================================
Node* Xoa(AVLSach dmsach, const string& ISBN) {
    if (dmsach == NULL) return NULL;

    if (ISBN < dmsach->data.ISBN)
        dmsach->left = Xoa(dmsach->left, ISBN);
    else if (ISBN > dmsach->data.ISBN)
        dmsach->right = Xoa(dmsach->right, ISBN);
    else {
        if (dmsach->left == NULL || dmsach->right == NULL) {
            Node* tmp = (dmsach->left != NULL) ? dmsach->left : dmsach->right;
            if (tmp == NULL) {
                delete dmsach;
                return NULL;
            }
            *dmsach = *tmp;
            delete tmp;
        }
        else {
            Node* tmp = nodeNhoNhat(dmsach->right);
            dmsach->data = tmp->data;
            dmsach->right = Xoa(dmsach->right, tmp->data.ISBN);
        }
    }

    dmsach->h = 1 + max(DoCao(dmsach->left), DoCao(dmsach->right));
    int bal = CanBang(dmsach);

    if (bal > 1 && CanBang(dmsach->left) >= 0)
        return xoayPhai(dmsach);
    if (bal > 1 && CanBang(dmsach->left) < 0) {
        dmsach->left = xoayTrai(dmsach->left);
        return xoayPhai(dmsach);
    }
    if (bal < -1 && CanBang(dmsach->right) <= 0)
        return xoayTrai(dmsach);
    if (bal < -1 && CanBang(dmsach->right) > 0) {
        dmsach->right = xoayPhai(dmsach->right);
        return xoayTrai(dmsach);
    }
    return dmsach;
}

// ============================================================
//                   YEU CAU 1: SUA SACH
// ============================================================
Node* Sua(AVLSach dmsach, const string& ISBN) {
    Node* p = TimISBN(dmsach, ISBN);
    if (p == NULL) {
        cout << "  [!] Khong tim thay sach co ISBN " << ISBN << "\n";
        return dmsach;
    }

    cout << "  --- Thong tin hien tai ---\n";
    cout << "  ISBN     : " << p->data.ISBN << "\n";
    cout << "  Ten sach : " << p->data.TenSach << "\n";
    cout << "  Tac gia  : " << p->data.TacGia << "\n";
    cout << "  The loai : " << p->data.TheLoai << "\n";
    cout << "  Nam XB   : " << p->data.NamXB << "\n";
    cout << "  So luong : " << p->data.SoLuong << "\n";

    cout << "\n  --- Nhap moi (Enter de giu nguyen) ---\n";
    string tam;

    cout << "  Ten sach : "; getline(cin, tam);
    if (!tam.empty()) p->data.TenSach = tam;

    cout << "  Tac gia  : "; getline(cin, tam);
    if (!tam.empty()) p->data.TacGia = tam;

    cout << "  The loai : "; getline(cin, tam);
    if (!tam.empty()) p->data.TheLoai = tam;

    cout << "  Nam XB   : "; getline(cin, tam);
    if (!tam.empty()) { try { p->data.NamXB = stoi(tam); } catch (...) {} }

    cout << "  So luong : "; getline(cin, tam);
    if (!tam.empty()) { try { p->data.SoLuong = stoi(tam); } catch (...) {} }

    cout << "  [OK] Da cap nhat sach ISBN " << p->data.ISBN << "\n";
    return dmsach;
}

// ============================================================
//                   NHAP SACH MOI
// ============================================================
bool isbnHopLe(const string& ISBN) {
    if (ISBN.empty() || ISBN.size() > 13) return false;
    for (size_t i = 0; i < ISBN.size(); i++)
        if (!isdigit((unsigned char)ISBN[i])) return false;
    return true;
}

bool Them(AVLSach dmsach, Sach& s)
{
    do {
        cout << "  Nhap ISBN (Toi da 13 chu so): ";
        getline(cin, s.ISBN);
        if (!isbnHopLe(s.ISBN)) cout << "  [!] ISBN khong hop le, chi duoc nhap so, toi da 13 ky tu.\n";
    } while (!isbnHopLe(s.ISBN));

    if (TimISBN(dmsach, s.ISBN) != NULL)
    {
        cout << "  [!] ISBN " << s.ISBN << " da ton tai, khong nhan.\n";
        return false;
    }
    cout << "  Ten sach : "; getline(cin, s.TenSach);
    cout << "  Tac gia  : "; getline(cin, s.TacGia);
    cout << "  The loai : "; getline(cin, s.TheLoai);

    string tam;
    cout << "  Nam XB   : "; getline(cin, tam);
    try { s.NamXB = stoi(tam); }
    catch (...) { s.NamXB = 0; }
    cout << "  So luong : "; getline(cin, tam);
    try { s.SoLuong = stoi(tam); }
    catch (...) { s.SoLuong = 0; }
    return true;
}

// ============================================================
//                 YEU CAU 2: TIM THEO ISBN
// ============================================================
Node* TimISBN(AVLSach dmsach, const string& ISBN) {
    if (dmsach == NULL) return NULL;
    if (ISBN == dmsach->data.ISBN) return dmsach;
    if (ISBN < dmsach->data.ISBN)  return TimISBN(dmsach->left, ISBN);
    return TimISBN(dmsach->right, ISBN);
}

// ============================================================
//           YEU CAU 3: IN THEO ISBN TANG DAN
// ============================================================
BSTNode* taoNodeBST(const Sach& sach) {
    BSTNode* p = new BSTNode;
    p->data = sach;
    p->left = NULL;
    p->right = NULL;
    return p;
}

BSTNode* insertBST(BSTNode* root, const Sach& sach) {
    if (root == NULL) return taoNodeBST(sach);

    if (sach.ISBN < root->data.ISBN)
        root->left = insertBST(root->left, sach);
    else if (sach.ISBN > root->data.ISBN)
        root->right = insertBST(root->right, sach);
    return root;
}

void chuyenAVLSangBST(AVLSach avlRoot, BSTSach& bstRoot) {
    if (avlRoot == NULL) return;
    chuyenAVLSangBST(avlRoot->left, bstRoot);
    bstRoot = insertBST(bstRoot, avlRoot->data);
    chuyenAVLSangBST(avlRoot->right, bstRoot);
}

void InISBN_BST(BSTSach root) {
    if (root == NULL) return;
    InISBN_BST(root->left);
    cout << "  " << left << setw(15) << root->data.ISBN
        << setw(28) << root->data.TenSach
        << setw(20) << root->data.TacGia
        << setw(16) << root->data.TheLoai
        << setw(8) << root->data.NamXB
        << setw(6) << root->data.SoLuong << "\n";
    InISBN_BST(root->right);
}

void giaiPhongBST(BSTSach& root) {
    if (root == NULL) return;
    giaiPhongBST(root->left);
    giaiPhongBST(root->right);
    delete root;
    root = NULL;
}

// ============================================================
//          YEU CAU 4: TIM THEO TIEN TO TEN SACH
// ============================================================
TrieNode* taoNutTrie()
{
    TrieNode* nut = new TrieNode;
    for (int i = 0; i < 256; i++)
    {
        nut->con[i] = NULL;
    }
    nut->dsSach = NULL;
    return nut;
}

void chenTrie(TrieNode* goc, const Sach& sach)
{
    if (goc == NULL) return;
    TrieNode* p = goc;

    for (size_t i = 0; i < sach.TenSach.size(); i++)
    {
        unsigned char kyTu = (unsigned char)tolower((unsigned char)sach.TenSach[i]);
        if (p->con[kyTu] == NULL)
        {
            p->con[kyTu] = taoNutTrie();
        }
        p = p->con[kyTu];
    }

    TrieSachNode* sachMoi = new TrieSachNode;
    sachMoi->data = sach;
    sachMoi->tiep = p->dsSach;
    p->dsSach = sachMoi;
}

void inKetQuaTrie(TrieNode* nut)
{
    if (nut == NULL) return;

    TrieSachNode* p = nut->dsSach;
    while (p != NULL)
    {
        cout << "  " << left << setw(15) << p->data.ISBN
            << setw(28) << p->data.TenSach
            << setw(20) << p->data.TacGia
            << setw(16) << p->data.TheLoai
            << setw(6) << p->data.SoLuong << "\n";
        p = p->tiep;
    }

    for (int i = 0; i < 256; i++)
    {
        if (nut->con[i] != NULL)
        {
            inKetQuaTrie(nut->con[i]);
        }
    }
}

void TimTheoTienToTrie(AVLSach dmsach, const string& tienTo)
{
    if (dmsach == NULL)
    {
        cout << "  Danh muc sach dang rong.\n";
        return;
    }

    if (tienTo.empty())
    {
        cout << "  [!] Vui long nhap tien to can tim.\n";
        return;
    }

    TrieNode* goc = taoNutTrie();
    napAVLTrie(dmsach, goc);

    TrieNode* p = goc;
    for (size_t i = 0; i < tienTo.size(); i++)
    {
        unsigned char kyTu = (unsigned char)tolower((unsigned char)tienTo[i]);
        if (p->con[kyTu] == NULL)
        {
            cout << "  Khong tim thay sach co tien to nay.\n";
            giaiPhongTrie(goc);
            return;
        }
        p = p->con[kyTu];
    }

    cout << "  " << left << setw(15) << "ISBN"
        << setw(28) << "Ten sach"
        << setw(20) << "Tac gia"
        << setw(16) << "The loai"
        << setw(6) << "SL" << "\n";
    cout << "  " << string(85, '-') << "\n";
    inKetQuaTrie(p);
    giaiPhongTrie(goc);
}

void giaiPhongDanhSachTrie(TrieSachNode*& dsSach)
{
    while (dsSach != NULL)
    {
        TrieSachNode* p = dsSach;
        dsSach = dsSach->tiep;
        delete p;
    }
}

void napAVLTrie(AVLSach root, TrieNode* goc)
{
    if (root == NULL) return;
    napAVLTrie(root->left, goc);
    chenTrie(goc, root->data);
    napAVLTrie(root->right, goc);
}

void giaiPhongTrie(TrieNode* goc)
{
    if (goc == NULL) return;
    for (int i = 0; i < 256; i++)
    {
        if (goc->con[i] != NULL)
        {
            giaiPhongTrie(goc->con[i]);
        }
    }
    giaiPhongDanhSachTrie(goc->dsSach);
    delete goc;
}

// ============================================================
//       YEU CAU MO RONG: GOI Y SACH CUNG THE LOAI
// ============================================================
void khoiTaoDoThi(DoThiSach& doThi, int soLuong)
{
    doThi.soDinh = soLuong;
    if (soLuong <= 0)
    {
        doThi.dsDinh = NULL;
        return;
    }
    doThi.dsDinh = new DinhDoThi[soLuong];
    for (int i = 0; i < soLuong; i++)
    {
        doThi.dsDinh[i].dsKe = NULL;
    }
}

void demSach(AVLSach root, int& dem)
{
    if (root == NULL) return;
    demSach(root->left, dem);
    dem++;
    demSach(root->right, dem);
}

void napSachVaoDoThi(AVLSach root, DoThiSach& doThi, int& viTri)
{
    if (root == NULL) return;
    napSachVaoDoThi(root->left, doThi, viTri);
    if (viTri < doThi.soDinh)
    {
        doThi.dsDinh[viTri].data = root->data;
        viTri++;
    }
    napSachVaoDoThi(root->right, doThi, viTri);
}

void themCanh(DoThiSach& doThi, int dinh1, int dinh2)
{
    if (dinh1 < 0 || dinh2 < 0 ||
        dinh1 >= doThi.soDinh || dinh2 >= doThi.soDinh ||
        dinh1 == dinh2)
    {
        return;
    }

    NutKe* nut1 = new NutKe;
    nut1->dinhKe = dinh2;
    nut1->tiep = doThi.dsDinh[dinh1].dsKe;
    doThi.dsDinh[dinh1].dsKe = nut1;

    NutKe* nut2 = new NutKe;
    nut2->dinhKe = dinh1;
    nut2->tiep = doThi.dsDinh[dinh2].dsKe;
    doThi.dsDinh[dinh2].dsKe = nut2;
}

void xayDungDoThi(AVLSach dmsach, DoThiSach& doThi)
{
    int soLuong = 0;
    demSach(dmsach, soLuong);
    khoiTaoDoThi(doThi, soLuong);
    if (soLuong == 0) return;

    int viTri = 0;
    napSachVaoDoThi(dmsach, doThi, viTri);

    for (int i = 0; i < doThi.soDinh; i++)
    {
        for (int j = i + 1; j < doThi.soDinh; j++)
        {
            if (doThi.dsDinh[i].data.TheLoai == doThi.dsDinh[j].data.TheLoai)
            {
                themCanh(doThi, i, j);
            }
        }
    }
}

void BFS_GoiYSach(DoThiSach& doThi, const string& theLoai)
{
    if (doThi.soDinh == 0 || doThi.dsDinh == NULL)
    {
        cout << "  Danh muc sach dang rong.\n";
        return;
    }

    bool* daTham = new bool[doThi.soDinh];
    int* hangDoi = new int[doThi.soDinh];
    for (int i = 0; i < doThi.soDinh; i++) daTham[i] = false;

    bool timThay = false;
    cout << "\n  --- KET QUA GOI Y SACH (TIM KIEM THEO CHIEU RONG) ---\n";
    cout << "  " << left << setw(15) << "ISBN"
        << setw(28) << "Ten sach"
        << setw(20) << "Tac gia"
        << setw(16) << "The loai" << "\n";
    cout << "  " << string(79, '-') << "\n";

    for (int i = 0; i < doThi.soDinh; i++)
    {
        if (doThi.dsDinh[i].data.TheLoai == theLoai && !daTham[i])
        {
            int dau = 0, cuoi = 0;
            hangDoi[cuoi++] = i;
            daTham[i] = true;

            while (dau < cuoi)
            {
                int dinhHienTai = hangDoi[dau++];
                Sach s = doThi.dsDinh[dinhHienTai].data;
                cout << "  " << left << setw(15) << s.ISBN
                    << setw(28) << s.TenSach
                    << setw(20) << s.TacGia
                    << setw(16) << s.TheLoai << "\n";
                timThay = true;

                NutKe* p = doThi.dsDinh[dinhHienTai].dsKe;
                while (p != NULL)
                {
                    int dinhKe = p->dinhKe;
                    if (!daTham[dinhKe])
                    {
                        daTham[dinhKe] = true;
                        hangDoi[cuoi++] = dinhKe;
                    }
                    p = p->tiep;
                }
            }
        }
    }

    if (!timThay)
    {
        cout << "  Khong tim thay sach thuoc the loai \"" << theLoai << "\".\n";
    }

    delete[] daTham;
    delete[] hangDoi;
}

void DFS_DeQuy(DoThiSach& doThi, int dinh, bool* daTham, bool& timThay)
{
    daTham[dinh] = true;
    Sach s = doThi.dsDinh[dinh].data;
    cout << "  " << left << setw(15) << s.ISBN
        << setw(28) << s.TenSach
        << setw(20) << s.TacGia
        << setw(16) << s.TheLoai << "\n";
    timThay = true;

    NutKe* p = doThi.dsDinh[dinh].dsKe;
    while (p != NULL)
    {
        int dinhKe = p->dinhKe;
        if (!daTham[dinhKe])
        {
            DFS_DeQuy(doThi, dinhKe, daTham, timThay);
        }
        p = p->tiep;
    }
}

void DFS_GoiYSach(DoThiSach& doThi, const string& theLoai)
{
    if (doThi.soDinh == 0 || doThi.dsDinh == NULL)
    {
        cout << "  Danh muc sach dang rong.\n";
        return;
    }

    bool* daTham = new bool[doThi.soDinh];
    for (int i = 0; i < doThi.soDinh; i++) daTham[i] = false;

    bool timThay = false;
    cout << "\n  --- KET QUA GOI Y SACH (TIM KIEM THEO CHIEU SAU) ---\n";
    cout << "  " << left << setw(15) << "ISBN"
        << setw(28) << "Ten sach"
        << setw(20) << "Tac gia"
        << setw(16) << "The loai" << "\n";
    cout << "  " << string(79, '-') << "\n";

    for (int i = 0; i < doThi.soDinh; i++)
    {
        if (doThi.dsDinh[i].data.TheLoai == theLoai && !daTham[i])
        {
            DFS_DeQuy(doThi, i, daTham, timThay);
        }
    }

    if (!timThay)
    {
        cout << "  Khong tim thay sach thuoc the loai \"" << theLoai << "\".\n";
    }

    delete[] daTham;
}

void giaiPhongDanhSachKe(NutKe*& dsKe)
{
    while (dsKe != NULL)
    {
        NutKe* p = dsKe;
        dsKe = dsKe->tiep;
        delete p;
    }
}

void giaiPhongDoThi(DoThiSach& doThi)
{
    if (doThi.dsDinh != NULL)
    {
        for (int i = 0; i < doThi.soDinh; i++)
        {
            giaiPhongDanhSachKe(doThi.dsDinh[i].dsKe);
        }
        delete[] doThi.dsDinh;
    }
    doThi.dsDinh = NULL;
    doThi.soDinh = 0;
}

void MenuGoiYSach(AVLSach dmsach)
{
    if (dmsach == NULL)
    {
        cout << "  Danh muc sach dang rong.\n";
        return;
    }

    string theLoai;
    int chon;

    cout << "\n  --- GOI Y SACH CUNG THE LOAI ---\n";
    cout << "  Nhap day du ten the loai sach (khong dau): ";
    getline(cin, theLoai);

    if (theLoai.empty())
    {
        cout << "  [!] The loai khong duoc de trong.\n";
        return;
    }

    cout << "  1. Goi y theo chieu rong\n";
    cout << "  2. Goi y theo chieu sau\n";
    cout << "  Chon cach duyet: ";
    cin >> chon;
    cin.ignore();

    DoThiSach doThi;
    doThi.dsDinh = NULL;
    doThi.soDinh = 0;

    xayDungDoThi(dmsach, doThi);

    switch (chon)
    {
    case 1:
        BFS_GoiYSach(doThi, theLoai);
        break;
    case 2:
        DFS_GoiYSach(doThi, theLoai);
        break;
    default:
        cout << "  [!] Lua chon khong hop le.\n";
        break;
    }

    giaiPhongDoThi(doThi);
}

// ============================================================
//                 YEU CAU 6: GHI / DOC FILE
// ============================================================
void ghiString(ofstream& f, const string& str)
{
    size_t len = str.size();
    f.write(reinterpret_cast<char*>(&len), sizeof(len));
    if (len > 0) f.write(str.c_str(), len);
}

bool docString(ifstream& f, string& str)
{
    size_t len = 0;
    if (!f.read(reinterpret_cast<char*>(&len), sizeof(len))) return false;
    str.resize(len);
    if (len > 0) {
        if (!f.read(&str[0], len)) return false;
    }
    return true;
}

void ghiMotSach(ofstream& f, const Sach& s)
{
    ghiString(f, s.ISBN);
    ghiString(f, s.TenSach);
    ghiString(f, s.TacGia);
    ghiString(f, s.TheLoai);
    f.write(reinterpret_cast<const char*>(&s.NamXB), sizeof(s.NamXB));
    f.write(reinterpret_cast<const char*>(&s.SoLuong), sizeof(s.SoLuong));
}

bool docMotSach(ifstream& f, Sach& s)
{
    if (!docString(f, s.ISBN)) return false;
    if (!docString(f, s.TenSach)) return false;
    if (!docString(f, s.TacGia)) return false;
    if (!docString(f, s.TheLoai)) return false;
    if (!f.read(reinterpret_cast<char*>(&s.NamXB), sizeof(s.NamXB))) return false;
    if (!f.read(reinterpret_cast<char*>(&s.SoLuong), sizeof(s.SoLuong))) return false;
    return true;
}

static void caySangVector(AVLSach root, vector<Sach>& ds)
{
    if (root == NULL) return;
    caySangVector(root->left, ds);
    ds.push_back(root->data);
    caySangVector(root->right, ds);
}

static bool soSanhASC(const Sach& a, const Sach& b)
{
    return a.ISBN < b.ISBN;
}

static bool soSanhDESC(const Sach& a, const Sach& b)
{
    return a.ISBN > b.ISBN;
}

static void luuFileNhiPhan(AVLSach dmsach, const string& tenFile, bool tangDan, bool tuDongGhiDe)
{
    khoiTaoThuMucHeThong();
    string duongDan = chuanHoaDuongDan(tenFile, tuDongGhiDe ? DIR_MAC_DINH : DIR_CHUYEN_BIET);

    vector<Sach> dsMoi;
    caySangVector(dmsach, dsMoi);
    if (tuDongGhiDe)
    {
        if (tangDan) sort(dsMoi.begin(), dsMoi.end(), soSanhASC);
        else sort(dsMoi.begin(), dsMoi.end(), soSanhDESC);
        ofstream fOut(duongDan.c_str(), ios::out | ios::binary);
        if (!fOut)
        {
            cout << "[!] Khong ghi duoc " << duongDan << endl;
            return;
        }
        for (size_t i = 0; i < dsMoi.size(); ++i)
            ghiMotSach(fOut, dsMoi[i]);
        fOut.close();
        cout << "[OK] Da tu dong luu " << dsMoi.size() << " dau sach ra " << duongDan << "\n";
        return;
    }

    vector<Sach> dsCu;
    ifstream fIn(duongDan.c_str(), ios::in | ios::binary);
    if (fIn)
    {
        Sach tmp;
        while (docMotSach(fIn, tmp))
        {
            dsCu.push_back(tmp);
        }
        fIn.close();
    }

    int demTrung = 0;
    for (size_t i = 0; i < dsMoi.size(); ++i)
    {
        for (size_t j = 0; j < dsCu.size(); ++j)
            if (dsMoi[i].ISBN == dsCu[j].ISBN)
            {
                demTrung++;
                break;
            }
    }
    bool choPhepGhiDe = false;
    if (demTrung > 0)
    {
        cout << "File " << duongDan << " da co " << demTrung << " sach trung ISBN.\n";
        cout << "Co ghi de du lieu cu khong? (y/n): ";
        string traloi;
        getline(cin, traloi);
        if (!traloi.empty() && (traloi[0] == 'y' || traloi[0] == 'Y'))
            choPhepGhiDe = true;
    }

    for (size_t i = 0; i < dsMoi.size(); ++i)
    {
        bool timThay = false;
        for (size_t j = 0; j < dsCu.size(); ++j)
        {
            if (dsMoi[i].ISBN == dsCu[j].ISBN)
            {
                timThay = true;
                if (choPhepGhiDe)
                {
                    dsCu[j] = dsMoi[i];
                }
                break;
            }
        }
        if (!timThay)
        {
            dsCu.push_back(dsMoi[i]);
        }
    }

    if (tangDan) sort(dsCu.begin(), dsCu.end(), soSanhASC);
    else sort(dsCu.begin(), dsCu.end(), soSanhDESC);
    ofstream fOut(duongDan.c_str(), ios::out | ios::binary);
    if (!fOut)
    {
        cout << "[!] Khong ghi duoc " << duongDan << "!\n";
        return;
    }
    for (size_t i = 0; i < dsCu.size(); ++i)
    {
        ghiMotSach(fOut, dsCu[i]);
    }
    fOut.close();
    cout << "[OK] Da luu " << dsCu.size() << " dau sach ra " << duongDan << endl;
}

void xuatFile(AVLSach dmsach, const string& tenFileASC, const string& tenFileDESC, bool tuDongGhiDe)
{
    luuFileNhiPhan(dmsach, tenFileASC, true, tuDongGhiDe);
    luuFileNhiPhan(dmsach, tenFileDESC, false, tuDongGhiDe);
}

AVLSach docFile(const string& tenFile)
{
    string duongDan = tenFile;
    ifstream f(duongDan.c_str(), ios::in | ios::binary);
    if (!f)
    {
        // Thu tim trong FileChuyenBiet neu nguoi dung chi nhap ten file
        string duongDanCB = chuanHoaDuongDan(tenFile, DIR_CHUYEN_BIET);
        f.open(duongDanCB.c_str(), ios::in | ios::binary);
        if (!f)
        {
            cout << "[!] Khong thay file " << tenFile << endl;
            return NULL;
        }
        duongDan = duongDanCB;
    }
    AVLSach root = NULL;
    Sach s;
    int dem = 0;
    while (docMotSach(f, s))
    {
        if (!isbnHopLe(s.ISBN)) continue;
        if (TimISBN(root, s.ISBN) == NULL)
        {
            root = insert(root, s);
            dem++;
        }
    }
    f.close();
    cout << "[OK] Da nap " << dem << " dau sach tu file " << duongDan << endl;
    return root;
}

void xuatDanhMucSachTXT(AVLSach dmsach, const string& tenFileTXT)
{
    khoiTaoThuMucHeThong();
    string duongDan = chuanHoaDuongDan(tenFileTXT, DIR_CHUYEN_BIET);

    vector<Sach> ds;
    caySangVector(dmsach, ds);
    sort(ds.begin(), ds.end(), soSanhASC);

    ofstream fOut(duongDan.c_str(), ios::out | ios::trunc);
    if (!fOut)
    {
        cout << "  [!] Khong ghi duoc file van ban " << duongDan << "\n";
        return;
    }

    for (size_t i = 0; i < ds.size(); i++)
    {
        fOut << ds[i].ISBN << "|"
            << ds[i].TenSach << "|"
            << ds[i].TacGia << "|"
            << ds[i].TheLoai << "|"
            << ds[i].NamXB << "|"
            << ds[i].SoLuong << "\n";
    }
    fOut.close();
    cout << "  [OK] Da xuat " << ds.size() << " dau sach ra file van ban " << duongDan << "\n";
}

void nhapDanhMucSachTXT(AVLSach& dmsach, const string& tenFileTXT)
{
    string duongDan = tenFileTXT;
    ifstream fIn(duongDan.c_str());
    if (!fIn)
    {
        string duongDanCB = chuanHoaDuongDan(tenFileTXT, DIR_CHUYEN_BIET);
        fIn.open(duongDanCB.c_str());
        if (!fIn)
        {
            cout << "  [!] Khong the mo file van ban " << tenFileTXT << "\n";
            return;
        }
        duongDan = duongDanCB;
    }

    string dong;
    int dem = 0;
    while (getline(fIn, dong))
    {
        if (dong.empty() || dong[0] == '#') continue;
        stringstream ss(dong);
        Sach s;
        string strNam, strSL;
        if (getline(ss, s.ISBN, '|') &&
            getline(ss, s.TenSach, '|') &&
            getline(ss, s.TacGia, '|') &&
            getline(ss, s.TheLoai, '|') &&
            getline(ss, strNam, '|') &&
            getline(ss, strSL))
        {
            if (!isbnHopLe(s.ISBN)) continue;
            try { s.NamXB = stoi(strNam); } catch (...) { s.NamXB = 0; }
            try { s.SoLuong = stoi(strSL); } catch (...) { s.SoLuong = 0; }

            if (TimISBN(dmsach, s.ISBN) == NULL)
            {
                dmsach = insert(dmsach, s);
                dem++;
            }
        }
    }
    fIn.close();
    cout << "  [OK] Da nhap them " << dem << " dau sach tu file van ban " << duongDan << "\n";
}

void giaiPhong(AVLSach& root) {
    if (root == NULL) return;
    giaiPhong(root->left);
    giaiPhong(root->right);
    delete root;
    root = NULL;
}

void saoLuuTheoNgay(const string& tenFile)
{
    string duongDan = chuanHoaDuongDan(tenFile, DIR_MAC_DINH);
    saoLuuMotFileTheoNgay(duongDan);
}

void saoLuuTatCaFileSachTheoNgay()
{
    saoLuuMotFileTheoNgay(FILE_SACH_ASC_MAC_DINH);
    saoLuuMotFileTheoNgay(FILE_SACH_DESC_MAC_DINH);
}

AVLSach tuDongKhoiDongDuLieuSach()
{
    khoiTaoThuMucHeThong();
    ifstream kiemTraSach(FILE_SACH_ASC_MAC_DINH.c_str(), ios::in | ios::binary);
    if (kiemTraSach.good()) {
        kiemTraSach.close();
        return docFile(FILE_SACH_ASC_MAC_DINH);
    }
    kiemTraSach.close();
    cout << "[!] Chua co file " << FILE_SACH_ASC_MAC_DINH << ", bat dau voi danh muc sach rong.\n";
    return NULL;
}

// ============================================================
//            MENU PHAN QUYEN QUAN LY SACH (KHONG CLEAR)
// ============================================================
void MenuQuanLySach(AVLSach& dmsach, int quyen) {
    datMauTheoQuyen(quyen);
    int chon;

    // Quyen DOC GIA chi duoc tra cuu, xem danh muc va nhan goi y sach
    if (quyen == QUYEN_DOC_GIA) {
        do {
            cout << "\n+====================================================+\n";
            cout << "|            TRA CUU DANH MUC SACH THU VIEN          |\n";
            cout << "+====================================================+\n";
            cout << "|  1. Tim sach theo ma ISBN                          |\n";
            cout << "|  2. Xem danh muc sach (sap xep theo ISBN)          |\n";
            cout << "|  3. Tim sach theo tien to ten sach                 |\n";
            cout << "|  4. Goi y sach cung the loai                       |\n";
            cout << "|  0. Quay lai menu chinh                            |\n";
            cout << "+====================================================+\n";
            cout << " Chon chuc nang: ";
            cin >> chon;
            cin.ignore();

            switch (chon) {
            case 0:
                break;
            case 1: {
                string isbn;
                cout << "  Nhap ISBN can tim: "; getline(cin, isbn);
                Node* p = TimISBN(dmsach, isbn);
                if (p == NULL) {
                    cout << "  [!] Khong tim thay sach co ISBN " << isbn << "\n";
                }
                else {
                    cout << "  " << left << setw(15) << p->data.ISBN
                        << setw(28) << p->data.TenSach
                        << setw(20) << p->data.TacGia
                        << setw(16) << p->data.TheLoai
                        << setw(8) << p->data.NamXB
                        << setw(6) << p->data.SoLuong << "\n";
                }
                break;
            }
            case 2:
                if (dmsach == NULL) {
                    cout << "  Danh muc dang rong.\n";
                }
                else {
                    BSTSach cayBST = NULL;
                    chuyenAVLSangBST(dmsach, cayBST);
                    cout << "\n  --- DANH MUC SACH THU VIEN ---\n";
                    cout << "  " << left << setw(15) << "ISBN"
                        << setw(28) << "Ten sach"
                        << setw(20) << "Tac gia"
                        << setw(16) << "The loai"
                        << setw(8) << "Nam XB"
                        << setw(6) << "SL" << "\n";
                    cout << "  " << string(93, '-') << "\n";
                    InISBN_BST(cayBST);
                    giaiPhongBST(cayBST);
                }
                break;
            case 3: {
                string tienTo;
                cout << "  Nhap tien to ten sach (khong dau): ";
                getline(cin, tienTo);
                cout << "\n  --- KET QUA TIM KIEM ---\n";
                TimTheoTienToTrie(dmsach, tienTo);
                break;
            }
            case 4:
                MenuGoiYSach(dmsach);
                break;
            default:
                cout << "  [!] Lua chon khong hop le, chon lai.\n";
            }
        } while (chon != 0);
        return;
    }

    // Quyen ADMIN va THU THU
    do {
        cout << "\n+====================================================+\n";
        cout << "|                   QUAN LY SACH                     |\n";
        cout << "+====================================================+\n";
        cout << "|  1. Them sach moi                                  |\n";
        if (quyen == QUYEN_ADMIN) {
            cout << "|  2. Xoa sach theo ISBN (Chi Admin)                 |\n";
        }
        cout << "|  3. Sua thong tin sach theo ISBN                   |\n";
        cout << "|  4. Tim sach theo ma ISBN                          |\n";
        cout << "|  5. In danh muc sach (sap xep theo ISBN)           |\n";
        cout << "|  6. Tim sach theo tien to ten sach                 |\n";
        cout << "|  7. Goi y sach cung the loai                       |\n";
        cout << "|  8. Xuat danh muc sach ra file van ban (.txt)      |\n";
        cout << "|  9. Nhap danh muc sach tu file van ban (.txt)      |\n";
        if (quyen == QUYEN_ADMIN) {
            cout << "| 10. Xuat file nhi phan thu cong (Chi Admin)        |\n";
            cout << "| 11. Nhap file nhi phan thu cong (Chi Admin)        |\n";
        }
        cout << "|  0. Quay lai menu chinh                            |\n";
        cout << "+====================================================+\n";
        cout << " Chon chuc nang: ";
        cin >> chon;
        cin.ignore();

        switch (chon) {
        case 0:
            xuatFile(dmsach, FILE_SACH_ASC_MAC_DINH, FILE_SACH_DESC_MAC_DINH, true);
            break;
        case 1: {
            Sach s;
            if (Them(dmsach, s))
            {
                dmsach = insert(dmsach, s);
                cout << "  [OK] Da them sach.\n";
                xuatFile(dmsach, FILE_SACH_ASC_MAC_DINH, FILE_SACH_DESC_MAC_DINH, true);
            }
            break;
        }
        case 2: {
            if (quyen != QUYEN_ADMIN) {
                cout << "  [TU CHOI] Chi Admin moi co quyen xoa sach!\n";
                break;
            }
            string isbn;
            cout << "  Nhap ISBN can xoa: "; getline(cin, isbn);
            if (TimISBN(dmsach, isbn) != NULL) {
                dmsach = Xoa(dmsach, isbn);
                cout << "  [OK] Da xoa sach.\n";
                xuatFile(dmsach, FILE_SACH_ASC_MAC_DINH, FILE_SACH_DESC_MAC_DINH, true);
            }
            else {
                cout << "  [!] Khong tim thay sach co ISBN " << isbn << "\n";
            }
            break;
        }
        case 3: {
            string isbn;
            cout << "  Nhap ISBN can sua: "; getline(cin, isbn);
            if (TimISBN(dmsach, isbn) != NULL)
            {
                dmsach = Sua(dmsach, isbn);
                xuatFile(dmsach, FILE_SACH_ASC_MAC_DINH, FILE_SACH_DESC_MAC_DINH, true);
            }
            else
            {
                dmsach = Sua(dmsach, isbn);
            }
            break;
        }
        case 4: {
            string isbn;
            cout << "  Nhap ISBN can tim: "; getline(cin, isbn);
            Node* p = TimISBN(dmsach, isbn);
            if (p == NULL) {
                cout << "  [!] Khong tim thay sach co ISBN " << isbn << "\n";
            }
            else {
                cout << "  " << left << setw(15) << p->data.ISBN
                    << setw(28) << p->data.TenSach
                    << setw(20) << p->data.TacGia
                    << setw(16) << p->data.TheLoai
                    << setw(8) << p->data.NamXB
                    << setw(6) << p->data.SoLuong << "\n";
            }
            break;
        }
        case 5:
            if (dmsach == NULL) {
                cout << "  Danh muc dang rong.\n";
            }
            else {
                BSTSach cayBST = NULL;
                chuyenAVLSangBST(dmsach, cayBST);
                cout << "\n  --- DANH MUC SACH THU VIEN ---\n";
                cout << "  " << left << setw(15) << "ISBN"
                    << setw(28) << "Ten sach"
                    << setw(20) << "Tac gia"
                    << setw(16) << "The loai"
                    << setw(8) << "Nam XB"
                    << setw(6) << "SL" << "\n";
                cout << "  " << string(93, '-') << "\n";
                InISBN_BST(cayBST);
                giaiPhongBST(cayBST);
            }
            break;
        case 6: {
            string tienTo;
            cout << "  Nhap tien to ten sach (khong dau): ";
            getline(cin, tienTo);
            cout << "\n  --- KET QUA TIM KIEM ---\n";
            TimTheoTienToTrie(dmsach, tienTo);
            break;
        }
        case 7:
            MenuGoiYSach(dmsach);
            break;
        case 8: {
            string tenFile;
            cout << "  Ten file van ban (luu trong FileChuyenBiet) [Enter = DanhMucSach.txt]: ";
            getline(cin, tenFile);
            if (tenFile.empty()) tenFile = "DanhMucSach.txt";
            xuatDanhMucSachTXT(dmsach, tenFile);
            break;
        }
        case 9: {
            string tenFile;
            cout << "  Ten file van ban can nhap [Enter = DanhMucSach.txt]: ";
            getline(cin, tenFile);
            if (tenFile.empty()) tenFile = "DanhMucSach.txt";
            nhapDanhMucSachTXT(dmsach, tenFile);
            xuatFile(dmsach, FILE_SACH_ASC_MAC_DINH, FILE_SACH_DESC_MAC_DINH, true);
            break;
        }
        case 10: {
            if (quyen != QUYEN_ADMIN) {
                cout << "  [TU CHOI] Chuc nang nay chi danh cho Admin!\n";
                break;
            }
            string fA, fD;
            cout << "  Ten file tang dan (luu trong FileChuyenBiet) [Enter = dmSachisbnASC_xuat.bin]: "; getline(cin, fA);
            if (fA.empty()) fA = "dmSachisbnASC_xuat.bin";
            cout << "  Ten file giam dan (luu trong FileChuyenBiet) [Enter = dmSachisbnDESC_xuat.bin]: "; getline(cin, fD);
            if (fD.empty()) fD = "dmSachisbnDESC_xuat.bin";
            xuatFile(dmsach, chuanHoaDuongDan(fA, DIR_CHUYEN_BIET), chuanHoaDuongDan(fD, DIR_CHUYEN_BIET), false);
            break;
        }
        case 11: {
            if (quyen != QUYEN_ADMIN) {
                cout << "  [TU CHOI] Chuc nang nay chi danh cho Admin!\n";
                break;
            }
            string tenFile;
            cout << "  Nhap ten file can nap (tim trong FileChuyenBiet): ";
            getline(cin, tenFile);
            string duongDan = chuanHoaDuongDan(tenFile, DIR_CHUYEN_BIET);
            ifstream kiemTraNhap(duongDan.c_str(), ios::in | ios::binary);
            if (!kiemTraNhap.good())
            {
                cout << "  [!] Khong the mo file " << duongDan << ".\n";
                kiemTraNhap.close();
                break;
            }
            kiemTraNhap.close();
            AVLSach sachMoi = docFile(duongDan);
            giaiPhong(dmsach);
            dmsach = sachMoi;
            xuatFile(dmsach, FILE_SACH_ASC_MAC_DINH, FILE_SACH_DESC_MAC_DINH, true);
            break;
        }
        default:
            cout << "  [!] Lua chon khong hop le, chon lai.\n";
        }
    } while (chon != 0);
}
