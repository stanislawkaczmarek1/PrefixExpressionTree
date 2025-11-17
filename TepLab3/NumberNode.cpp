#include "NumberNode.h"

NumberNode::NumberNode(double val) : value(val) {}

double NumberNode::evaluate(const std::map<std::string, double>&) const {
    return value;
}

std::string NumberNode::getPrintString() const {
    std::ostringstream oss;
    oss << value;
    return oss.str();
}

double NumberNode::getValue() const {
    return value;
}


int NumberNode::countGreaterThan(int number) {
    return (value > number) ? 1 : 0;
}

