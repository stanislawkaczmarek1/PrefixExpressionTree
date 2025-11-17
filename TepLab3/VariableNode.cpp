#include "VariableNode.h"

VariableNode::VariableNode(const std::string& varName) : name(varName) {}

double VariableNode::evaluate(const std::map<std::string, double>& vars) const {
    return vars.at(name);
}

std::string VariableNode::getPrintString() const {
    return name;
}

std::string VariableNode::getName() const {
    return name;
}


int VariableNode::countGreaterThan(int number) {
    return 0;
}


