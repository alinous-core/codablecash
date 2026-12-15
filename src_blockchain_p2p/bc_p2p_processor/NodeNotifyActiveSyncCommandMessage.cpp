/*
 * NodeNotifyActiveSyncCommandMessage.cpp
 *
 *  Created on: Dec 1, 2026
 *      Author: iizuka
 */

#include "bc_p2p_processor/NodeNotifyActiveSyncCommandMessage.h"
#include "bc_p2p_processor/P2pRequestProcessor.h"
#include "bc_p2p_processor/NetworkInfoProcessor.h"

#include "bc/ISystemLogger.h"

#include "bc_network/NodeIdentifier.h"

#include "bc_p2p/BlockchainNodeHandshake.h"
#include "bc_p2p/StackHandshakeReleaser.h"
#include "bc_p2p/BlochchainP2pManager.h"
#include "bc_p2p/BlockchainNodeHandshakeException.h"

#include "bc_p2p_cmd_network/NodeNotifyActiveSyncCommand.h"
#include "bc_p2p_cmd_network/NodeNotifyActiveSyncCommandResponse.h"

#include "bc/ExceptionThrower.h"

#include "base/StackRelease.h"

#include "pubsub_cmd/AbstractCommandResponse.h"


namespace codablecash {

NodeNotifyActiveSyncCommandMessage::NodeNotifyActiveSyncCommandMessage(const NodeIdentifier *nodeId, const NodeNotifyActiveSyncCommand *command) {
	this->nodeId = dynamic_cast<NodeIdentifier*>(nodeId->copyData());
	this->command = dynamic_cast<NodeNotifyActiveSyncCommand*>(command->copyData());
}

NodeNotifyActiveSyncCommandMessage::~NodeNotifyActiveSyncCommandMessage() {
	delete this->nodeId;
	delete this->command;
}

void NodeNotifyActiveSyncCommandMessage::execute(ICommandParameter *param) {
	P2pRequestProcessor* processor = dynamic_cast<P2pRequestProcessor*>(param);
	ISystemLogger* logger = processor->getLogger();

	BlochchainP2pManager* p2pManager = processor->getBlochchainP2pManager();

	BlockchainNodeHandshake* handshake = p2pManager->getNodeHandshakeByNodeId(this->nodeId);
	StackHandshakeReleaser __releaser(handshake);

	// exception handshake
	ExceptionThrower<BlockchainNodeHandshakeException>::throwExceptionIfCondition(handshake == nullptr, L"Node connection has alrealy closed.", __FILE__, __LINE__);

	AbstractCommandResponse* response = handshake->sendCommnad(this->command); __STP(response);

	if(response != nullptr){
		UnicodeString* message = response->toString(); __STP(message);

		logger->debugLog(ISystemLogger::DEBUG_POOL_TRANSFER_RESPONSE, message, __FILE__, __LINE__);
	}

	NodeNotifyActiveSyncCommandResponse* syncResponse = dynamic_cast<NodeNotifyActiveSyncCommandResponse*>(response);
	if(syncResponse != nullptr){
		const ArrayList<P2pNodeRecord>* list = syncResponse->getRecordList();

		NetworkInfoProcessor* infoProcessor = processor->getNetworkInfoProcessor();
		infoProcessor->requestDnsListCheck(list);
	}
}

} /* namespace codablecash */
