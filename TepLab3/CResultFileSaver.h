#ifndef CRESULTFILESAVER_H
#define CRESULTFILESAVER_H

#include "CTree.h"

class CResultFileSaver {
public:
    CResultFileSaver();
    template <typename T>
    void saveErrorsToFile(CResult<T, CError>& result, std::string& filename);
    void saveErrorsToFile(CResult<CTree*, CError>& result, std::string& filename);
};

template <typename T>
void CResultFileSaver::saveErrorsToFile(CResult<T, CError>& result, std::string& filename) {
    std::ofstream file(filename, std::ios::app);
    if (!file.is_open()) {
        return;
    }

    std::vector<CError*>& err = result.vGetErrors();
    for (int i = 0; i < err.size(); i++)
    {
        file << err.at(i)->getDescription() << std::endl;
    }

    file.close();
}


#endif