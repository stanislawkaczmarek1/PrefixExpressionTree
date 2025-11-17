#ifndef NUMBERNODE_H
#define NUMBERNODE_H

#include "CNode.h"
#include <sstream>

class NumberNode : public CNode {
private:
    double value;
public:
    explicit NumberNode(double val);
    double evaluate(const std::map<std::string, double>&) const override;
    std::string getPrintString() const override;
    double getValue() const;
    int countGreaterThan(int number) override;
};

#endif

