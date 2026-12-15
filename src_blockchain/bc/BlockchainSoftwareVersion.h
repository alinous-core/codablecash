/*
 * BlockchainSoftwareVersion.h
 *
 *  Created on: May 5, 2026
 *      Author: iizuka
 */

#ifndef BC_BLOCKCHAINSOFTWAREVERSION_H_
#define BC_BLOCKCHAINSOFTWAREVERSION_H_

#include "bc/SoftwareVersion.h"

namespace codablecash {

class BlockchainSoftwareVersion : public SoftwareVersion {
public:
	static constexpr const uint8_t MAIN_NET{0};
	static constexpr const uint8_t TEST_NET{1};
	static constexpr const uint8_t SIM_NET{2};

	BlockchainSoftwareVersion(const BlockchainSoftwareVersion& inst);
	BlockchainSoftwareVersion(int major, int minor, int patch, uint8_t netType);
	virtual ~BlockchainSoftwareVersion();

	// binary
	virtual int binarySize() const;
	virtual void toBinary(ByteBuffer* out) const;
	static BlockchainSoftwareVersion* createFromBinary(ByteBuffer* in);

	uint8_t getNetType() const noexcept {
		return this->netType;
	}

private:
	uint8_t netType;
};

} /* namespace codablecash */

#endif /* BC_BLOCKCHAINSOFTWAREVERSION_H_ */
