/*
 * BlockHeightStatus.h
 *
 *  Created on: Dec 21, 2026
 *      Author: iizuka
 */

#ifndef BC_BLOCK_HEAD_LISTNER_BLOCKHEIGHTSTATUS_H_
#define BC_BLOCK_HEAD_LISTNER_BLOCKHEIGHTSTATUS_H_

#include "base/ArrayList.h"

#include "filestore_block/IBlockObject.h"

using namespace  alinous;

namespace codablecash {

class BlockVotingStatus;

class BlockHeightStatus : public IBlockObject {
public:
	BlockHeightStatus(const BlockHeightStatus& inst);
	BlockHeightStatus();
	virtual ~BlockHeightStatus();

	virtual int binarySize() const;
	virtual void toBinary(ByteBuffer* out) const;
	static BlockHeightStatus* fromBinary(ByteBuffer* in);

	virtual IBlockObject* copyData() const noexcept;

private:
	ArrayList<BlockVotingStatus>* list;
};

} /* namespace codablecash */

#endif /* BC_BLOCK_HEAD_LISTNER_BLOCKHEIGHTSTATUS_H_ */
