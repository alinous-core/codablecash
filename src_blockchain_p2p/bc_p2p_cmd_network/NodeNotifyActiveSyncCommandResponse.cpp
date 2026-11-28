/*
 * NodeNotifyActiveSyncCommandResponse.cpp
 *
 *  Created on: Nov 26, 2026
 *      Author: iizuka
 */

#include "bc_p2p_cmd_network/NodeNotifyActiveSyncCommandResponse.h"

namespace codablecash {

NodeNotifyActiveSyncCommandResponse::NodeNotifyActiveSyncCommandResponse() : AbstractCommandResponse(TYPE_RES_NODE_NOTIFY_ACTIVE_SYNC) {
	// TODO Auto-generated constructor stub

}

NodeNotifyActiveSyncCommandResponse::~NodeNotifyActiveSyncCommandResponse() {

}

void NodeNotifyActiveSyncCommandResponse::fromBinary(ByteBuffer *buff) {
}

int NodeNotifyActiveSyncCommandResponse::binarySize() const {
}

void NodeNotifyActiveSyncCommandResponse::toBinary(ByteBuffer *buff) const {
}

UnicodeString* NodeNotifyActiveSyncCommandResponse::toString() const noexcept {
}

} /* namespace codablecash */
