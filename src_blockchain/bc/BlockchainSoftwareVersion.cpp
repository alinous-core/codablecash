/*
 * BlockchainSoftwareVersion.cpp
 *
 *  Created on: May 5, 2026
 *      Author: iizuka
 */

#include "bc/BlockchainSoftwareVersion.h"

#include "base_io/ByteBuffer.h"

namespace codablecash {

BlockchainSoftwareVersion::BlockchainSoftwareVersion(const BlockchainSoftwareVersion &inst) : SoftwareVersion(inst) {
	this->netType = inst.netType;
}

BlockchainSoftwareVersion::BlockchainSoftwareVersion(int major, int minor, int patch, uint8_t netType) : SoftwareVersion(major, minor, patch) {
	this->netType = netType;
}

BlockchainSoftwareVersion::~BlockchainSoftwareVersion() {

}

int BlockchainSoftwareVersion::binarySize() const {
	return SoftwareVersion::binarySize() + sizeof(uint8_t);
}

void BlockchainSoftwareVersion::toBinary(ByteBuffer *out) const {
	SoftwareVersion::toBinary(out);

	out->put(this->netType);
}

BlockchainSoftwareVersion* BlockchainSoftwareVersion::createFromBinary(ByteBuffer *in) {
	uint8_t major = in->get();
	uint8_t minor = in->get();
	uint8_t pathch = in->get();

	uint8_t netType = in->get();

	return new BlockchainSoftwareVersion(major, minor, pathch, netType);
}

} /* namespace codablecash */
