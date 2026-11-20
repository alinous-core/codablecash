/*
 * SimulatorExcetion.cpp
 *
 *  Created on: Oct 17, 2026
 *      Author: iizuka
 */

#include "sim/SimulatorExcetion.h"

#include "base/UnicodeString.h"

namespace codablecash {

const wchar_t* SimulatorExcetion::defaultMessage = L"Simulartor exception. ";

SimulatorExcetion::SimulatorExcetion(const char* srcfile, int srcline) noexcept : Exception(srcfile, srcline) {
	this->message = new UnicodeString(defaultMessage);
}
SimulatorExcetion::SimulatorExcetion(Exception* cause, const char* srcfile, int srcline) noexcept : Exception(cause, srcfile, srcline) {
	this->message = new UnicodeString(defaultMessage);
}
SimulatorExcetion::SimulatorExcetion(const wchar_t* message, const char* srcfile, int srcline) noexcept : Exception(message, srcfile, srcline) {
	this->message = new UnicodeString(defaultMessage);
	this->message->append(message);
}
SimulatorExcetion::SimulatorExcetion(const wchar_t* message, Exception* cause, const char* srcfile, int srcline) noexcept : Exception(message, cause, srcfile, srcline) {
	this->message = new UnicodeString(defaultMessage);
	this->message->append(message);
}
SimulatorExcetion::~SimulatorExcetion() {
}

} /* namespace codablecash */
