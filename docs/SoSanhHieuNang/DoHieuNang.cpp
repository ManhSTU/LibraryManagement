#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <random>
#include <algorithm>
#include <cstdio>

using namespace std;
using namespace std::chrono;

// ============================================================================
// PHAN 1: SO SANH CAY AVL VS CAY BST (CUNG THAO TAC: TIM SACH THEO MA ISBN)
// Kich ban: Du lieu ISBN nhap tang dan (truong hop BST suy bien, AVL can bang)
// ============================================================================
struct Sach {
    string isbn;
    string tenSach;
};

// --- 1A. Cay BST thuong ---
struct BSTNode {
    Sach data;
    BSTNode* left;
    BSTNode* right;
    BSTNode(const Sach& s) : data(s), left(nullptr), right(nullptr) {}
};

class BSTTree {
private:
    BSTNode* root;

    // Chen khong de quy de tranh tran ngan xep (Stack Overflow) khi N lon va cay suy bien
    void insertIterative(const Sach& s) {
        BSTNode* newNode = new BSTNode(s);
        if (!root) {
            root = newNode;
            return;
        }
        BSTNode* curr = root;
        BSTNode* parent = nullptr;
        while (curr) {
            parent = curr;
            if (s.isbn < curr->data.isbn) curr = curr->left;
            else if (s.isbn > curr->data.isbn) curr = curr->right;
            else {
                delete newNode;
                return;
            }
        }
        if (s.isbn < parent->data.isbn) parent->left = newNode;
        else parent->right = newNode;
    }

    void destroy(BSTNode* node) {
        // Giai phong theo vong lap tranh de quy sau
        while (node) {
            if (node->left) {
                BSTNode* l = node->left;
                node->left = l->right;
                l->right = node;
                node = l;
            } else {
                BSTNode* r = node->right;
                delete node;
                node = r;
            }
        }
    }

public:
    BSTTree() : root(nullptr) {}
    ~BSTTree() { destroy(root); }

    void insert(const Sach& s) { insertIterative(s); }

    bool searchByISBN(const string& isbn) const {
        BSTNode* curr = root;
        while (curr) {
            if (isbn == curr->data.isbn) return true;
            if (isbn < curr->data.isbn) curr = curr->left;
            else curr = curr->right;
        }
        return false;
    }
};

// --- 1B. Cay AVL tu can bang ---
struct AVLNode {
    Sach data;
    AVLNode* left;
    AVLNode* right;
    int height;
    AVLNode(const Sach& s) : data(s), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
    AVLNode* root;

    int getHeight(AVLNode* n) const { return n ? n->height : 0; }
    int getBalance(AVLNode* n) const { return n ? getHeight(n->left) - getHeight(n->right) : 0; }

    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        return x;
    }

    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        return y;
    }

    AVLNode* insertRec(AVLNode* node, const Sach& s) {
        if (!node) return new AVLNode(s);
        if (s.isbn < node->data.isbn) node->left = insertRec(node->left, s);
        else if (s.isbn > node->data.isbn) node->right = insertRec(node->right, s);
        else return node;

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);

        if (balance > 1 && s.isbn < node->left->data.isbn) return rightRotate(node);
        if (balance < -1 && s.isbn > node->right->data.isbn) return leftRotate(node);
        if (balance > 1 && s.isbn > node->left->data.isbn) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && s.isbn < node->right->data.isbn) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }

    void destroy(AVLNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    AVLTree() : root(nullptr) {}
    ~AVLTree() { destroy(root); }

    void insert(const Sach& s) { root = insertRec(root, s); }

    bool searchByISBN(const string& isbn) const {
        AVLNode* curr = root;
        while (curr) {
            if (isbn == curr->data.isbn) return true;
            if (isbn < curr->data.isbn) curr = curr->left;
            else curr = curr->right;
        }
        return false;
    }
};

// ============================================================================
// PHAN 2: HASH TABLE (SEPARATE CHAINING) VS TIM TUAN TU (TIM DOC GIA THEO CMND)
// ============================================================================
struct DocGia {
    string cmnd;
    string hoTen;
};

struct HashNode {
    DocGia data;
    HashNode* next;
    HashNode(const DocGia& dg) : data(dg), next(nullptr) {}
};

class HashTableDocGia {
private:
    vector<HashNode*> buckets;
    size_t tableSize;

    size_t hashFunc(const string& key) const {
        size_t hashVal = 5381;
        for (char c : key) {
            hashVal = ((hashVal << 5) + hashVal) + static_cast<unsigned char>(c);
        }
        return hashVal % tableSize;
    }

public:
    HashTableDocGia(size_t size = 100003) : tableSize(size) {
        buckets.resize(tableSize, nullptr);
    }

    ~HashTableDocGia() {
        for (size_t i = 0; i < tableSize; ++i) {
            HashNode* curr = buckets[i];
            while (curr) {
                HashNode* tmp = curr;
                curr = curr->next;
                delete tmp;
            }
        }
    }

    void insert(const DocGia& dg) {
        size_t idx = hashFunc(dg.cmnd);
        HashNode* newNode = new HashNode(dg);
        newNode->next = buckets[idx];
        buckets[idx] = newNode;
    }

    bool searchByCMND(const string& cmnd) const {
        size_t idx = hashFunc(cmnd);
        HashNode* curr = buckets[idx];
        while (curr) {
            if (curr->data.cmnd == cmnd) return true;
            curr = curr->next;
        }
        return false;
    }
};

// Tim tuan tu tren danh sach doc gia (cung bai toan tim theo CMND)
bool linearSearchCMND(const vector<DocGia>& dsDocGia, const string& cmnd) {
    for (size_t i = 0; i < dsDocGia.size(); ++i) {
        if (dsDocGia[i].cmnd == cmnd) return true;
    }
    return false;
}

// ============================================================================
// PHAN 3: CAY TRIE (FROM SCRATCH) VS TIM THUONG (GOI Y SACH THEO TIEN TO TEN)
// ============================================================================
struct TrieNode {
    TrieNode* children[37]; // 26 chu cai a-z, 10 chu so 0-9, 1 dau cach
    bool isEndOfTitle;
    vector<int> bookIndices;

    TrieNode() : isEndOfTitle(false) {
        for (int i = 0; i < 37; ++i) children[i] = nullptr;
    }
};

class BookTrie {
private:
    TrieNode* root;

    int charToIndex(char c) const {
        if (c >= 'a' && c <= 'z') return c - 'a';
        if (c >= 'A' && c <= 'Z') return c - 'A';
        if (c >= '0' && c <= '9') return 26 + (c - '0');
        if (c == ' ') return 36;
        return -1;
    }

    void destroy(TrieNode* node) {
        if (!node) return;
        for (int i = 0; i < 37; ++i) destroy(node->children[i]);
        delete node;
    }

public:
    BookTrie() { root = new TrieNode(); }
    ~BookTrie() { destroy(root); }

    void insert(const string& title, int bookIdx) {
        TrieNode* curr = root;
        for (char c : title) {
            int idx = charToIndex(c);
            if (idx == -1) continue;
            if (!curr->children[idx]) curr->children[idx] = new TrieNode();
            curr = curr->children[idx];
            if (curr->bookIndices.size() < 10) { // Luu toi da 10 goi y dau tien
                curr->bookIndices.push_back(bookIdx);
            }
        }
        curr->isEndOfTitle = true;
    }

    int searchPrefixCount(const string& prefix) const {
        TrieNode* curr = root;
        for (char c : prefix) {
            int idx = charToIndex(c);
            if (idx == -1) continue;
            if (!curr->children[idx]) return 0;
            curr = curr->children[idx];
        }
        return static_cast<int>(curr->bookIndices.size());
    }
};

// Tim thuong: duyet qua danh sach ten sach va so khop tien to
int normalPrefixSearchCount(const vector<string>& titles, const string& prefix) {
    int count = 0;
    size_t pLen = prefix.size();
    for (size_t i = 0; i < titles.size(); ++i) {
        if (titles[i].size() >= pLen && titles[i].compare(0, pLen, prefix) == 0) {
            count++;
            if (count == 10) break; // Gioi han 10 ket qua tuong duong Trie
        }
    }
    return count;
}

// ============================================================================
// HAM CHAY DO HIEU NANG VA IN BANG SO SANH
// ============================================================================
string formatNumber(int num, int width) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%0*d", width, num);
    return string(buf);
}

void runBenchmark() {
    mt19937 rng(42);
    volatile int sink = 0; // Ngan trinh bien dich toi uu hoa bo qua vong lap do

    cout << "=================================================================================\n";
    cout << "       CHUONG TRINH DO & SO SANH HIEU NANG CTDL - DO AN QUAN LY THU VIEN\n";
    cout << "=================================================================================\n\n";

    // -------------------------------------------------------------------------
    // TEST 1: AVL vs BST (Tim sach theo Ma ISBN, N = 25.000 sach, Q = 5.000 truy van)
    // -------------------------------------------------------------------------
    const int N_BOOKS = 25000;
    const int Q_BOOKS = 5000;
    BSTTree bst;
    AVLTree avl;
    vector<string> bookQueries;

    for (int i = 1; i <= N_BOOKS; ++i) {
        Sach s{"ISBN" + formatNumber(i, 6), "Lap trinh C++ tap " + to_string(i)};
        bst.insert(s);
        avl.insert(s);
    }
    for (int i = 0; i < Q_BOOKS; ++i) {
        int id = (rng() % N_BOOKS) + 1;
        bookQueries.push_back("ISBN" + formatNumber(id, 6));
    }

    auto t1_start = high_resolution_clock::now();
    for (const auto& q : bookQueries) {
        if (bst.searchByISBN(q)) sink++;
    }
    auto t1_end = high_resolution_clock::now();
    double timeBST = duration<double, milli>(t1_end - t1_start).count();

    auto t2_start = high_resolution_clock::now();
    for (const auto& q : bookQueries) {
        if (avl.searchByISBN(q)) sink++;
    }
    auto t2_end = high_resolution_clock::now();
    double timeAVL = duration<double, milli>(t2_end - t2_start).count();

    // -------------------------------------------------------------------------
    // TEST 2: Hash Table vs Tim tuan tu (Tim doc gia theo CMND, N = 100.000, Q = 10.000)
    // -------------------------------------------------------------------------
    const int N_READERS = 100000;
    const int Q_READERS = 10000;
    vector<DocGia> vecReaders;
    HashTableDocGia hashReaders(100003);
    vecReaders.reserve(N_READERS);

    for (int i = 1; i <= N_READERS; ++i) {
        DocGia dg{"079204" + formatNumber(i, 6), "Doc Gia " + to_string(i)};
        vecReaders.push_back(dg);
        hashReaders.insert(dg);
    }
    vector<string> readerQueries;
    for (int i = 0; i < Q_READERS; ++i) {
        int id = (rng() % N_READERS) + 1;
        readerQueries.push_back("079204" + formatNumber(id, 6));
    }

    auto t3_start = high_resolution_clock::now();
    for (const auto& q : readerQueries) {
        if (linearSearchCMND(vecReaders, q)) sink++;
    }
    auto t3_end = high_resolution_clock::now();
    double timeLinear = duration<double, milli>(t3_end - t3_start).count();

    auto t4_start = high_resolution_clock::now();
    for (const auto& q : readerQueries) {
        if (hashReaders.searchByCMND(q)) sink++;
    }
    auto t4_end = high_resolution_clock::now();
    double timeHash = duration<double, milli>(t4_end - t4_start).count();

    // -------------------------------------------------------------------------
    // TEST 3: Cay Trie vs Tim thuong (Goi y sach theo tien to ten, N = 80.000, Q = 5.000)
    // -------------------------------------------------------------------------
    const int N_TITLES = 80000;
    const int Q_PREFIX = 5000;
    vector<string> titles;
    BookTrie trie;
    titles.reserve(N_TITLES);

    vector<string> topics = {
        "cau truc du lieu ", "giai thuat nang cao ", "lap trinh huong doi tuong ",
        "co so du lieu ", "he dieu hanh ", "mang may tinh ", "tri tue nhan tao ",
        "toan roi rac ", "ky thuat lap trinh ", "cong nghe phan mem "
    };

    for (int i = 0; i < N_TITLES; ++i) {
        string title = topics[i % topics.size()] + "phan " + to_string(i);
        titles.push_back(title);
        trie.insert(title, i);
    }

    vector<string> prefixQueries;
    for (int i = 0; i < Q_PREFIX; ++i) {
        // Lay tien to 18 ky tu cuoi danh sach de tao do chenh lech ro ret
        int idx = N_TITLES - 1 - (rng() % 500);
        prefixQueries.push_back(titles[idx].substr(0, 18));
    }

    auto t5_start = high_resolution_clock::now();
    for (const auto& p : prefixQueries) {
        sink += normalPrefixSearchCount(titles, p);
    }
    auto t5_end = high_resolution_clock::now();
    double timeNormalPrefix = duration<double, milli>(t5_end - t5_start).count();

    auto t6_start = high_resolution_clock::now();
    for (const auto& p : prefixQueries) {
        sink += trie.searchPrefixCount(p);
    }
    auto t6_end = high_resolution_clock::now();
    double timeTrie = duration<double, milli>(t6_end - t6_start).count();

    // -------------------------------------------------------------------------
    // IN KET QUA BANG SO SANH
    // -------------------------------------------------------------------------
    cout << left << setw(28) << "Chuc nang / Bai toan"
         << setw(22) << "CTDL / Thuat toan"
         << right << setw(15) << "Thoi gian (ms)"
         << setw(16) << "Nhanh hon" << "\n";
    cout << string(81, '-') << "\n";

    cout << left << setw(28) << "1. Tim sach theo ISBN"
         << setw(22) << "BST (Khong can bang)"
         << right << setw(15) << fixed << setprecision(3) << timeBST
         << setw(16) << "1.0x (Chuan)" << "\n";
    cout << left << setw(28) << "(N=25.000, Q=5.000)"
         << setw(22) << "AVL Tree"
         << right << setw(15) << fixed << setprecision(3) << timeAVL
         << setw(15) << fixed << setprecision(1) << (timeBST / max(timeAVL, 0.001)) << "x\n";
    cout << string(81, '-') << "\n";

    cout << left << setw(28) << "2. Tim doc gia theo CMND"
         << setw(22) << "Tim tuan tu (Linear)"
         << right << setw(15) << fixed << setprecision(3) << timeLinear
         << setw(16) << "1.0x (Chuan)" << "\n";
    cout << left << setw(28) << "(N=100.000, Q=10.000)"
         << setw(22) << "Hash Table (Chaining)"
         << right << setw(15) << fixed << setprecision(3) << timeHash
         << setw(15) << fixed << setprecision(1) << (timeLinear / max(timeHash, 0.001)) << "x\n";
    cout << string(81, '-') << "\n";

    cout << left << setw(28) << "3. Goi y sach theo tien to"
         << setw(22) << "Tim thuong (Duyet chuoi)"
         << right << setw(15) << fixed << setprecision(3) << timeNormalPrefix
         << setw(16) << "1.0x (Chuan)" << "\n";
    cout << left << setw(28) << "(N=80.000, Q=5.000)"
         << setw(22) << "Cay Trie (From scratch)"
         << right << setw(15) << fixed << setprecision(3) << timeTrie
         << setw(15) << fixed << setprecision(1) << (timeNormalPrefix / max(timeTrie, 0.001)) << "x\n";
    cout << "=================================================================================\n";
}

int main() {
    runBenchmark();
    return 0;
}