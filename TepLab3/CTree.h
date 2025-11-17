#ifndef CTREE_H
#define CTREE_H

#include "CNode.h"
#include "OperatorNodes.h"
#include "TrigNodes.h"
#include "NumberNode.h"
#include "VariableNode.h"
#include <sstream>
#include <set>
#include <vector>
#include <map>
#include "CResult.h"
#include "CError.h"

class CTree {
private:
    CNode* root;
    CNode* copyNode(const CNode* node);
    bool isOperator(const CNode* node);
    CResult<CNode*, CError> parseExpression(std::istringstream& exprStream);

    int copyCount;

public:
    CTree();
    CTree(const CTree& other);
    CTree(CTree&& other) noexcept;
    ~CTree();
    bool enter(const std::string& expression);
    std::string getPrintString() const;
    void vars(const std::vector<std::string>& names) const;
    CResult<double, CError> comp(const std::vector<double>& values, std::vector<std::string>& names);
    int cntgt(std::string expr);
    CTree& operator=(const CTree& other);
    CTree& operator=(CTree&& other);
    CNode* getRoot();
    void printStats();
};

#endif
