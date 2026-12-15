/*
 * NodeNotifyActiveSyncCommandResponse.cpp
 *
 *  Created on: Nov 26, 2026
 *      Author: iizuka
 */

#include "bc_p2p_cmd_network/NodeNotifyActiveSyncCommandResponse.h"

#include "bc_p2p_info/P2pNodeRecord.h"

#include "base/StackRelease.h"

#include "bc_network/NodeIdentifier.h"


namespace codablecash {

NodeNotifyActiveSyncCommandResponse::NodeNotifyActiveSyncCommandResponse() : AbstractCommandResponse(TYPE_RES_NODE_NOTIFY_ACTIVE_SYNC) {
	this->list = new ArrayList<P2pNodeRecord>();
}

NodeNotifyActiveSyncCommandResponse::~NodeNotifyActiveSyncCommandResponse() {
	this->list->deleteElements();
}

int NodeNotifyActiveSyncCommandResponse::binarySize() const {
	int total = sizeof(this->type);

	int maxLoop = this->list->size();
	total += sizeof(int32_t);

	for(int i = 0; i != maxLoop; ++i){
		P2pNodeRecord* record = this->list->get(i);

		total += record->binarySize();
	}

	return total;
}

void NodeNotifyActiveSyncCommandResponse::toBinary(ByteBuffer *buff) const {
	buff->putInt(this->type);

	int maxLoop = this->list->size();
	buff->putInt(maxLoop);

	for(int i = 0; i != maxLoop; ++i){
		P2pNodeRecord* record = this->list->get(i);

		record->toBinary(buff);
	}
}

void NodeNotifyActiveSyncCommandResponse::fromBinary(ByteBuffer *buff) {
	int maxLoop = buff->getInt();
	for(int i = 0; i != maxLoop; ++i){
		P2pNodeRecord* record = P2pNodeRecord::fromBinary(buff);
		this->list->addElement(record);
	}
}

UnicodeString* NodeNotifyActiveSyncCommandResponse::toString() const noexcept {
	UnicodeString* res = new UnicodeString(L""); __STP(res);

	int maxLoop = this->list->size();
	for(int i = 0; i != maxLoop; ++i){
		P2pNodeRecord* record = this->list->get(i);

		if(i != 0){
			res->append(L" ,");
		}

		{
			const NodeIdentifier* nodeId = record->getNodeIdentifier();
			UnicodeString* strNodeId = nodeId->toString(); __STP(strNodeId);
			res->append(strNodeId);
		}
	}


	return __STP_MV(res);
}

void NodeNotifyActiveSyncCommandResponse::addAll(const ArrayList<P2pNodeRecord> *inlist) noexcept {
	int maxLoop = inlist->size();
	for(int i = 0; i != maxLoop; ++i){
		const P2pNodeRecord* record = inlist->get(i);
		this->list->addElement(new P2pNodeRecord(*record));
	}
}

} /* namespace codablecash */
