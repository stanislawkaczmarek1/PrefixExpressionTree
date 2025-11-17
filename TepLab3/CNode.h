#ifndef CNODE_H
#define CNODE_H

#include <iostream>
#include <string>
#include <map>

class CNode {
public:
    virtual ~CNode() {}
    virtual double evaluate(const std::map<std::string, double>& vars) const = 0;
    virtual std::string getPrintString() const = 0;
    void print() const { std::cout << getPrintString(); }
    virtual int countGreaterThan(int number) = 0;
};

#endif 
