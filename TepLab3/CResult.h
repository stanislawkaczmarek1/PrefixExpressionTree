#ifndef CRESULT_H
#define CRESULT_H

#include <iostream>
#include <vector>
#include <fstream>
#include <string>


template <typename T, typename E>
class CResult
{
private:
	T* pc_value;
	std::vector<E*> v_errors;
	void clean();
	void copy(const CResult<T, E>& cOther);
public:
	CResult(const T& cValue);
	CResult(E* pcError);
	CResult(std::vector<E*>& vErrors);
	CResult(const CResult<T, E>& cOther);
	~CResult();

	static CResult<T, E> cOk(const T& cValue);
	static CResult<T, E> cFail(E* pcError);
	static CResult<T, E> cFail(std::vector<E*>& vErrors);
	CResult<T, E>& operator=(const CResult<T, E>& cOther);
	bool bIsSuccess();
	T cGetValue();
	std::vector<E*>& vGetErrors();
	void printErrors();
	void printValue();
	void printResult();
};


template <typename T, typename E>
CResult<T,E>:: CResult(const T& cValue) {
		pc_value = new T(cValue);
}

template <typename T, typename E>
CResult<T, E>::CResult(E* pcError) {
	if (pcError != nullptr) {
		v_errors.push_back(pcError);
	}
	pc_value = nullptr;
}

template <typename T, typename E>
CResult<T, E>::CResult(std::vector<E*>& vErrors) {
	for (int i = 0; i < vErrors.size(); i++) {
		if (vErrors[i] != nullptr) {
			v_errors.push_back(new E(*vErrors[i]));
		}
	}
	pc_value = nullptr;
}

template <typename T, typename E>
CResult<T, E>::CResult(const CResult<T, E>& cOther) {
	copy(cOther);
}

template <typename T, typename E>
CResult<T, E>::~CResult() {
	clean();
}


template <typename T, typename E>
void CResult<T, E>::clean() {
	delete pc_value;
	for (size_t i = 0; i < v_errors.size(); ++i) {
		delete v_errors[i];
	}
}

template <typename T, typename E>
void CResult<T, E>::copy(const CResult<T, E>& cOther) {
	pc_value = nullptr;
	if (cOther.pc_value != nullptr) {
		pc_value = new T(*cOther.pc_value);
	}
	for (int i = 0; i < cOther.v_errors.size(); i++) {
		v_errors.push_back(new E(*cOther.v_errors[i]));
	}
}


template <typename T, typename E>
CResult<T, E> CResult<T, E>::cOk(const T& cValue) {
	return CResult<T, E>(cValue);
}

template <typename T, typename E>
CResult<T, E> CResult<T, E>::cFail(E* pcError) {
	return CResult<T, E>(pcError);
}

template <typename T, typename E>
CResult<T, E> CResult<T, E>::cFail(std::vector<E*>& vErrors) {
	return CResult<T, E>(vErrors);
}

template <typename T, typename E>
CResult<T, E>& CResult<T, E>:: operator=(const CResult<T, E>& cOther) {
	if (this != &cOther) {
		clean();
		copy(cOther);
	}
	return *this;
}

template <typename T, typename E>
bool CResult<T, E>::bIsSuccess() {
	return pc_value != nullptr && v_errors.empty();
}


template <typename T, typename E>
T CResult<T, E>::cGetValue() {
	return *pc_value;

}

template <typename T, typename E>
std::vector<E*>& CResult<T, E>::vGetErrors() {
	return v_errors;
}

template <typename T, typename E>
void CResult<T, E>::printErrors() {
	if (!v_errors.empty()) {
		std::cout << "errors: ";
		for (int i = 0; i < v_errors.size(); i++)
		{
			std::cout << v_errors[i]->getDescription() << std::endl;
		}
	}
}

template <typename T, typename E>
void CResult<T, E>::printValue() {
	std::cout << "value: ";
	if (bIsSuccess()) {
		std::cout << cGetValue() << std::endl;
	}
	else {
		std::cout << "no value" << std::endl;
	}
}

template <typename T, typename E>
void CResult<T, E>::printResult() {
	printValue();
	printErrors();
}


template <typename E>
class CResult<void, E>
{
private:
	std::vector<E*> v_errors;
public:
	CResult();
	CResult(E* pcError);
	CResult(std::vector<E*>& vErrors);
	CResult(const CResult<void, E>& cOther);
	~CResult();
	static CResult<void, E> cOk();
	static CResult<void, E> cFail(E* pcError);
	static CResult<void, E> cFail(std::vector<E*>& vErrors);
	CResult<void, E>& operator=(const CResult<void, E>& cOther);
	bool bIsSuccess();
	std::vector<E*>& vGetErrors();
	void printErrors();
};

template <typename E>
	CResult<void, E>::CResult() {}
	template <typename E>
	CResult<void, E>::CResult(E* pcError) {
		if (pcError != nullptr) {
			v_errors.push_back(pcError);
		}
	}
	template <typename E>
	CResult<void, E>::CResult(std::vector<E*>& vErrors) {
		for (int i = 0; i < vErrors.size(); i++) {
			if (vErrors[i] != nullptr) {
				v_errors.push_back(new E(*vErrors[i]));
			}
		}
	}
	template <typename E>
	CResult<void, E>::CResult(const CResult<void, E>& cOther) {
		for (int i = 0; i < cOther.v_errors.size(); i++) {
			v_errors.push_back(new E(*cOther.v_errors[i]));
		}
	}
	template <typename E>
	CResult<void, E>::~CResult() {
		for (int i = 0; i < v_errors.size(); i++) {
			delete v_errors[i];
		}
	}
	template <typename E>
	CResult<void, E> CResult<void, E>::cOk() {
		return CResult<void, E>();
	}
	template <typename E>
	CResult<void, E> CResult<void, E>::cFail(E* pcError) {
		return CResult<void, E>(pcError);
	}
	template <typename E>
	CResult<void, E>CResult<void, E>::cFail(std::vector<E*>& vErrors) {
		return CResult<void, E>(vErrors);
	}
	template <typename E>
	CResult<void, E>& CResult<void, E>::operator=(const CResult<void, E>& cOther) {
		if (this != &cOther) {
			for (size_t i = 0; i < v_errors.size(); ++i) {
				delete v_errors[i];
			}
			v_errors.clear();

			for (size_t i = 0; i < cOther.v_errors.size(); ++i) {
				v_errors.push_back(new E(*cOther.v_errors[i]));
			}
		}
		return *this;
	}
	template <typename E>
	bool CResult<void, E>::bIsSuccess() {
		return v_errors.empty();
	}
	template <typename E>
	std::vector<E*>& CResult<void, E>::vGetErrors() {
		return v_errors;
	}
	template <typename E>
	void CResult<void, E>::printErrors() {
		if (!v_errors.empty()) {
			std::cout << "errors: ";
			for (int i = 0; i < v_errors.size(); i++)
			{
				std::cout << v_errors[i]->getDescription() << std::endl;
			}
		}
	}






#endif 


