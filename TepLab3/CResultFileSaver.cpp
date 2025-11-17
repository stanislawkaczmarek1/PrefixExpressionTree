#include "CResultFileSaver.h"

CResultFileSaver::CResultFileSaver() {}

void CResultFileSaver::saveErrorsToFile(CResult<CTree*, CError>& result, std::string& filename) {
    std::ofstream file(filename, std::ios::app);
    if (!file.is_open()) {
        return;
    }

    if (result.bIsSuccess()) {
        CTree* tree = result.cGetValue();
        std::string sentence = tree->getPrintString();
        file << sentence << std::endl;
    }
    else {
        std::vector<CError*>& err = result.vGetErrors();
        for (int i = 0; i < err.size(); i++)
        {
            file << err.at(i)->getDescription() << std::endl;
        }
    }

    file.close();
}

