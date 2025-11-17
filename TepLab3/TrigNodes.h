#ifndef TRIGNODES_H
#define TRIGNODES_H

#include "CNode.h"
#include "NumberNode.h"
#include <cmath>

class SinNode : public CNode {
private:
    CNode* operand;
public:
    explicit SinNode(CNode* op);
    ~SinNode();
    double evaluate(const std::map<std::string, double>& vars) const override;
    std::string getPrintString() const override;
    CNode* getOperand() const;
    int countGreaterThan(int number) override;
};

class CosNode : public CNode {
private:
    CNode* operand;
public:
    explicit CosNode(CNode* op);
    ~CosNode();
    double evaluate(const std::map<std::string, double>& vars) const override;
    std::string getPrintString() const override;
    CNode* getOperand() const;
    int countGreaterThan(int number) override;
};

#endif 

