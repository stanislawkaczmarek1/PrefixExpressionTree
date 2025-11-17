#include "Runner.h"
#include "CResultFileSaver.h"

std::vector<std::string> Runner::splitStringIntoVarsOnly(const std::string& input) {
    std::istringstream exprStream(input);
    std::string token;
    std::vector<std::string> vars;

    while (exprStream >> token) {
        if (token == "+" || token == "-" || token == "*" || token == "/" ||
            token == "sin" || token == "cos") {
            continue; 
        }
        else if (!token.empty() && std::isdigit(token[0])) {
            continue;
        }
        else {
            vars.push_back(token);
        }
    }

    return vars;
}


Runner::Runner() {}

Runner:: ~Runner() {}

void Runner::run() {
    CTree tree;
    std::string command;


    bool haveTree = false;
    std::cout << "enter commands: (enter <expression>, print, vars, comp <vals...>, stop)" << std::endl;
    while (getline(std::cin, command)) {
        if (command.find("enter") == 0) {
            std::string expr = command.substr(6);
            if (tree.enter(expr)) {
                haveTree = true;
                std::cout << "result saved to file" << std::endl;
                std::string filename = "tree_log.txt";
                CResult<CTree*, CError> result2 = CResult<CTree*, CError>::cOk(&tree);
                CResultFileSaver fileSaver;
                fileSaver.saveErrorsToFile(result2, filename);
            }
        }
        else if (command == "print" && haveTree) {
            std::string result = tree.getPrintString();
            std::cout << result << std::endl;
        }
        else if (command == "vars" && haveTree) {
            tree.vars(splitStringIntoVarsOnly(tree.getPrintString()));
        }
        else if (command.find("comp") == 0 && haveTree) {
            std::vector<std::string> names;
            names = splitStringIntoVarsOnly(tree.getPrintString());
            std::vector<double> values;
            double val;
            std::istringstream iss(command.substr(4));
            while (iss >> val) values.push_back(val);

            CResult<double, CError> result = tree.comp(values, names);
            std::cout << "Computed result: ";
            result.printResult();
        }
        else if (command.find("cntg") == 0 && haveTree) {
            std::string expr = command.substr(5);
            int counter = tree.cntgt(expr);
            if (counter == -1) {
                std::cout << "wrong format" << std::endl;
            }
            else {
                std::cout << counter << std::endl;
            }
        }
        else if (command == "stop") {
            break;
        }
    }
}
