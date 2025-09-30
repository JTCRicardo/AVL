#include <iostream>
#include <string>
#include <algorithm>
using std::string;
using std::cin;
#include "AVL.h"
int main() {
    AVLTree myWonderfulTree;
    int numOfCommands;
    string number;
    getline (cin, number);
    numOfCommands = stoi(number);
    for (int i = 0; i < numOfCommands; i++) {
        string line;
        std::getline(cin, line);
        if (line.substr(0, 6) == "insert") {
            string restOfLine = line.substr(7);
            string name = "";
            bool start = false;
            int endOfName = 0;
            for (int i = 0; i < restOfLine.size(); i++) {
                if (restOfLine[i] == '\"' and start == false) {
                    start = true;
                    continue;
                }
                if (restOfLine[i] == '\"') {
                    start = false;
                    endOfName = i;
                    break;
                }
                while (start) {
                    name += restOfLine[i];
                    break;
                }
            }
            string stringNum = restOfLine.substr(endOfName + 2);
            //ive realized that if the ID leads with 0's using ints wont work. evil edge case
            //int numeral = stoi(stringNum);
            myWonderfulTree.insert(name, stringNum);
        } else if (line.substr(0, 7) == "remove ") {
            string stringNum = line.substr(7);
            if (isdigit(stringNum[0]) == false) {
                std::cout << "unsuccessful" << std::endl;
                continue;
            }
            int numeral = stoi(stringNum);
            myWonderfulTree.remove(numeral);
        } else if (line.substr(0, 12) == "printInorder") {
            myWonderfulTree.printInOrder(myWonderfulTree.getRoot());
        } else if (line.substr(0,14) == "printPostorder") {
            myWonderfulTree.printPostOrder(myWonderfulTree.getRoot());
        } else if (line.substr(0, 13) == "printPreorder") {
            myWonderfulTree.printPreOrder(myWonderfulTree.getRoot());
        } else if (line.substr(0, 15) == "printLevelCount") {
            myWonderfulTree.printLevelCount();
        } else if (line.substr(0, 13) == "removeInorder") {
            string stringNum = line.substr(14);
            int numeral = stoi(stringNum);
            myWonderfulTree.removeInorder(myWonderfulTree.getRoot(), numeral);
        } else if (line.substr(0, 6) == "search") {
            string testStr = line.substr(7, 1);
            char test = testStr[0];
            if (test == '\"') {
                string restOfLine = line.substr(7);
                string name = "";
                bool start = false;
                for (int i = 0; i < restOfLine.size(); i++) {
                    if (restOfLine[i] == '\"' and start == false) {
                        start = true;
                        continue;
                    }
                    if (restOfLine[i] == '\"') {
                        start = false;
                        break;
                    }
                    while (start) {
                        name += restOfLine[i];
                        break;
                    }
                }
                myWonderfulTree.search(myWonderfulTree.getRoot(), name);
            } else if (isdigit(test)) {
                string stringNum = line.substr(7);
                int numeral = stoi(stringNum);
                myWonderfulTree.search(myWonderfulTree.getRoot(), numeral);
            } else {
                //for on the off chance it requests search but the wrong way. plz have mercy and dont hit us with crazy tests like this
                std::cout << "unsucessful"  << std::endl;
            }
        } else {
            std::cout << "unsuccessful" << std::endl;
        }
    }
    return 0;
}
