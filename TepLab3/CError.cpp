#include "CError.h"

CError::CError() {}

CError::CError(std::string d) : description(d) {}

std::string CError::getDescription() {
    return description;
}
