#ifndef RUNNER_H
#define RUNNER_H

#include "CTree.h"
#include <vector>
#include <string>
#include <iostream>

class Runner {
private:
    std::vector<std::string> splitStringIntoVarsOnly(const std::string& input);

public:
    Runner();
    ~Runner();
    void run();
};

#endif 
