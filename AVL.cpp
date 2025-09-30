#include "AVL.h"
#include <iostream>
using std::stoi;
AVLTree::AVLTree() {
    root = nullptr;
    lastNode = nullptr;
}
Node *AVLTree::getRoot() {
    //We need the root to call the functions.
    return root;
}
//had an error with this earlier but its fine like this outside of the avl class. also not sure if its necessary for testing but its here
bool validDigit(string ID) {
    for (char c : ID) {
        if (std::isdigit(c) == false and c != '\r') {
            return false;
        }
    }
    return true;
}
//turns out last node does not always work for preOrder so we're just gonna have to keep traversing before printing PreOrder
Node* AVLTree::lastPreOrder(Node* node) {
    if (node == nullptr) {
        return nullptr;
    }
    //necessary to preorder traversal this many times
    //keep track of the last node visited then return it
    Node* last = node;
    Node* left = lastPreOrder(node->left);
    if (left != nullptr) {
        last = left;
    }
    Node* right = lastPreOrder(node->right);
    if (right != nullptr) {
        last = right;
    }
    return last;
}
void AVLTree::findLastNode() {
    //We need the last node to determine when to not print one more comment in the print methods
    Node* node = root;
    while (node != nullptr and node->right != nullptr) {
        node = node->right;
    }
    lastNode = node;
}

Node *AVLTree::insert(Node *node, string name, string ID) {
    //check if the node is valid
    if (ID.size()-1 != 8 or validName(name) == false or validDigit(ID) == false or inTreeSearch(root, std::stoi(ID)) == true) {
        std::cout << "unsuccessful" << std::endl;
        return root;
    }
    if (node == nullptr) {
        //The recursion for this works out really well. This is the end of the recursion
        //Here it will return a new node either as the root or attached to its proper parent on the correct side
        std::cout << "successful" << std::endl;
        return new Node(name, ID);
    } else if (stoi(ID) < node->ID) {
        //recursive calls
        node->left = insert(node->left, name, ID);
    }
    else {
        //recursive calls
        node->right = insert(node->right, name, ID);
    }
    //if node is a leaf, node class is initalized with height 0, therefore it doesn't need to reach this point to get height updated
    //if node is not a leaf, it updates height and balance and if balance is off thats when we use our wonderful four rotations
    updateHeight(node);
    node->balance = getHeight(node->left) - getHeight(node->right);
    //technically the balance could be off after the rotations but it will get updated the next time we need it
    //yeah i accidentally acessed nullptrs in old version
    if (node->balance < -1) {
        if (node->right != nullptr and node->right->balance > 0)
            node = rotateRightLeft(node);
        else
            node = rotateLeft(node);
    }
    if (node->balance > 1) {
        //dont mess up rotations
        if (node->left != nullptr and node->left->balance < 0)
            node = rotateLeftRight(node);
        else
            node = rotateRight(node);
    }
    return node;
}
int getHeight(Node* node) {
    //to stop us from accessing null memory
    if (node == nullptr)
        return 0;
    return node->height;
}
void updateHeight(Node* node) {
    if (node != nullptr)
        node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
}
bool AVLTree::validName(string name) {
    for (char c : name) {
        if (std::isalpha(c) == false and std::isspace(c) == false) {
            return false;
        }
    }
    return true;
}
void AVLTree::printInOrder(Node* node) {
    //prints in order.
    //the print functions work out recursively well
    //you just recursively call the function in the NLR LRN or LRN order. so easy
    if (node != nullptr) {
        printInOrder(node->left);
        if (node != lastNode) {
            std::cout << node->name << ", ";
        }
        else {
            std::cout << node->name << std::endl;
        }
        printInOrder(node->right);
    }
}
void AVLTree::printPreOrder(Node* node) {
    //same as above
    //but notice how we drop the comma and end line at the end
    if (node != nullptr) {
        if (node != lastPre) {
            std::cout << node->name << ", ";
        }
        else {
            std::cout << node->name << std::endl;
        }
        printPreOrder(node->left);
        printPreOrder(node->right);
    }
}
void AVLTree::printPostOrder(Node* node) {
    //same as above
    if (node != nullptr) {
        printPostOrder(node->left);
        printPostOrder(node->right);
        if (node != root) {
            std::cout << node->name << ", ";
        }
        else {
            std::cout << node->name << std::endl;
        }
    }
}
void AVLTree::printLevelCount() {
    //the level count is just the height of the root (i hope, otherwise I'll get points off. I'm pretty sure it is)
    if (root == nullptr)
        std::cout << 0 << std::endl;
    else
        std::cout << root->height << std::endl;
}
void AVLTree::search(Node* node, int ID) {
    //searches logarithically and will eventually reach either a null ptr or a name.
    if (node == nullptr) {
        std::cout << "unsuccessful" << std::endl;
        return;
    }
    if (node->ID == ID) {
        std::cout << node->name << std::endl;
        //eventually
        return;
    } else if (ID > node->ID) {
        search(node->right, ID);
    } else {
        search(node->left, ID);
    }
}
void AVLTree::search(Node* node, string name) {
    if (root == nullptr) {
        std::cout << "unsuccessful" << std::endl;
        return;
    }
    if (node != nullptr) {
        if (node->name == name) {
            std::cout << node->IDString << std::endl;
            //name helper just tells us if a name has been written or not
            //L is an irrelevant letter. it could have been anything
            nameInHelper += "L";
        }
        if (node == lastNode) {
            //now that we are at the last node we check if any names have been written or not
            if (nameInHelper.empty()) {
                std::cout << "unsuccessful" << std::endl;
            } else {
                nameInHelper = "";
            }
        }
        //we use a pre order traversal here because we were required to
        search(node->left, name);
        search(node->right, name);
    }
}
bool AVLTree::inTreeSearch(Node* node, int ID) {
    if (node == nullptr) {
        return false;
    }
    // kind fo similar to search except it doesnt print anything. only used for error handling
    if (node->ID == ID) {
        return true;
    } else if (node->ID > ID) {
        return inTreeSearch(node->left, ID);
    } else {
        return inTreeSearch(node->right, ID);
    }
}

//rotation section (my least favorite part : (
Node* AVLTree::rotateLeft(Node* rotationRoot) {
    //the code for the rotations is based off cop3530 lecture slides
    Node* rightLeft = rotationRoot->right->left;
    Node* newRoot = rotationRoot->right;
    newRoot->left = rotationRoot;
    rotationRoot->right = rightLeft;
    //update all the heights. the oreder is specific. you update from bottom to top
    updateHeight(rotationRoot);
    updateHeight(rightLeft);
    updateHeight(newRoot);
    return newRoot;
}
Node* AVLTree::rotateRight(Node* rotationRoot) {
    //same as left rotate
    Node* leftRight = rotationRoot->left->right;
    Node* newRoot = rotationRoot->left;
    newRoot->right = rotationRoot;
    rotationRoot->left = leftRight;
    updateHeight(newRoot);
    updateHeight(rotationRoot);
    updateHeight(leftRight);
    updateHeight(newRoot);
    return newRoot;
}
Node* AVLTree::rotateLeftRight(Node* rotationRoot) {
    //you call a left rotation and then you return a right rotation
    rotationRoot->left = rotateLeft(rotationRoot->left);
    return rotateRight(rotationRoot);
}
Node* AVLTree::rotateRightLeft(Node* rotationRoot) {
    //same as above
    rotationRoot->right = rotateRight(rotationRoot->right);
    return rotateLeft(rotationRoot);
}
Node* AVLTree::remove(Node* node, int ID) {
    //probably the most difficult function
    if (node == nullptr) {
        //eventually if it reaches a nullptr, it doesn't exist, and you can return nullptr and print unsuccessful
        std::cout << "unsuccessful" << std::endl;
        return nullptr;
    }
    if (node->ID == ID) {
        //so there's four different cases for deleting
        if (node->left == nullptr and node->right == nullptr) {
            //no children is easy cause you don't have to rearrange anything
            delete node;
            std::cout << "successful" << std::endl;
            return nullptr;
        } else if (node->left != nullptr and node->right == nullptr) {
            //left child only means just replace node's left child
            Node* temp = node->left;
            std::cout << "successful" << std::endl;
            delete node;
            return temp;
        } else if (node->right != nullptr and node->left == nullptr) {
            //same as above
            Node* temp = node->right;
            std::cout << "successful" << std::endl;
            delete node;
            return temp;
        } else if (node->left != nullptr and node->right != nullptr) {
            //worst of them all
            //find the inorder successor and you have to do liker a mini rotation of some sorts
            //also there's like checks in place to make sure you dont try to access any nullptr. i really hope i caught them all
            //basically find the leftmost node in the base node's right subtree. attach it to the base node's left node, and attach its right subtree. and
            //set right left to null if it isnt already
            Node* temp = inorderSuccesor(node->right);
            if (temp->right != nullptr)
                temp->right->left = nullptr;
            temp->left = node->left;
            std::cout << "successful" << std::endl;
            delete node;
            return temp;
        }
    } else if (ID > node->ID) {
        node->right = remove(node->right, ID);
    } else {
        node->left = remove(node->left, ID);
    }
    updateHeight(node);
    return node;
}
void AVLTree::insert(string name, string ID) {
    //helper
    root = insert(root, name, ID);
    findLastNode();
    lastPre = lastPreOrder(root);
}
void AVLTree::remove(int ID) {
    //helper again
    root = remove(root, ID);
    findLastNode();
    lastPre = lastPreOrder(root);
}
Node* AVLTree::inorderSuccesor(Node *startRoot) {
    //explained already
    if (startRoot == nullptr) {
        std::cout << "There's really no reason your code should ever reach this point so if it does check inOrderSuccesor";
        return nullptr;
    }
    if (startRoot->left == nullptr) {
        return startRoot;
    } else {
        //careful on this part
        if (startRoot->left->left == nullptr) {
            startRoot->left->right = startRoot;
        }
        return inorderSuccesor(startRoot->left);
    }
}
void AVLTree::removeInorder(Node *node, int n) {
    //use a stack based approach to fi d the nth inorder element. this is like the most iteratively based thing in this tree.
    stack <Node*> traversalStack;
    Node* currentNode = node;
    //this is 0 indexed. so to simply edit. im just gonna start it from -1
    int count = -1;
    //traverses in order using a stack to get the leftmost node
    while (currentNode != nullptr or !traversalStack.empty()) {
        while (currentNode != nullptr) {
            traversalStack.push(currentNode);
            currentNode = currentNode->left;
        }
        currentNode = traversalStack.top();
        traversalStack.pop();
        count++;
        if (count == n) {
            break;
        }
        currentNode = currentNode->right;
    }
    //once the loop ends. count will either be at the nth node. or n will not be in the tree.
    if (count == n) {
        root = remove(root, currentNode->ID);
        findLastNode();
        lastPre = lastPreOrder(root);
    }
    else {
        std::cout << "unsuccessful" << std::endl;
    }
}
void AVLTree::deleteAll(Node* node) {
    //When you dynamically allocate memory, YOU HAVE TO DELETE IT
    if (node == nullptr) {
        return;
    }
    deleteAll(node->left);
    deleteAll(node->right);
    delete node;
}
AVLTree::~AVLTree() {
    //this destructor should get the job done
    deleteAll(root);
}
