/*
 * SimulatorExcetion.h
 *
 *  Created on: Oct 17, 2026
 *      Author: iizuka
 */

#ifndef SIM_SIMULATOREXCETION_H_
#define SIM_SIMULATOREXCETION_H_
#include "base/Exception.h"

using namespace alinous;

namespace codablecash {

class SimulatorExcetion  : public Exception {
public:
	SimulatorExcetion(const char* srcfile, int srcline) noexcept;
	SimulatorExcetion(Exception* cause, const char* srcfile, int srcline) noexcept;
	SimulatorExcetion(const wchar_t* message, const char* srcfile, int srcline) noexcept;
	SimulatorExcetion(const wchar_t* message, Exception* cause, const char* srcfile, int srcline) noexcept;
	virtual ~SimulatorExcetion();
	static const wchar_t* defaultMessage;
};

} /* namespace codablecash */

#endif /* SIM_SIMULATOREXCETION_H_ */
