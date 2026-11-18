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
//          YEU CAU 4: TIM THEO TIEN TO TEN SACH
//  So sanh KHONG phan biet hoa thuong. Nguoi dung nhap khong dau
//  (vd: "lap trinh" khop "Lap trinh C++").
// ============================================================
static string chuanHoa(const string& s) {
    string kq;
    bool truocLaKhoang = true;
    for (size_t i = 0; i < s.size(); i++) {
        unsigned char c = (unsigned char)s[i];
        if (c == ' ') {
            if (!truocLaKhoang) kq += ' ';
            truocLaKhoang = true;
        }
        else {
            kq += (char)tolower(c);
            truocLaKhoang = false;
        }
    }
    while (!kq.empty() && kq[kq.size() - 1] == ' ') kq.erase(kq.size() - 1);
    return kq;
}

void TimTheoTienToTen(AVLSach dmsach, const string& TienTo) {
    if (dmsach == NULL) return;

    TimTheoTienToTen(dmsach->left, TienTo);

    string ten = chuanHoa(dmsach->data.TenSach);
    string pref = chuanHoa(TienTo);
    if (!pref.empty() && ten.compare(0, pref.size(), pref) == 0) {
        cout << "  -> " << dmsach->data.ISBN << " | " << dmsach->data.TenSach
            << " | " << dmsach->data.TacGia << "\n";
    }

    TimTheoTienToTen(dmsach->right, TienTo);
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
    if (!docString(f, s.TheLoai)) return false;
    if (!docString(f, s.TacGia)) return false;
    if (!f.read(reinterpret_cast<char*>(&s.NamXB), sizeof(s.NamXB)))return false;
    if (!f.read(reinterpret_cast<char*>(&s.SoLuong), sizeof(s.SoLuong)))return false;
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
    ifstream fIn(tenFile.c_str(), ios::in || ios::binary);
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
    ifstream f(tenFile.c_str(), ios::in || ios::binary);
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

// ============================================================
//                     MENU QUAN LY SACH
//  Moi bien deu khai bao TRONG ham nay -> main() sach tuyet doi.
// ============================================================
void MenuQuanLySach() {
    AVLSach dmsach = NULL;
    int chon;

    // nap du lieu cu neu co
    ifstream kiemTra("dmSachisbnASC.bin",ios::in||ios::binary);
    if (kiemTra.good()) {
        kiemTra.close();
        dmsach = docFile("dmSachisbnASC.bin");
    }
    else {
        kiemTra.close();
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
            }
            break;
        }
        case 2: {
            string isbn;
            cout << "  Nhap ISBN can xoa: "; getline(cin, isbn);
            if (TimISBN(dmsach, isbn) != NULL) {
                dmsach = Xoa(dmsach, isbn);
                cout << "  [OK] Da xoa sach.\n";
            }
            else {
                cout << "  [!] Khong tim thay sach co ISBN " << isbn << "\n";
            }
            break;
        }
        case 3: {
            string isbn;
            cout << "  Nhap ISBN can sua: "; getline(cin, isbn);
            dmsach = Sua(dmsach, isbn);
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
            string pref;
            cout << "  Nhap tien to ten sach (khong dau): "; getline(cin, pref);
            cout << "  --- KET QUA TIM ---\n";
            TimTheoTienToTen(dmsach, pref);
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
            cout << "  Nhap ten file can nap: "; getline(cin, tenFile);
            giaiPhong(dmsach);
            dmsach = docFile(tenFile);
            break;
        }
        default:
            cout << "  [!] Lua chon khong hop le, chon lai.\n";
        }

        if (chon != 0) system("pause");
    } while (chon != 0);
}
