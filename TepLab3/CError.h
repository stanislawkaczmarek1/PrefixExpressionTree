#ifndef CERROR_H
#define CERROR_H

#include <string>


class CError {
private:
	std::string description;
public:
	CError();
	CError(std::string d);
	std::string getDescription();

};

#endif 

