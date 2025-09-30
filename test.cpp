/*
#include <catch2/catch_test_macros.hpp>
#include <iostream>
#include <algorithm>
#include <vector>
//using namespace std;
// uncomment and replace the following with your own headers
// #include "AVL.h"
class MyAVLTree {
   public:
       MyAVLTree() {

       };
       void insert(std::string name, int id){


       };
       std::vector<int> inorder(){
           //needed a placeholder for this assignment
           return {1,2, 3};
       };
       void remove(int id) {


       };
};


// the syntax for defining a test is below. It is important for the name to be unique, but you can group multiple tests with [tags]. A test can have [multiple][tags] using that syntax.
/*
TEST_CASE("Example Test Name - Change me!", "[flag]"){
   // instantiate any class members that you need to test here
   int one = 1;


   // anything that evaluates to false in a REQUIRE block will result in a failing test
   REQUIRE(one == 0); // fix me!


   // all REQUIRE blocks must evaluate to true for the whole test to pass
   REQUIRE(false); // also fix me!
}


TEST_CASE("Test 2", "[flag]"){
   // you can also use "sections" to share setup code between tests, for example:
   int one = 1;


   SECTION("num is 2") {
       int num = one + 1;
       REQUIRE(num == 2);
   };


   SECTION("num is 3") {
       int num = one + 2;
       REQUIRE(num == 3);
   };


   // each section runs the setup code independently to ensure that they don't affect each other
}
*/
// you must write 5 unique, meaningful tests for credit on the testing portion of this project!


// the provided test from the template is below.

/*
TEST_CASE ("Incorrect 1 case", "[flag]") {
   MyAVLTree tree;
   tree.insert("short", 123456789);
   REQUIRE(false);
}
TEST_CASE ("Incorrect 2 case","[flag]") {
   MyAVLTree tree;
   tree.insert("long", 1234567);
   REQUIRE(false);
}
TEST_CASE ("Incorrect 3 case","[flag]") {
   MyAVLTree tree;
   tree.insert("numN4m3 j", 12345678);
   REQUIRE(false);
}
TEST_CASE ("Incorret 4 case","[flag]") {
   MyAVLTree tree;
   tree.insert("special j", 12345%78);
   REQUIRE(false);

}
TEST_CASE ("Incorrect 5 case","[flag]") {
   MyAVLTree tree;
   tree.insert("John S", 12345678);
   tree.insert("John Duplicate", 12345678);
   REQUIRE(false);
}
TEST_CASE ("Left left case","[flag]") {
   MyAVLTree tree;
   tree.insert("joe", 50123456);
   tree.insert("joe", 40123456);
   tree.insert("joe l", 20123456);
   std::vector <int> actualOutput = tree.inorder();
   std::vector <int> expectedOutput = {50123456, 40123456, 20123456};
   REQUIRE(expectedOutput.size() == actualOutput.size());
   REQUIRE(actualOutput == expectedOutput);
}
TEST_CASE ("Left right case","[flag]") {
   MyAVLTree tree;
   tree.insert("joe", 50123456);
   tree.insert("joe", 40123456);
   tree.insert("joe", 45123456);
   std::vector <int> actualOutput = tree.inorder();
   std::vector <int> expectedOutput = {40123456, 45123456, 50123456};
   REQUIRE(expectedOutput.size() == actualOutput.size());
   REQUIRE(actualOutput == expectedOutput);
}
TEST_CASE ("Right Right case","[flag]") {
   MyAVLTree tree;
   tree.insert("joe", 50123456);
   tree.insert("joe", 70123456);
   tree.insert("joe", 80123456);
   std::vector <int> actualOutput = tree.inorder();
   std::vector <int> expectedOutput = {501123456, 70123456, 80123456};
   REQUIRE(expectedOutput.size() == actualOutput.size());
   REQUIRE(actualOutput == expectedOutput);
}
TEST_CASE ("Right left case","[flag]") {
   MyAVLTree tree;
   tree.insert("joe", 40123456);
   tree.insert("joe", 50123456);
   tree.insert("joe", 45123456);
   std::vector <int> actualOutput = tree.inorder();
   std::vector <int> expectedOutput = {40123456, 45123456, 50123456};
   REQUIRE(expectedOutput.size() == actualOutput.size());
   REQUIRE(actualOutput == expectedOutput);
}
TEST_CASE("Random nodes", "[flag]") {
   //code used from example
   MyAVLTree tree;
   int id = 12345678;
   std::vector<int> expectedOutput;
   srand(static_cast<unsigned int>(time(0)));
   for (int i = 0; i < 100; i++) {
       tree.insert("Joe R", id);
       id++;
       expectedOutput.push_back(id);
   }
   std::vector<int> actualOutput = tree.inorder();
   std::vector <int> nodes;
   while (nodes.size() < 10) {
       int ranNum = rand() % 100;
       bool used = true;
       for (size_t i = 0; i < nodes.size(); i++) {
           if (nodes[i] == ranNum) {
               used = false;
           }
       }
       if (used == true) {
           nodes.push_back(ranNum);
           auto joe = remove(expectedOutput.begin(), expectedOutput.end(), actualOutput[ranNum]);
           expectedOutput.erase(joe, expectedOutput.end());
       }
   }
   REQUIRE(actualOutput.size() == expectedOutput.size());
   for (int i = 0; i < 10; i++) {
       tree.remove(actualOutput[nodes[i]]);
   }
   std::sort(expectedOutput.begin(), expectedOutput.end());
   REQUIRE(actualOutput.size() == expectedOutput.size());
   REQUIRE(actualOutput == expectedOutput);
}

*/