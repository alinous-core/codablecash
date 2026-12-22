/*
 * BlockHeightStatus.cpp
 *
 *  Created on: Dec 21, 2026
 *      Author: iizuka
 */

#include "bc_block_head_listner/BlockHeightStatus.h"
#include "bc_block_head_listner/BlockVotingStatus.h"

#include "base/StackRelease.h"

namespace codablecash {

BlockHeightStatus::BlockHeightStatus(const BlockHeightStatus &inst) {
	this->list = new ArrayList<BlockVotingStatus>();

	int maxLoop = inst.list->size();
	for(int i = 0; i != maxLoop; ++i){
		const BlockVotingStatus* status = inst.list->get(i);

		this->list->addElement(dynamic_cast<BlockVotingStatus*>(status->copyData()));
	}
}

BlockHeightStatus::BlockHeightStatus() {
	this->list = new ArrayList<BlockVotingStatus>();
}

BlockHeightStatus::~BlockHeightStatus() {
	this->list->deleteElements();
	delete this->list;
}

int BlockHeightStatus::binarySize() const {
	int total = sizeof(uint32_t);

	int maxLoop = this->list->size();
	for(int i = 0; i != maxLoop; ++i){
		const BlockVotingStatus* status = this->list->get(i);
		total += status->binarySize();
	}

	return total;
}

void BlockHeightStatus::toBinary(ByteBuffer *out) const {
	int maxLoop = this->list->size();
	out->putInt(maxLoop);

	for(int i = 0; i != maxLoop; ++i){
		const BlockVotingStatus* status = this->list->get(i);
		status->toBinary(out);
	}
}

BlockHeightStatus* BlockHeightStatus::fromBinary(ByteBuffer *in) {
	BlockHeightStatus* inst = new BlockHeightStatus(); __STP(inst);

	int maxLoop = in->getInt();
	for(int i = 0; i != maxLoop; ++i){
		BlockVotingStatus* status = BlockVotingStatus::fromBinary(in);
		inst->list->addElement(status);
	}

	return __STP_MV(inst);
}

IBlockObject* BlockHeightStatus::copyData() const noexcept {
	return new BlockHeightStatus(*this);
}

} /* namespace codablecash */
