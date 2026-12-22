/*
 * BlockVotingStatus.h
 *
 *  Created on: Dec 21, 2026
 *      Author: iizuka
 */

#ifndef BC_BLOCK_HEAD_LISTNER_BLOCKVOTINGSTATUS_H_
#define BC_BLOCK_HEAD_LISTNER_BLOCKVOTINGSTATUS_H_
#include "base/ArrayList.h"

#include "filestore_block/IBlockObject.h"

namespace alinous {
class SystemTimestamp;
}
using namespace alinous;

namespace codablecash {

class BlockHeaderId;
class VoteBlockTransaction;

class BlockVotingStatus : public IBlockObject {
public:
	BlockVotingStatus(const BlockVotingStatus& inst);
	BlockVotingStatus();
	virtual ~BlockVotingStatus();

	virtual int binarySize() const;
	virtual void toBinary(ByteBuffer* out) const;
	static BlockVotingStatus* fromBinary(ByteBuffer* in);

	virtual IBlockObject* copyData() const noexcept;

private:
	BlockHeaderId* headerId;
	SystemTimestamp* acceptedTm;

	ArrayList<VoteBlockTransaction>* votes;

};

} /* namespace codablecash */

#endif /* BC_BLOCK_HEAD_LISTNER_BLOCKVOTINGSTATUS_H_ */
