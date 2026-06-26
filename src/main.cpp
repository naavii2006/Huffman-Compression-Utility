#include <iostream>
#include <fstream>
#include <unordered_map>
#include <string>
#include <queue>
#include <vector>

struct Node {
    char ch;
    int freq;
    Node *left, *right;
    Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
};

struct Compare {
    bool operator()(Node* l, Node* r) { return l->freq > r->freq; }
};

Node* buildHuffmanTree(const std::unordered_map<char, int>& freqMap) {
    std::priority_queue<Node*, std::vector<Node*>, Compare> pq;
    for (auto const& pair : freqMap) {
        pq.push(new Node(pair.first, pair.second));
    }
    while (pq.size() != 1) {
        Node *l = pq.top(); pq.pop();
        Node *r = pq.top(); pq.pop();
        Node* parent = new Node('$', l->freq + r->freq);
        parent->left = l;
        parent->right = r;
        pq.push(parent);
    }
    return pq.top();
}

void generateCodes(Node* root, std::string str, std::unordered_map<char, std::string>& huffmanCode) {
    if (!root) return;
    if (!root->left && !root->right) huffmanCode[root->ch] = str;
    generateCodes(root->left, str + "0", huffmanCode);
    generateCodes(root->right, str + "1", huffmanCode);
}

void deleteTree(Node* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main(int argc, char* argv[]) {
    if (argc < 2) return 1;

    std::ifstream file(argv[1]);
    if (!file.is_open()) return 1;

    std::unordered_map<char, int> freqMap;
    char ch;
    while (file.get(ch)) freqMap[ch]++;
    file.close();

    if (!freqMap.empty()) {
        Node* root = buildHuffmanTree(freqMap);
        std::unordered_map<char, std::string> huffmanCode;
        generateCodes(root, "", huffmanCode);

        std::cout << "Encoded Binary Data:" << std::endl;
        std::ifstream input(argv[1]);
        while (input.get(ch)) std::cout << huffmanCode[ch];
        std::cout << std::endl;

        deleteTree(root);
    }
    return 0;
}