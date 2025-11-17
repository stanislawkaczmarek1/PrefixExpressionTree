#include "OperatorNodes.h"

AddNode::AddNode(CNode* l, CNode* r) : left(l), right(r) {}

AddNode:: ~AddNode() {
    delete left;
    delete right;
}

double AddNode::evaluate(const std::map<std::string, double>& vars) const {
    return left->evaluate(vars) + right->evaluate(vars);
}

std::string AddNode::getPrintString() const {
    std::ostringstream oss;
    oss << "+ " << left->getPrintString() << " " << right->getPrintString();
    return oss.str();
}

CNode* AddNode::getLeft() const {
    return left;
}

CNode* AddNode::getRight() const {
    return right;
}

int AddNode::countGreaterThan(int number) {
    return left->countGreaterThan(number) + right->countGreaterThan(number);
}


SubtractNode::SubtractNode(CNode* l, CNode* r) : left(l), right(r) {}
SubtractNode:: ~SubtractNode() {
    delete left;
    delete right;
}

double SubtractNode::evaluate(const std::map<std::string, double>& vars) const {
    return left->evaluate(vars) - right->evaluate(vars);
}

std::string SubtractNode::getPrintString() const {
    std::ostringstream oss;
    oss << "- " << left->getPrintString() << " " << right->getPrintString();
    return oss.str();
}

CNode* SubtractNode::getLeft() const {
    return left;
}

CNode* SubtractNode::getRight() const {
    return right;
}


int SubtractNode::countGreaterThan(int number) {
    return left->countGreaterThan(number) + right->countGreaterThan(number);
}



MultiplyNode::MultiplyNode(CNode* l, CNode* r) : left(l), right(r) {}
MultiplyNode::  ~MultiplyNode() {
    delete left;
    delete right;
}

double MultiplyNode::evaluate(const std::map<std::string, double>& vars) const {
    return left->evaluate(vars) * right->evaluate(vars);
}

std::string MultiplyNode::getPrintString() const {
    std::ostringstream oss;
    oss << "* " << left->getPrintString() << " " << right->getPrintString();
    return oss.str();
}

CNode* MultiplyNode::getLeft() const {
    return left;
}

CNode* MultiplyNode::getRight() const {
    return right;
}


int MultiplyNode::countGreaterThan(int number) {
    return left->countGreaterThan(number) + right->countGreaterThan(number);
}


DivideNode::DivideNode(CNode* l, CNode* r) : left(l), right(r) {}
DivideNode:: ~DivideNode() {
    delete left;
    delete right;
}

double DivideNode::evaluate(const std::map<std::string, double>& vars) const {
    return left->evaluate(vars) / right->evaluate(vars);
}

std::string DivideNode::getPrintString() const {
    std::ostringstream oss;
    oss << "/ " << left->getPrintString() << " " << right->getPrintString();
    return oss.str();
}

CNode* DivideNode::getLeft() const {
    return left;
}

CNode* DivideNode::getRight() const {
    return right;
}


int DivideNode::countGreaterThan(int number) {
    return left->countGreaterThan(number) + right->countGreaterThan(number);
}

