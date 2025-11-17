#ifndef VARIABLENODE_H
#define VARIABLENODE_H

#include "CNode.h"  

class VariableNode : public CNode {
private:
    std::string name;
public:
    explicit VariableNode(const std::string& varName);
    double evaluate(const std::map<std::string, double>& vars) const override;
    std::string getPrintString() const override;
    std::string getName() const;
    int countGreaterThan(int number) override;    
};

#endif 
