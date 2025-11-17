#include "TrigNodes.h"

SinNode::SinNode(CNode* op) : operand(op) {}
SinNode:: ~SinNode() {
    delete operand;
}

double SinNode::evaluate(const std::map<std::string, double>& vars) const {
    return sin((operand->evaluate(vars)) * 3.14 / 180.0);
}

std::string SinNode::getPrintString() const {
    std::ostringstream oss;
    oss << "sin " << operand->getPrintString();
    return oss.str();
}

CNode* SinNode::getOperand() const {
    return operand;
}


int SinNode::countGreaterThan(int number) {
    return operand->countGreaterThan(number);
}



CosNode::CosNode(CNode* op) : operand(op) {}
CosNode:: ~CosNode() {
    delete operand;
}

double CosNode::evaluate(const std::map<std::string, double>& vars) const {
    return cos((operand->evaluate(vars)) * 3.14 / 180.0);
}

std::string CosNode::getPrintString() const {
    std::ostringstream oss;
    oss << "cos " << operand->getPrintString();
    return oss.str();
}

CNode* CosNode::getOperand() const {
    return operand;
}

int CosNode::countGreaterThan(int number) {
    return operand->countGreaterThan(number);
}

