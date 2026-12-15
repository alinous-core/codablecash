/*
 * BlockchainSoftwareVersionChecker.h
 *
 *  Created on: Nov 29, 2026
 *      Author: iizuka
 */

#ifndef BC_BLOCKCHAINSOFTWAREVERSIONCHECKER_H_
#define BC_BLOCKCHAINSOFTWAREVERSIONCHECKER_H_

namespace codablecash {

class BlockchainSoftwareVersion;

class BlockchainSoftwareVersionChecker {
public:
	static bool checkVersion(const BlockchainSoftwareVersion* systemVersion, const BlockchainSoftwareVersion* version);
};

} /* namespace codablecash */

#endif /* BC_BLOCKCHAINSOFTWAREVERSIONCHECKER_H_ */
