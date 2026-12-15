/*
 * P2pNodeSyncBuffer.h
 *
 *  Created on: Nov 29, 2026
 *      Author: iizuka
 */

#ifndef BC_P2P_INFO_P2PNODESYNCBUFFER_H_
#define BC_P2P_INFO_P2PNODESYNCBUFFER_H_

#include "base/RawLinkedList.h"
#include "base/ArrayList.h"

using namespace alinous;

namespace codablecash {

class P2pNodeRecord;

class P2pNodeSyncBuffer {
public:
	explicit P2pNodeSyncBuffer(int maxBuffer);
	virtual ~P2pNodeSyncBuffer();

	void add(const P2pNodeRecord* record);

	ArrayList<P2pNodeRecord>* getSyncTargets(int num) const noexcept;

private:
	RawLinkedList<P2pNodeRecord>* list;

	int maxBuffer;
};

} /* namespace codablecash */

#endif /* BC_P2P_INFO_P2PNODESYNCBUFFER_H_ */
