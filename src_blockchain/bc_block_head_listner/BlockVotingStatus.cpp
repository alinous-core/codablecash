/*
 * BlockVotingStatus.cpp
 *
 *  Created on: Dec 21, 2026
 *      Author: iizuka
 */

#include "bc_block_head_listner/BlockVotingStatus.h"

#include "bc_block/BlockHeaderId.h"

#include "base_timestamp/SystemTimestamp.h"

#include "bc_finalizer_trx/VoteBlockTransaction.h"

#include "bc_base/BinaryUtils.h"

#include "base/StackRelease.h"

namespace codablecash {

BlockVotingStatus::BlockVotingStatus(const BlockVotingStatus &inst) {
	this->headerId = inst.headerId != nullptr ? dynamic_cast<BlockHeaderId*>(inst.headerId->copyData()) : nullptr;
	this->acceptedTm = inst.acceptedTm != nullptr ? dynamic_cast<SystemTimestamp*>(inst.acceptedTm->copyData()) : nullptr;

	this->votes = new ArrayList<VoteBlockTransaction>();

	int maxLoop = inst.votes->size();
	for(int i = 0 ; i != maxLoop; ++i){
		const VoteBlockTransaction* trx = inst.votes->get(i);

		this->votes->addElement(dynamic_cast<VoteBlockTransaction*>(trx->copyData()));
	}
}

BlockVotingStatus::BlockVotingStatus() {
	this->headerId = nullptr;
	this->acceptedTm = new SystemTimestamp();
	this->votes = new ArrayList<VoteBlockTransaction>();
}

BlockVotingStatus::~BlockVotingStatus() {
	delete this->headerId;
	delete this->acceptedTm;

	this->votes->deleteElements();
	delete this->votes;
}

int BlockVotingStatus::binarySize() const {
	BinaryUtils::checkNotNull(this->headerId);
	BinaryUtils::checkNotNull(this->acceptedTm);

	int total = this->headerId->binarySize();
	total += this->acceptedTm->binarySize();

	int maxLoop = this->votes->size();
	total += sizeof(uint32_t);

	for(int i = 0; i != maxLoop; ++i){
		const VoteBlockTransaction* trx = this->votes->get(i);
		total += trx->binarySize();
	}

	return total;
}

void BlockVotingStatus::toBinary(ByteBuffer *out) const {
	BinaryUtils::checkNotNull(this->headerId);
	BinaryUtils::checkNotNull(this->acceptedTm);

	this->headerId->toBinary(out);
	this->acceptedTm->toBinary(out);

	int maxLoop = this->votes->size();
	out->putInt(maxLoop);

	for(int i = 0; i != maxLoop; ++i){
		const VoteBlockTransaction* trx = this->votes->get(i);
		trx->toBinary(out);
	}
}

BlockVotingStatus* BlockVotingStatus::fromBinary(ByteBuffer *in) {
	BlockVotingStatus* ret = new BlockVotingStatus(); __STP(ret);

	ret->headerId = BlockHeaderId::fromBinary(in);
	ret->acceptedTm = SystemTimestamp::fromBinary(in);

	int maxLoop = in->getInt();
	for(int i = 0; i != maxLoop; ++i){
		AbstractBlockchainTransaction* trx = AbstractBlockchainTransaction::createFromBinary(in);
		VoteBlockTransaction* vote = dynamic_cast<VoteBlockTransaction*>(trx);

		assert(vote != nullptr);

		ret->votes->addElement(vote);
	}

	return __STP_MV(ret);
}

IBlockObject* BlockVotingStatus::copyData() const noexcept {
	return new BlockVotingStatus(*this);
}

} /* namespace codablecash */
