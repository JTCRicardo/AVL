#pragma once
#include <string>
#include <stack>
using std::stack;
using std::string;
class Node {
    public:
    string name;
    string IDString;
    Node* left;
    Node* right;
    int height;
    int balance;
    int ID;
    Node(string x, string y): name(x), IDString(y), left(nullptr), right(nullptr), height(1), balance(0), ID(std::stoi(IDString)) {};
};
int getHeight(Node* node);
void updateHeight(Node* node);
class AVLTree {
    public:
    AVLTree();
    //Node* insert(Node* node, string name, int ID);
    //Node* remove(Node* node, int ID);
    void insert(string name, string ID);
    void remove(int ID);
    void search(Node* node, int ID);
    void search(Node* node, string name);
    void printInOrder(Node* node);
    void printPreOrder(Node* node);
    void printPostOrder(Node* node);
    void printLevelCount();
    void removeInorder(Node* root, int n);
    //DO NOT SAVE THE VALUE OF GET ROOT. THE VALUE CAN CONSTANTLY CHANGE. IT IS SIMPLY HERE TO ASSIST YOU IN CALLING FUNCTIONS
    //ROOT UPDATES BY ITSELF AND THEREFORE IS PRIVATE AND SHOULD NOT BE ACCESSED
    Node* getRoot();
    ~AVLTree();
private:
    Node* insert(Node* node, string name, string ID);
    Node* remove(Node* node, int ID);
    Node* inorderSuccesor(Node* startRoot);
    Node* rotateLeft(Node* rotationRoot);
    Node* rotateRight(Node* rotationRoot);
    Node* rotateLeftRight(Node* rotationRoot);
    Node* rotateRightLeft(Node* rotationRoot);
    bool inTreeSearch(Node* node, int ID);
    bool validName(string name);
    void deleteAll(Node* node);
    string nameInHelper = "";
    Node* root;
    void findLastNode();
    Node* lastPreOrder(Node* node);
    Node* lastNode;
    Node* lastPre;

};