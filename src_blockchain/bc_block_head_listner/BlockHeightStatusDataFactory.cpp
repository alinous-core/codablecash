/*
 * BlockHeightStatusDataFactory.cpp
 *
 *  Created on: Dec 22, 2026
 *      Author: iizuka
 */

#include "bc_block_head_listner/BlockHeightStatusDataFactory.h"
#include "bc_block_head_listner/BlockHeightStatus.h"

namespace codablecash {

BlockHeightStatusDataFactory::BlockHeightStatusDataFactory() {

}

BlockHeightStatusDataFactory::~BlockHeightStatusDataFactory() {

}

IBlockObject* BlockHeightStatusDataFactory::makeDataFromBinary(ByteBuffer *in) {
	return BlockHeightStatus::fromBinary(in);
}

AbstractBtreeDataFactory* BlockHeightStatusDataFactory::copy() const noexcept {
	return new BlockHeightStatusDataFactory();
}

} /* namespace codablecash */
