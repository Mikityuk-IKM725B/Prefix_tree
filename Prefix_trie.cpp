#include <iostream>
#include <string>
#include "windows.h" 
using namespace std;
class Trie {
private:
    struct TrieNode {
        TrieNode* children[26];
        bool is_end_of_word;

        TrieNode() {
            is_end_of_word = false;
            for (int i = 0; i < 26; i++) {
                children[i] = nullptr;
            }
        }

        ~TrieNode() {
            for (int i = 0; i < 26; i++) {
                delete children[i];
            }
        }
    };
    TrieNode* root;
public:
    Trie() {
        root = new TrieNode();
    }
    ~Trie() {
        delete root;
    }
    void insert(const string& word) {
        TrieNode* current = root;
        for (char ch : word) {
            int index = ch - 'a';
            if (current->children[index] == nullptr) {
                current->children[index] = new TrieNode();
            }
            current = current->children[index];
        }
        current->is_end_of_word = true;
    }
    bool search(const string& word) const {
        TrieNode* current = root;
        for (char ch : word) {
            int index = ch - 'a';
            if (current->children[index] == nullptr) {
                return false;
            }
            current = current->children[index];
        }
        return current != nullptr && current->is_end_of_word;
    }
    bool starts_with(const string& prefix) const {
        TrieNode* current = root;
        for (char ch : prefix) {
            int index = ch - 'a';
            if (current->children[index] == nullptr) {
                return false; 
            }
            current = current->children[index];
        }
        return current != nullptr; 
    }
};
int main() {
    SetConsoleCP(1251); 
    SetConsoleOutputCP(1251); 
    Trie myTrie;
    cout << "--- Тестування префiксного дерева (Trie) ---" << endl << endl;
    myTrie.insert("apple");
    myTrie.insert("app");
    myTrie.insert("banana");
    cout << "Пошук слова 'apple': " << (myTrie.search("apple") ? "Знайдено" : "Не знайдено") << endl;
    cout << "Пошук слова 'appl': " << (myTrie.search("appl") ? "Знайдено" : "Не знайдено") << endl;
    cout << "Пошук префiксу 'app': " << (myTrie.starts_with("app") ? "Знайдений" : "Вiдсутнiй") << endl;
    cout << "Пошук префiксу 'ban': " << (myTrie.starts_with("ban") ? "Знайдений" : "Вiдсутнiй") << endl;
    cout << "Пошук префiксу 'or':  " << (myTrie.starts_with("or") ? "Знайдений" : "Вiдсутнiй") << endl;
    return 0;
}