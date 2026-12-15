/*
 * NetworkTransferProcessor.cpp
 *
 *  Created on: 2023/09/05
 *      Author: iizuka
 */

#include "bc_p2p_processor/NetworkTransferProcessor.h"

#include "procesor_multi/MultipleCommandProcessor.h"

#include "bc_p2p_processor/P2pRequestProcessor.h"
#include "bc_p2p_processor/NetworkTransferNodeCommand.h"
#include "bc_p2p_processor/NetworkTransferClientNotifyCommandMessage.h"
#include "bc_p2p_processor/NodeNotifyActiveSyncCommandMessage.h"

#include "bc/ISystemLogger.h"

#include "base/UnicodeString.h"


namespace codablecash {

NetworkTransferProcessor::NetworkTransferProcessor(P2pRequestProcessor* processor, int numThreads, ISystemLogger* logger) {
	this->processor = processor;
	this->numThreads = numThreads;
	this->logger = logger;

	this->executor = nullptr;

	this->serial = 0;
}

NetworkTransferProcessor::~NetworkTransferProcessor() {
	shutdown();
}

void NetworkTransferProcessor::start() {
	if(this->executor == nullptr){
		UnicodeString name(L"");

		const UnicodeString* nodeName = this->processor->getNodeName();
		if(nodeName != nullptr){
			name.append(nodeName);
			name.append(L"_");
		}
		name.append(THREAD_NAME);

		this->executor = new MultipleCommandProcessor(this->processor, this->numThreads, this->logger, &name);
		this->executor->start();
	}
}

void NetworkTransferProcessor::shutdown() {
	if(this->executor != nullptr){
		this->executor->shutdown();
		delete this->executor;
		this->executor = nullptr;
	}
}

void NetworkTransferProcessor::reserveTransfer(const NodeIdentifier *nodeId, const AbstractNodeCommand *command) {
	NetworkTransferNodeCommand* messageCommnad = new NetworkTransferNodeCommand(nodeId, command);

	int num = this->serial % this->executor->size();
	this->serial++;

	this->executor->addCommandMessage(messageCommnad, num);
}

void NetworkTransferProcessor::reserveTransferHighPriority(const NodeIdentifier *nodeId, const AbstractNodeCommand *command) {
	NetworkTransferNodeCommand* messageCommnad = new NetworkTransferNodeCommand(nodeId, command);

	int num = this->serial % this->executor->size();
	this->serial++;

	this->executor->addCommandMessageFirst(messageCommnad, num);
}

void NetworkTransferProcessor::reserveClientNotifyTransfer(const NodeIdentifier *nodeId, const AbstractClientNotifyCommand *command) {
	NetworkTransferClientNotifyCommandMessage* messageCommnad = new NetworkTransferClientNotifyCommandMessage(nodeId, command);

	int num = this->serial % this->executor->size();
	this->serial++;

	this->executor->addCommandMessage(messageCommnad, num);
}

void NetworkTransferProcessor::reserveNodeSyncCommandTransfer(const NodeIdentifier *nodeId, const NodeNotifyActiveSyncCommand *command) {
	NodeNotifyActiveSyncCommandMessage* messageCommnad = new NodeNotifyActiveSyncCommandMessage(nodeId, command);

	int num = this->serial % this->executor->size();
	this->serial++;

	this->executor->addCommandMessage(messageCommnad, num);
}

} /* namespace codablecash */
