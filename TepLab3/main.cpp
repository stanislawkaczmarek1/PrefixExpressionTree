#include "CTree.h"
#include "Runner.h"


int main() {

    std::string test;

    std::cout << "choose a mode number: (1: run, 2: test with move semantics) " << std::endl;
    std::cin >> test;

    if (test == "1") {
        Runner runner;
        runner.run();
    }
    else if (test == "2") {
        std::cout << "--testing copy assignment--" << std::endl;
        CTree tree1;
        tree1.enter("+ 1 a");
        CTree tree2;
        tree2.enter("+ 2 b");

        std::cout << "assigning tree2 to tree1" << std::endl;
        tree1 = tree2; 

        std::cout << "stats without move semantics: ";
        tree1.printStats();

        std::cout << "--testing move assignment--" << std::endl;
        CTree tree3;
        tree3.enter("+ 3 c");
        CTree tree4;
        tree4.enter("+ 4 d");

        std::cout << "assigning tree4 to tree3" << std::endl;
        tree3 = std::move(tree4);

        std::cout << "stats with move semantics: ";
        tree3.printStats();
    }

    return 0;
}

