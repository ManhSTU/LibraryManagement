#ifndef BOOK_TRIE_H
#define BOOK_TRIE_H
#include <string>
#include <vector>
#include <map>

struct NutTrie {
    std::map<char, NutTrie*> con;
    bool laKetThuc;
    std::string tenGoc;
    NutTrie();
};

class BookTrie {
private:
    NutTrie* goc;
    void clearNode(NutTrie* nut);
    void collectWords(NutTrie* nut, std::vector<std::string>& ketQua) const;
public:
    BookTrie();
    ~BookTrie();
    BookTrie(const BookTrie&) = delete;
    BookTrie& operator=(const BookTrie&) = delete;
    bool insert(const std::string& tenSach);
    bool search(const std::string& tenSach) const;
    std::vector<std::string> searchPrefix(const std::string& tienTo) const;
    bool remove(const std::string& tenSach);
    void clear();
};
#endif
