#ifndef OPERATORNODES_H
#define OPERATORNODES_H

#include "CNode.h"
#include "NumberNode.h"
#include "CResult.h"

class AddNode : public CNode {
private:
    CNode* left;
    CNode* right;
public:
    AddNode(CNode* l, CNode* r);
    ~AddNode();
    double evaluate(const std::map<std::string, double>& vars) const override;
    std::string getPrintString() const override;
    CNode* getLeft() const;
    CNode* getRight() const;
    int countGreaterThan(int number) override;
};

class SubtractNode : public CNode {
private:
    CNode* left;
    CNode* right;
public:
    SubtractNode(CNode* l, CNode* r);
    ~SubtractNode();
    double evaluate(const std::map<std::string, double>& vars) const override;
    std::string getPrintString() const override;
    CNode* getLeft() const;
    CNode* getRight() const;
    int countGreaterThan(int number) override;
};

class MultiplyNode : public CNode {
private:
    CNode* left;
    CNode* right;
public:
    MultiplyNode(CNode* l, CNode* r);
    ~MultiplyNode();
    double evaluate(const std::map<std::string, double>& vars) const override;
    std::string getPrintString() const override;
    CNode* getLeft() const;
    CNode* getRight() const;
    int countGreaterThan(int number) override;
};

class DivideNode : public CNode {
private:
    CNode* left;
    CNode* right;
public:
    DivideNode(CNode* l, CNode* r);
    ~DivideNode();
    double evaluate(const std::map<std::string, double>& vars) const override;
    std::string getPrintString() const override;
    CNode* getLeft() const;
    CNode* getRight() const;
    int countGreaterThan(int number) override;
};

#endif 

