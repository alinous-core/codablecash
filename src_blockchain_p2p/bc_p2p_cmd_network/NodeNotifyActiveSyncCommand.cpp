/*
 * NodeNotifyActiveSyncCommand.cpp
 *
 *  Created on: Nov 24, 2026
 *      Author: iizuka
 */

#include "bc_p2p_cmd_network/NodeNotifyActiveSyncCommand.h"
#include "bc_p2p_cmd_network/NodeNetworkInfo.h"
#include "bc_p2p_cmd_network/NodeNotifyActiveSyncCommandResponse.h"

#include "bc_p2p_processor/P2pRequestProcessor.h"

#include "bc/CodablecashNodeInstance.h"

#include "pubsub/CommandSubscriber.h"

#include "ipconnect/ClientConnectionSourceDescriptor.h"
#include "ipconnect/IClientSocket.h"

#include "base/StackRelease.h"

#include "bc_base/BinaryUtils.h"

#include "bc_network/NodeIdentifier.h"

namespace codablecash {

NodeNotifyActiveSyncCommand::NodeNotifyActiveSyncCommand(const NodeNotifyActiveSyncCommand &inst) : AbstractNodeNetworkNotifyCommand(inst) {
	this->nodeNetInfo = inst.nodeNetInfo != nullptr ? new NodeNetworkInfo(*inst.nodeNetInfo) : nullptr;
}

NodeNotifyActiveSyncCommand::NodeNotifyActiveSyncCommand() : AbstractNodeNetworkNotifyCommand(TYPE_NODE_NOTIFY_ACTIVE_SYNC_COMMAND) {
	this->nodeNetInfo = nullptr;
}

NodeNotifyActiveSyncCommand::~NodeNotifyActiveSyncCommand() {
	delete this->nodeNetInfo;
}

int NodeNotifyActiveSyncCommand::binarySize() const {
	BinaryUtils::checkNotNull(this->nodeNetInfo);

	int total = AbstractNodeNetworkNotifyCommand::binarySize();

	total += this->nodeNetInfo->binarySize();

	return total;
}

void NodeNotifyActiveSyncCommand::toBinary(ByteBuffer *buff) const {
	BinaryUtils::checkNotNull(this->nodeNetInfo);

	AbstractNodeNetworkNotifyCommand::toBinary(buff);

	this->nodeNetInfo->toBinary(buff);
}

void NodeNotifyActiveSyncCommand::fromBinary(ByteBuffer *buff) {
	AbstractNodeNetworkNotifyCommand::fromBinary(buff);

	this->nodeNetInfo = NodeNetworkInfo::fromBinary(buff);
}

ByteBuffer* NodeNotifyActiveSyncCommand::getSignBinary() const {
	BinaryUtils::checkNotNull(this->nodeNetInfo);

	int total = this->nodeId->binarySize();
	total += this->nodeNetInfo->binarySize();

	ByteBuffer* buff = ByteBuffer::allocateWithEndian(total, true);
	this->nodeId->toBinary(buff);
	this->nodeNetInfo->toBinary(buff);

	return buff;
}

AbstractCommandResponse* NodeNotifyActiveSyncCommand::executeAsNode(BlockchainNodeHandshake *nodeHandShake, CodablecashNodeInstance *inst, bool suspend) const {
	P2pRequestProcessor* processer = inst->getP2pRequestProcessor();

	IClientSocket* con = this->subscriber->getSocket();
	ClientConnectionSourceDescriptor* conDesc = con->getConnectionSourceDescriptor();
	const UnicodeString* hostIp = conDesc->getHost();

	this->nodeNetInfo->setHost(hostIp); // override

	NetworkInfoProcessor* netInfoProcessor = processer->getNetworkInfoProcessor();
	P2pNodeDnsManager* DnsManager = processer->getP2pDnsManager();

	// TODO watch LoginPubSubCommand
	NodeNotifyActiveSyncCommandResponse* response = new NodeNotifyActiveSyncCommandResponse(); __STP(response);

	return __STP_MV(response);
}

IBlockObject* NodeNotifyActiveSyncCommand::copyData() const noexcept {
	return new NodeNotifyActiveSyncCommand(*this);
}

void NodeNotifyActiveSyncCommand::setNodeNetInfo(const NodeNetworkInfo *nodeNetInfo) noexcept {
	delete this->nodeNetInfo;
	this->nodeNetInfo = new NodeNetworkInfo(*nodeNetInfo);
}

} /* namespace codablecash */
