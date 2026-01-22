#pragma once
#include <string>
#include <iostream>
using namespace std;
enum class WorkerType {
	CLEANER,
	ELECTRICIAN,
	RECEPTIONIST,
	COOKER
};
class utilityWork {
protected:
	string name;
	unsigned int payment;

public:
	utilityWork(const char* name) {};
	utilityWork(const utilityWork& other);
	utilityWork( utilityWork&& other);
	virtual void setPayment() = 0;
	virtual ~utilityWork() = default;
	virtual utilityWork* clone() const = 0;
};

class ELECTRICIAN : public utilityWork {
	
public:
	virtual void setPayment() override;
	utilityWork* clone() const override;
};