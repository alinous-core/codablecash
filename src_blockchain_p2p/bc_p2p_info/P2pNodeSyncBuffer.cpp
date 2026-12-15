/*
 * P2pNodeSyncBuffer.cpp
 *
 *  Created on: Nov 29, 2026
 *      Author: iizuka
 */

#include "bc_p2p_info/P2pNodeSyncBuffer.h"
#include "bc_p2p_info/P2pNodeRecord.h"

#include "base/RawLinkedList.h"


namespace codablecash {

P2pNodeSyncBuffer::P2pNodeSyncBuffer(int maxBuffer) {
	this->maxBuffer = maxBuffer;
	this->list = new RawLinkedList<P2pNodeRecord>();
}

P2pNodeSyncBuffer::~P2pNodeSyncBuffer() {

	RawLinkedList<P2pNodeRecord>::Iterator it = this->list->iterator();
	while(it.hasNext()){
		P2pNodeRecord* record = it.next();
		delete record;
	}
	delete this->list;
}

void P2pNodeSyncBuffer::add(const P2pNodeRecord *record) {
	// check exists
	{
		RawLinkedList<P2pNodeRecord>::Iterator it = this->list->iterator();
		while(it.hasNext()){
			RawLinkedList<P2pNodeRecord>::Element* element = it.nextElement();
			P2pNodeRecord* rec = element->data;

			if(record->nodeIdEquals(rec)){
				rec->setLastUpdatedTime(record->getLastUpdatedTime());
				rec->setCreatedTime(record->getCreatedTime());

				rec->setCanonicalName(record->getCanonicalName());

				rec->setZone(record->getZone());
				rec->setProtocol(record->getProtocol());
				rec->setAddress(record->getHost(), record->getPort());

				rec->setVersion(record->getVersion());

				this->list->moveElementToTop(element);
				return;
			}
		}
	}

	// newly add
	this->list->add(0, new P2pNodeRecord(*record));

	// remove unused buffer
	{
		int size = this->list->size();
		if(size > this->maxBuffer){
			int maxLoop = size - this->maxBuffer;
			for(int i = 0; i != maxLoop; ++i){
				RawLinkedList<P2pNodeRecord>::Element* last = this->list->getLastElement();

				delete last->data;
				this->list->remove(last);
			}
		}
	}
}

ArrayList<P2pNodeRecord>* P2pNodeSyncBuffer::getSyncTargets(int num) const noexcept {
	ArrayList<P2pNodeRecord>* ret = new ArrayList<P2pNodeRecord>();

	int size = this->list->size();
	int maxLoop = size < num ? size : num;

	int i = 0;
	RawLinkedList<P2pNodeRecord>::Iterator it = this->list->iterator();
	while(it.hasNext() && i < maxLoop){
		const P2pNodeRecord* record = it.next();

		ret->addElement(new P2pNodeRecord(*record));
		i++;
	}

	return ret;
}

} /* namespace codablecash */
