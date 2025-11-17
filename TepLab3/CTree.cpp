#include "CTree.h"
#include <unordered_set>

CNode* CTree::copyNode(const CNode* node) {
    ++copyCount;
    if (!node) return nullptr;

    if (const auto* addNode = dynamic_cast<const AddNode*>(node)) {
        return new AddNode(copyNode(addNode->getLeft()), copyNode(addNode->getRight()));
    }
    else if (const auto* subNode = dynamic_cast<const SubtractNode*>(node)) {
        return new SubtractNode(copyNode(subNode->getLeft()), copyNode(subNode->getRight()));
    }
    else if (const auto* mulNode = dynamic_cast<const MultiplyNode*>(node)) {
        return new MultiplyNode(copyNode(mulNode->getLeft()), copyNode(mulNode->getRight()));
    }
    else if (const auto* divNode = dynamic_cast<const DivideNode*>(node)) {
        return new DivideNode(copyNode(divNode->getLeft()), copyNode(divNode->getRight()));
    }
    else if (const auto* sinNode = dynamic_cast<const SinNode*>(node)) {
        return new SinNode(copyNode(sinNode->getOperand()));
    }
    else if (const auto* cosNode = dynamic_cast<const CosNode*>(node)) {
        return new CosNode(copyNode(cosNode->getOperand()));
    }
    else if (const auto* numNode = dynamic_cast<const NumberNode*>(node)) {
        return new NumberNode(numNode->getValue());
    }
    else if (const auto* varNode = dynamic_cast<const VariableNode*>(node)) {
        return new VariableNode(varNode->getName());
    }


    return nullptr;
}


bool CTree::isOperator(const CNode* node) {
    return dynamic_cast<const AddNode*>(node) || dynamic_cast<const SubtractNode*>(node) ||
        dynamic_cast<const MultiplyNode*>(node) || dynamic_cast<const DivideNode*>(node) ||
        dynamic_cast<const SinNode*>(node) || dynamic_cast<const CosNode*>(node);
}



CResult<CNode*, CError> CTree::parseExpression(std::istringstream& exprStream) {
    std::string token;

    if (!(exprStream >> token)) {
        return CResult<CNode*, CError>::cFail(new CError("wrong input"));
    }

    if (token == "+") {
        CResult<CNode*, CError> leftResult = parseExpression(exprStream);
        if (leftResult.bIsSuccess()) {
            CNode* left = leftResult.cGetValue();
            CResult<CNode*, CError> rightResult = parseExpression(exprStream);
            if (rightResult.bIsSuccess()) {
                CNode* right = rightResult.cGetValue();
                return CResult<CNode*, CError>::cOk(new AddNode(left, right));
            }
            else {
                delete left;
                return CResult<CNode*, CError>::cFail(new CError("wrong input"));
            }
        }
        else {
            return CResult<CNode*, CError>::cFail(new CError("wrong input"));
        }
    }
    else if (token == "-") {
        CResult<CNode*, CError> leftResult = parseExpression(exprStream);
        if (leftResult.bIsSuccess()) {
            CNode* left = leftResult.cGetValue();
            CResult<CNode*, CError> rightResult = parseExpression(exprStream);
            if (rightResult.bIsSuccess()) {
                CNode* right = rightResult.cGetValue();
                return CResult<CNode*, CError>::cOk(new SubtractNode(left, right));
            }
            else {
                delete left;
                return CResult<CNode*, CError>::cFail(new CError("wrong input"));
            }
        }
        else {
            return CResult<CNode*, CError>::cFail(new CError("wrong input"));
        }
    }
    else if (token == "*") {
        CResult<CNode*, CError> leftResult = parseExpression(exprStream);
        if (leftResult.bIsSuccess()) {
            CNode* left = leftResult.cGetValue();
            CResult<CNode*, CError> rightResult = parseExpression(exprStream);
            if (rightResult.bIsSuccess()) {
                CNode* right = rightResult.cGetValue();
                return CResult<CNode*, CError>::cOk(new MultiplyNode(left, right));
            }
            else {
                delete left;
                return CResult<CNode*, CError>::cFail(new CError("wrong input"));
            }
        }
        else {
            return CResult<CNode*, CError>::cFail(new CError("wrong input"));
        }
    }
    else if (token == "/") {
        CResult<CNode*, CError> leftResult = parseExpression(exprStream);
        if (leftResult.bIsSuccess()) {
            CNode* left = leftResult.cGetValue();
            CResult<CNode*, CError> rightResult = parseExpression(exprStream);
            if (rightResult.bIsSuccess()) {
                CNode* right = rightResult.cGetValue();
                return CResult<CNode*, CError>::cOk(new DivideNode(left, right));
            }
            else {
                delete left;
                return CResult<CNode*, CError>::cFail(new CError("wrong input"));
            }
        }
        else {
            return CResult<CNode*, CError>::cFail(new CError("wrong input"));
        }
    }
    else if (token == "sin") {
        CResult<CNode*, CError> result = parseExpression(exprStream);
        if (result.bIsSuccess()) {
            CNode* operand = result.cGetValue();
            return CResult<CNode*, CError>::cOk(new SinNode(operand));
        }
        else {
            return CResult<CNode*, CError>::cFail(new CError("wrong input"));
        }
    }
    else if (token == "cos") {
        CResult<CNode*, CError> result = parseExpression(exprStream);
        if (result.bIsSuccess()) {
            CNode* operand = result.cGetValue();
            return CResult<CNode*, CError>::cOk(new CosNode(operand));
        }
        else {
            return CResult<CNode*, CError>::cFail(new CError("wrong input"));
        }
    }
    else if (isdigit(token[0])) {
        return new NumberNode(stod(token));
    }
    else {
        return new VariableNode(token);
    }
}


CTree::CTree() : root(nullptr), copyCount(0) {}

CTree::CTree(const CTree& other) : root(copyNode(other.root)) {
}


CTree:: ~CTree() { delete root; }

bool CTree::enter(const std::string& expression) {
    if (root != nullptr) {
        //cout << "started deleting root" << endl;
        root = nullptr;
        //cout << "after deleted root" << endl;
    }
    std::istringstream exprStream(expression);
    CResult<CNode*, CError> result = parseExpression(exprStream);
    if (result.bIsSuccess()) {
        root = result.cGetValue();
        std::string sResult = getPrintString();
        std::cout << "Formula processed as: " << sResult << std::endl;
        return true;
    }
    else {
        result.printErrors();
        return false;
    }

}

std::string CTree::getPrintString() const {
    if (root) {
        return root->getPrintString();

    }
    else {
        return "";
    }
}

void CTree::vars(const std::vector<std::string>& names) const {
    std::set<std::string> uniqueNames(names.begin(), names.end());

    std::vector<std::string> uniqueNamesVec(uniqueNames.begin(), uniqueNames.end());

    for (const auto& name : uniqueNamesVec) {
        std::cout << name << " ";
    }
    std::cout << std::endl;
}

CResult<double, CError> CTree::comp(const std::vector<double>& values, std::vector<std::string>& names) {
    std::map<std::string, double> vars;

    std::unordered_set<std::string> seen;
    std::vector<std::string> uniqueNames;

    for (const auto& name : names) {
        if (seen.insert(name).second) {

            uniqueNames.push_back(name);
        }
    }

    if (values.size() != uniqueNames.size()) {
        return CResult<double, CError>::cFail(new CError("Number of values is diffrent than number of variables"));
    }

    for (size_t i = 0; i < values.size(); ++i) {
        vars[uniqueNames[i]] = values[i];
    }


    double result = root->evaluate(vars);
    return CResult<double, CError>::cOk(result);
}

int CTree::cntgt(std::string expr) {
    int number;

    std::istringstream iss(expr);
    iss >> number;

    if (iss.fail()) {
        return -1;
    }
    else {
        int counter = root->countGreaterThan(number);
        return counter;
    }

}

CTree& CTree:: operator=(const CTree& other) {
    if (this != &other) {
        delete root;
        root = copyNode(other.root);
    }
    return *this;
}


CNode* CTree::getRoot() {
    return root;
}

//zmiana do lab5
CTree::CTree(CTree&& other) noexcept {
    root = other.root;
    copyCount = other.copyCount;
    other.root = nullptr;
    other.copyCount = 0;
}



//zmiana do lab5
CTree& CTree::operator=(CTree&& other) {
    if (this != &other) {
        delete root;
        root = other.root;
        copyCount = other.copyCount;
        other.root = nullptr;
        other.copyCount = 0;
    }
    return *this;
}


void CTree::printStats() {
    std::cout << "Number of nodes copies: " << copyCount << std::endl;
}


