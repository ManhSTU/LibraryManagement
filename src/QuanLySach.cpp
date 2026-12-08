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

    // mat can bang trai
    if (bal > 1 && sach.ISBN < root->left->data.ISBN)
        return xoayPhai(root);
    // mat can bang phai
    if (bal < -1 && sach.ISBN > root->right->data.ISBN)
        return xoayTrai(root);
    // trai - phai
    if (bal > 1 && sach.ISBN > root->left->data.ISBN) {
        root->left = xoayTrai(root->left);
        return xoayPhai(root);
    }
    // phai - trai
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
        // khong co con hoac co 1 con
        if (dmsach->left == NULL || dmsach->right == NULL) {
            Node* tmp = (dmsach->left != NULL) ? dmsach->left : dmsach->right;
            if (tmp == NULL) {          // khong co con
                delete dmsach;
                return NULL;
            }
            *dmsach = *tmp;             // co 1 con: chep noi dung con len
            delete tmp;
        }
        // co 2 con: thay bang node nho nhat ben phai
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
        cout << "nhap ISBN(Toi da 13 chu so): ";
        getline(cin, s.ISBN);
        if (!isbnHopLe(s.ISBN)) cout << "[!] ISBN ko hop le, chi duoc nhap so, toi da 13 ky tu.";
    } while (!isbnHopLe(s.ISBN));
    //kiem tra ISBN da ton tai hay chua.
    if (TimISBN(dmsach, s.ISBN) != NULL)
    {
        cout << "[!] ISBN " << s.ISBN << " da ton tai, khong nhan.";
        return false;
    }
    cout << "Ten sach: "; getline(cin, s.TenSach);
    cout << "Tac gia: "; getline(cin, s.TacGia);
    cout << "The loai: "; getline(cin, s.TheLoai);
    //neu lo nhap sai kieu du lieu cho Nam XB va So luong, dung try - catch de khong bi vang khoi chuong trinh
    string tam;
    cout << "Nam XB: "; getline(cin, tam);
    try { s.NamXB = stoi(tam); }
    catch (...) { s.NamXB = 0; }
    cout << "So luong: "; getline(cin, tam);
    try { s.SoLuong = stoi(tam); }
    catch (...) { s.SoLuong = 0; }
    //-------------------------------------------------------------------------------------------------------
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
//           YEU CAU 3: IN THEO ISBN TANG DAN (DUNG BST)
// ============================================================
BSTNode* taoNodeBST(const Sach& sach) {
    BSTNode* p = new BSTNode;
    p->data = sach;
    p->left = NULL;
    p->right = NULL;
    return p;
}

// Them node vao cay BST don thuan theo khoa ISBN (khong xoay can bang)
BSTNode* insertBST(BSTNode* root, const Sach& sach) {
    if (root == NULL) return taoNodeBST(sach);

    if (sach.ISBN < root->data.ISBN)
        root->left = insertBST(root->left, sach);
    else if (sach.ISBN > root->data.ISBN)
        root->right = insertBST(root->right, sach);
    return root;
}

// Duyet cay AVL va nap du lieu sang cay BST
void chuyenAVLSangBST(AVLSach avlRoot, BSTSach& bstRoot) {
    if (avlRoot == NULL) return;
    chuyenAVLSangBST(avlRoot->left, bstRoot);
    bstRoot = insertBST(bstRoot, avlRoot->data);
    chuyenAVLSangBST(avlRoot->right, bstRoot);
}

// Duyet trung thu tu (LNR) tren cay BST de in tang dan theo ISBN
void InISBN_BST(BSTSach root) {
    if (root == NULL) return;
    InISBN_BST(root->left);
    cout << "  " << root->data.ISBN << " | " << root->data.TenSach
        << " | " << root->data.TacGia << " | " << root->data.TheLoai
        << " | " << root->data.NamXB
        << " | SL: " << root->data.SoLuong << "\n";
    InISBN_BST(root->right);
}

// Giai phong bo nho cay BST tam sau khi dung xong
void giaiPhongBST(BSTSach& root) {
    if (root == NULL) return;
    giaiPhongBST(root->left);
    giaiPhongBST(root->right);
    delete root;
    root = NULL;
}

// ============================================================
//          YEU CAU 4: TIM THEO TIEN TO TEN SACH BANG TRIE
//  Nguoi dung nhap tien to khong dau.
//  Trie luu ten sach va thong tin sach tai nut ket thuc.
// ============================================================

// Tao mot nut Trie moi
TrieNode* taoNutTrie()
{
    TrieNode* nut = new TrieNode;

    // Khoi tao cac nhanh con rong
    for (int i = 0; i < 256; i++)
    {
        nut->con[i] = NULL;
    }

    nut->dsSach = NULL;
    return nut;
}

// Chen ten sach vao cay Trie
void chenTrie(TrieNode* goc, const Sach& sach)
{
    if (goc == NULL) return;

    TrieNode* p = goc;

    // Duyet tung ky tu trong ten sach
    for (size_t i = 0; i < sach.TenSach.size(); i++)
    {
        // Ep kieu unsigned char de tranh loi chi so am
        unsigned char kyTu = (unsigned char)tolower(
            (unsigned char)sach.TenSach[i]
        );

        // Neu nhanh chua ton tai thi tao nut moi
        if (p->con[kyTu] == NULL)
        {
            p->con[kyTu] = taoNutTrie();
        }

        p = p->con[kyTu];
    }

    // Danh dau sach ket thuc tai nut hien tai
    // Luu thong tin sach vao danh sach lien ket
    TrieSachNode* sachMoi = new TrieSachNode;
    sachMoi->data = sach;
    sachMoi->tiep = p->dsSach;
    p->dsSach = sachMoi;
}

// In cac sach ket thuc tai nut Trie hien tai
void inKetQuaTrie(TrieNode* nut)
{
    if (nut == NULL) return;

    // In cac sach co ten ket thuc tai nut nay
    TrieSachNode* p = nut->dsSach;

    while (p != NULL)
    {
        cout << "  -> " << p->data.ISBN
            << " | " << p->data.TenSach
            << " | " << p->data.TacGia
            << " | " << p->data.TheLoai << "\n";

        p = p->tiep;
    }

    // Duyet tiep cac nhanh con de tim ten dai hon
    for (int i = 0; i < 256; i++)
    {
        if (nut->con[i] != NULL)
        {
            inKetQuaTrie(nut->con[i]);
        }
    }
}

// Tim sach theo tien to bang cay Trie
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

    // Tao cay Trie tam thoi
    TrieNode* goc = taoNutTrie();

    // Dua toan bo sach tu AVL vao Trie
    // AVL van giu vai tro quan ly sach theo ISBN
    // Trie chi phuc vu tim kiem theo tien to ten sach
    // Duyet AVL de chen sach vao Trie
    napAVLTrie(dmsach, goc);

    // Di chuyen den nut tuong ung voi tien to nguoi dung nhap
    TrieNode* p = goc;

    for (size_t i = 0; i < tienTo.size(); i++)
    {
        unsigned char kyTu = (unsigned char)tolower(
            (unsigned char)tienTo[i]
        );

        if (p->con[kyTu] == NULL)
        {
            cout << "  Khong tim thay sach co tien to nay.\n";
            giaiPhongTrie(goc);
            return;
        }

        p = p->con[kyTu];
    }

    // Neu da den duoc nut tien to, in cac sach trong nhanh con
    inKetQuaTrie(p);

    // Giai phong cay Trie tam sau khi tim kiem
    giaiPhongTrie(goc);
}

// Giai phong danh sach sach tai nut Trie
void giaiPhongDanhSachTrie(TrieSachNode*& dsSach)
{
    while (dsSach != NULL)
    {
        TrieSachNode* p = dsSach;
        dsSach = dsSach->tiep;
        delete p;
    }
}
// Nap toan bo sach tu cay AVL vao Trie
void napAVLTrie(AVLSach root, TrieNode* goc)
{
    if (root == NULL)
        return;

    napAVLTrie(root->left, goc);
    chenTrie(goc, root->data);
    napAVLTrie(root->right, goc);
}

// Giai phong toan bo cay Trie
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
//       YEU CAU MO RONG: GOI Y SACH CUNG THE LOAI BANG DO THI
//  Moi dinh dai dien cho mot dau sach.
//  Hai dinh co cung the loai se duoc noi voi nhau.
// ============================================================

// Khoi tao do thi voi so luong dinh cho truoc
void khoiTaoDoThi(DoThiSach& doThi, int soLuong)
{
    doThi.soDinh = soLuong;

    if (soLuong <= 0)
    {
        doThi.dsDinh = NULL;
        return;
    }

    doThi.dsDinh = new DinhDoThi[soLuong];

    // Khoi tao danh sach ke rong cho tung dinh
    for (int i = 0; i < soLuong; i++)
    {
        doThi.dsDinh[i].dsKe = NULL;
    }
}

// Dem so luong sach trong cay AVL
void demSach(AVLSach root, int& dem)
{
    if (root == NULL) return;

    demSach(root->left, dem);
    dem++;
    demSach(root->right, dem);
}

// Nap thong tin sach tu AVL vao mang dinh cua do thi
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

// Them mot canh vo huong giua hai dinh
void themCanh(DoThiSach& doThi, int dinh1, int dinh2)
{
    if (dinh1 < 0 || dinh2 < 0 ||
        dinh1 >= doThi.soDinh || dinh2 >= doThi.soDinh ||
        dinh1 == dinh2)
    {
        return;
    }

    // Tao nut ke cho dinh thu nhat
    NutKe* nut1 = new NutKe;
    nut1->dinhKe = dinh2;
    nut1->tiep = doThi.dsDinh[dinh1].dsKe;
    doThi.dsDinh[dinh1].dsKe = nut1;

    // Tao nut ke cho dinh thu hai
    NutKe* nut2 = new NutKe;
    nut2->dinhKe = dinh1;
    nut2->tiep = doThi.dsDinh[dinh2].dsKe;
    doThi.dsDinh[dinh2].dsKe = nut2;
}

// Xay dung do thi tu danh muc sach trong AVL
void xayDungDoThi(AVLSach dmsach, DoThiSach& doThi)
{
    int soLuong = 0;

    // Dem tong so sach truoc khi cap phat mang dinh
    demSach(dmsach, soLuong);

    khoiTaoDoThi(doThi, soLuong);

    if (soLuong == 0) return;

    // Dua thong tin sach vao cac dinh
    int viTri = 0;
    napSachVaoDoThi(dmsach, doThi, viTri);

    // Noi cac sach co cung the loai
    // Moi cap sach chi tao mot canh vo huong
    for (int i = 0; i < doThi.soDinh; i++)
    {
        for (int j = i + 1; j < doThi.soDinh; j++)
        {
            if (doThi.dsDinh[i].data.TheLoai ==
                doThi.dsDinh[j].data.TheLoai)
            {
                themCanh(doThi, i, j);
            }
        }
    }
}

// Duyet do thi theo chieu rong de goi y sach
void BFS_GoiYSach(DoThiSach& doThi, const string& theLoai)
{
    if (doThi.soDinh == 0 || doThi.dsDinh == NULL)
    {
        cout << "  Danh muc sach dang rong.\n";
        return;
    }

    // Mang danh dau cac dinh da duoc tham
    bool* daTham = new bool[doThi.soDinh];

    // Hang doi dung mang dong
    int* hangDoi = new int[doThi.soDinh];

    for (int i = 0; i < doThi.soDinh; i++)
    {
        daTham[i] = false;
    }

    bool timThay = false;

    cout << "\n  --- KET QUA GOI Y SACH (BFS) ---\n";

    // Tim cac dinh co the loai trung voi yeu cau
    for (int i = 0; i < doThi.soDinh; i++)
    {
        if (doThi.dsDinh[i].data.TheLoai == theLoai &&
            !daTham[i])
        {
            // Bat dau BFS tu dinh sach cung the loai
            int dau = 0;
            int cuoi = 0;

            hangDoi[cuoi++] = i;
            daTham[i] = true;

            while (dau < cuoi)
            {
                int dinhHienTai = hangDoi[dau++];

                Sach s = doThi.dsDinh[dinhHienTai].data;

                cout << "  -> " << s.ISBN
                    << " | " << s.TenSach
                    << " | " << s.TacGia
                    << " | " << s.TheLoai << "\n";

                timThay = true;

                // Duyet cac dinh ke voi dinh hien tai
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
        cout << "  Khong tim thay sach thuoc the loai \""
            << theLoai << "\".\n";
    }

    delete[] daTham;
    delete[] hangDoi;
}

// Ham de quy ho tro duyet DFS
void DFS_DeQuy(DoThiSach& doThi, int dinh,
    bool* daTham, bool& timThay)
{
    daTham[dinh] = true;

    Sach s = doThi.dsDinh[dinh].data;

    cout << "  -> " << s.ISBN
        << " | " << s.TenSach
        << " | " << s.TacGia
        << " | " << s.TheLoai << "\n";

    timThay = true;

    // Duyet cac dinh ke chua duoc tham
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

// Duyet do thi theo chieu sau de goi y sach
void DFS_GoiYSach(DoThiSach& doThi, const string& theLoai)
{
    if (doThi.soDinh == 0 || doThi.dsDinh == NULL)
    {
        cout << "  Danh muc sach dang rong.\n";
        return;
    }

    // Mang danh dau cac dinh da duoc tham
    bool* daTham = new bool[doThi.soDinh];

    for (int i = 0; i < doThi.soDinh; i++)
    {
        daTham[i] = false;
    }

    bool timThay = false;

    cout << "\n  --- KET QUA GOI Y SACH (DFS) ---\n";

    // Tim cac dinh co the loai trung voi yeu cau
    for (int i = 0; i < doThi.soDinh; i++)
    {
        if (doThi.dsDinh[i].data.TheLoai == theLoai &&
            !daTham[i])
        {
            DFS_DeQuy(doThi, i, daTham, timThay);
        }
    }

    if (!timThay)
    {
        cout << "  Khong tim thay sach thuoc the loai \""
            << theLoai << "\".\n";
    }

    delete[] daTham;
}

// Giai phong danh sach ke cua mot dinh
void giaiPhongDanhSachKe(NutKe*& dsKe)
{
    while (dsKe != NULL)
    {
        NutKe* p = dsKe;
        dsKe = dsKe->tiep;
        delete p;
    }
}

// Giai phong toan bo do thi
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

// Menu goi y sach cung the loai
void MenuGoiYSach(AVLSach dmsach)
{
    if (dmsach == NULL)
    {
        cout << "  Danh muc sach dang rong.\n";
        return;
    }

    string theLoai;
    int chon;

    cout << "\n========== GOI Y SACH CUNG THE LOAI ==========\n";
    cout << "  Nhap day du ten the loai sach (khong dau): ";
    getline(cin, theLoai);

    if (theLoai.empty())
    {
        cout << "  [!] The loai khong duoc de trong.\n";
        return;
    }

    cout << "\n  1. Duyet theo chieu rong (BFS)\n";
    cout << "  2. Duyet theo chieu sau (DFS)\n";
    cout << "  Chon cach duyet: ";
    cin >> chon;
    cin.ignore();

    // Tao do thi tam thoi tu danh muc sach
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

    // Giai phong do thi sau khi goi y
    giaiPhongDoThi(doThi);
}


// ============================================================
//                 YEU CAU 5: GHI / DOC FILE
// ============================================================
void ghiString(ofstream& f, const string& str)
{
    size_t len = str.size();
    f.write(reinterpret_cast<char*>(&len), sizeof(len));
    if (len > 0)f.write(str.c_str(), len);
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

    if (!f.read(reinterpret_cast<char*>(&s.NamXB), sizeof(s.NamXB)))
        return false;

    if (!f.read(reinterpret_cast<char*>(&s.SoLuong), sizeof(s.SoLuong)))
        return false;

    return true;
}
//ham chuyen sang vector de co the xu ly tot hon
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
//ham xu ly va ghi file nhi phan
static void luuFileNhiPhan(AVLSach dmsach, const string& tenFile, bool tangDan, bool tuDongGhiDe)
{
    vector<Sach> dsMoi;
    caySangVector(dmsach, dsMoi);
    if (tuDongGhiDe)
    {
        if (tangDan)sort(dsMoi.begin(), dsMoi.end(), soSanhASC);
        else sort(dsMoi.begin(), dsMoi.end(), soSanhDESC);
        ofstream fOut(tenFile.c_str(), ios::out | ios::binary);
        if (!fOut)
        {
            cout << "[!] khong ghi duoc " << tenFile << endl;
            return;
        }
        for (size_t i = 0;i < dsMoi.size();++i)
            ghiMotSach(fOut, dsMoi[i]);
        fOut.close();
        cout << "[OK] Da tu dong luu " << dsMoi.size() << " dau sach ra " << tenFile << "\n";
        return;
    }
    vector<Sach> dsCu;
    ifstream fIn(tenFile.c_str(), ios::in | ios::binary);
    if (fIn)
    {
        Sach tmp;
        while (docMotSach(fIn, tmp))
        {
            dsCu.push_back(tmp);
        }
        fIn.close();
    }
    //dem so luong sach trung ISBN voi file cu
    int demTrung = 0;
    for (size_t i = 0;i < dsMoi.size();++i)
    {
        for (size_t j = 0;j < dsCu.size();++j)
            if (dsMoi[i].ISBN == dsCu[j].ISBN)
            {
                demTrung++;
                break;
            }
    }
    bool choPhepGhiDe = false;
    if (demTrung > 0)
    {
        cout << "File " << tenFile << " da co " << demTrung << " sach trung ISBN.\n";
        cout << "Co ghi de du lieu cu khong?(y/n): ";
        string traloi;
        getline(cin, traloi);
        if (!traloi.empty() && (traloi[0] == 'y' || traloi[0] == 'Y'))
            choPhepGhiDe = true;
    }
    //gop du lieu cu va moi theo lua chon ghi de
    for (size_t i = 0;i < dsMoi.size();++i)
    {
        bool timThay = false;
        for (size_t j = 0;j < dsCu.size();++j)
        {
            if (dsMoi[i].ISBN == dsCu[j].ISBN)
            {
                timThay = true;
                if (choPhepGhiDe)
                {
                    dsCu[j] = dsMoi[i];//ghi de
                }
                break;
            }
        }
        if (!timThay)
        {
            dsCu.push_back(dsMoi[i]);
        }
    }
    //sap xep lai dung thu tu tang hoac giam truoc khi ghi
    if (tangDan)sort(dsCu.begin(), dsCu.end(), soSanhASC);
    else sort(dsCu.begin(), dsCu.end(), soSanhDESC);
    ofstream fOut(tenFile.c_str(), ios::out | ios::binary);
    if (!fOut)
    {
        cout << "[!] khong ghi duoc!\n";
        return;
    }
    for (size_t i = 0;i < dsCu.size();++i)
    {

        ghiMotSach(fOut, dsCu[i]);
    }
    fOut.close();
    cout << "[OK] Da luu " << dsCu.size() << " dau sach ra " << tenFile << endl;
} 
void xuatFile(AVLSach dmsach, const string& tenFileASC, const string& tenFileDESC,bool tuDongGhiDe)
{
    luuFileNhiPhan(dmsach, tenFileASC, true,tuDongGhiDe);
    luuFileNhiPhan(dmsach, tenFileDESC, false,tuDongGhiDe);
}
AVLSach docFile(const string& tenFile)
{
    ifstream f(tenFile.c_str(), ios::in | ios::binary);
    if (!f)
    {
        cout << "[!] khong thay file " << tenFile << endl;
        return NULL;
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
    cout << "[OK] Da nap " << dem << " dau sach tu file " << tenFile << endl;
    return root;
}

void giaiPhong(AVLSach& root) {
    if (root == NULL) return;
    giaiPhong(root->left);
    giaiPhong(root->right);
    delete root;
    root = NULL;
}

//================================================================================
//                    SAO LUU THEO NGAY(CAN CHAY CHONG TRINH)
// ===============================================================================
// Sao luu file du lieu theo ngay
void saoLuuTheoNgay(const string& tenFile)
{
    // Kiem tra file du lieu goc co ton tai khong
    DWORD trangThai = GetFileAttributesA(tenFile.c_str());

    if (trangThai == INVALID_FILE_ATTRIBUTES)
        return;

    // Tao thu muc Backup neu chua co
    CreateDirectoryA("Backup", NULL);

    // Lay ngay hien tai
    time_t bayGio = time(NULL);
    tm ngay;
    localtime_s(&ngay, &bayGio);

    // Tao ten file backup theo ngay
    char tenBackup[100];

    sprintf_s(tenBackup, sizeof(tenBackup),
        "Backup\\dmSach_%04d-%02d-%02d.bin",
        ngay.tm_year + 1900,
        ngay.tm_mon + 1,
        ngay.tm_mday);

    // Neu backup hom nay da ton tai thi khong tao lai
    if (GetFileAttributesA(tenBackup) != INVALID_FILE_ATTRIBUTES)
        return;

    // Sao chep file du lieu
    if (CopyFileA(tenFile.c_str(), tenBackup, TRUE))
        cout << "[+] Da tao ban sao luu: " << tenBackup << "\n";
    else
        cout << "[!] Khong the tao ban sao luu.\n";
}


// ============================================================
//                     MENU QUAN LY SACH
// ============================================================
void MenuQuanLySach() {
    AVLSach dmsach = NULL;
    int chon;

    // Tu dong nap du lieu cu khi vao menu quan ly sach
    ifstream kiemTra("dmSachisbnASC.bin", ios::in | ios::binary);

    if (kiemTra.good())
    {
        kiemTra.close();

        // Sao luu du lieu cu truoc khi nap vao chuong trinh
        saoLuuTheoNgay("dmSachisbnASC.bin");

        dmsach = docFile("dmSachisbnASC.bin");
    }
    else
    {
        kiemTra.close();
        cout << "[!] Chua co file du lieu, bat dau voi danh muc rong.\n";
    }

    do {
        system("cls");
        cout << "\n========== QUAN LY SACH (CAY AVL) ==========\n";
        cout << " 1. Them sach\n";
        cout << " 2. Xoa sach theo ISBN\n";
        cout << " 3. Sua sach theo ISBN\n";
        cout << " 4. Tim sach theo ISBN\n";
        cout << " 5. In danh muc (theo ISBN tang dan)\n";
        cout << " 6. Tim theo tien to ten sach\n";
        cout << " 7. Xuat danh muc ra file (tang & giam dan)\n";
        cout << " 8. Nhap danh muc tu file\n";
        cout << "9. Goi y sach cung the loai.\n";
        cout << " 0. Thoat\n";
        cout << "--------------------------------------------\n";
        cout << " Chon: ";
        cin >> chon;
        cin.ignore();                    // bo '\n' con sot lai

        switch (chon) {
        case 0:
            xuatFile(dmsach, "dmSachisbnASC.bin", "dmSachisbnDESC.bin",true);
            giaiPhong(dmsach);
            cout << "\n Ket Thuc chuong trinh.\n";
            break;
        case 1: {
            Sach s;
            if (Them(dmsach, s))
            {
                dmsach = insert(dmsach, s);
                cout << "[OK] Da them sach.\n";

                // Tu dong luu sau khi them sach
                xuatFile(dmsach, "dmSachisbnASC.bin", "dmSachisbnDESC.bin", true);
            }
            break;
        }
        case 2: {
            string isbn;
            cout << "  Nhap ISBN can xoa: "; getline(cin, isbn);

            if (TimISBN(dmsach, isbn) != NULL) {
                dmsach = Xoa(dmsach, isbn);
                cout << "  [OK] Da xoa sach.\n";

                // Tu dong luu sau khi xoa sach
                xuatFile(dmsach, "dmSachisbnASC.bin", "dmSachisbnDESC.bin", true);
            }
            else {
                cout << "  [!] Khong tim thay sach co ISBN " << isbn << "\n";
            }
            break;
        }
        case 3: {
            string isbn;
            cout << "  Nhap ISBN can sua: "; getline(cin, isbn);

            // Kiem tra sach ton tai truoc khi sua
            if (TimISBN(dmsach, isbn) != NULL)
            {
                dmsach = Sua(dmsach, isbn);

                // Tu dong luu sau khi sua sach
                xuatFile(dmsach, "dmSachisbnASC.bin", "dmSachisbnDESC.bin", true);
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
                cout << "  " << p->data.ISBN << " | " << p->data.TenSach
                    << " | " << p->data.TacGia << " | " << p->data.TheLoai
                    << " | " << p->data.NamXB << " | SL: " << p->data.SoLuong << "\n";
            }
            break;
        }
        case 5:
            if (dmsach == NULL) {
                cout << "  Danh muc dang rong.\n";
            }
            else {
                BSTSach cayBST = NULL;
                chuyenAVLSangBST(dmsach, cayBST); // Nap du lieu tu AVL sang BST
                cout << "  --- DANH MUC SACH (SAP XEP THEO ISBN - BST) ---\n";
                InISBN_BST(cayBST);               // In tang dan tu cay BST
                giaiPhongBST(cayBST);             // Don dep bo nho cay BST
            }
            break;
        case 6: {
            string tienTo;

            cout << "  Nhap tien to ten sach (khong dau): ";
            getline(cin, tienTo);

            cout << "  --- KET QUA TIM ---\n";
            TimTheoTienToTrie(dmsach, tienTo);
            break;
        }
        case 7: {
            string fA, fD;
            cout << "  Ten file tang dan [Enter = dmSachisbnASC.bin]: "; getline(cin, fA);
            if (fA.empty()) fA = "dmSachisbnASC.bin";
            cout << "  Ten file giam dan [Enter = dmSachisbnDESC.bin]: "; getline(cin, fD);
            if (fD.empty()) fD = "dmSachisbnDESC.bin";
            xuatFile(dmsach, fA, fD);
            break;
        }
        case 8: {
            string tenFile;
            cout << "  Nhap ten file can nap: ";
            getline(cin, tenFile);

            // Kiem tra file truoc khi nap
            ifstream kiemTraNhap(tenFile.c_str(), ios::in | ios::binary);

            if (!kiemTraNhap.good())
            {
                cout << "[!] Khong the mo file " << tenFile << ".\n";
                kiemTraNhap.close();
                break;
            }

            kiemTraNhap.close();

            // Nap du lieu vao cay moi
            AVLSach sachMoi = docFile(tenFile);

            // Thay the danh muc cu bang danh muc moi
            giaiPhong(dmsach);
            dmsach = sachMoi;

            // Tu dong luu danh muc sau khi nap
            xuatFile(dmsach, "dmSachisbnASC.bin", "dmSachisbnDESC.bin", true);

            break;
        }
        case 9:
            MenuGoiYSach(dmsach);
            break;
        default:
            cout << "  [!] Lua chon khong hop le, chon lai.\n";
        }

        if (chon != 0) system("pause");
    } while (chon != 0);
}
