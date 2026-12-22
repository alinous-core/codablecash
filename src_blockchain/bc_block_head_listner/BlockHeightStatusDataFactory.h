/*
 * BlockHeightStatusDataFactory.h
 *
 *  Created on: Dec 22, 2026
 *      Author: iizuka
 */

#ifndef BC_BLOCK_HEAD_LISTNER_BLOCKHEIGHTSTATUSDATAFACTORY_H_
#define BC_BLOCK_HEAD_LISTNER_BLOCKHEIGHTSTATUSDATAFACTORY_H_

#include "btree/AbstractBtreeDataFactory.h"

using namespace alinous;

namespace codablecash {

class BlockHeightStatusDataFactory : public AbstractBtreeDataFactory {
public:
	BlockHeightStatusDataFactory();
	virtual ~BlockHeightStatusDataFactory();

	virtual IBlockObject* makeDataFromBinary(ByteBuffer* in);
	virtual AbstractBtreeDataFactory* copy() const noexcept;
};

} /* namespace codablecash */

#endif /* BC_BLOCK_HEAD_LISTNER_BLOCKHEIGHTSTATUSDATAFACTORY_H_ */
