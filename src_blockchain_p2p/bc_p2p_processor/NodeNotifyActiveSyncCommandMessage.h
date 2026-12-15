/*
 * NodeNotifyActiveSyncCommandMessage.h
 *
 *  Created on: Dec 1, 2026
 *      Author: iizuka
 */

#ifndef BC_P2P_PROCESSOR_NODENOTIFYACTIVESYNCCOMMANDMESSAGE_H_
#define BC_P2P_PROCESSOR_NODENOTIFYACTIVESYNCCOMMANDMESSAGE_H_

#include "bc_p2p_processor/AbstractNetworkTransferCommandMessage.h"

namespace codablecash {

class NodeIdentifier;
class NodeNotifyActiveSyncCommand;

class NodeNotifyActiveSyncCommandMessage : public AbstractNetworkTransferCommandMessage {
public:
	NodeNotifyActiveSyncCommandMessage(const NodeIdentifier *nodeId, const NodeNotifyActiveSyncCommand *command);
	virtual ~NodeNotifyActiveSyncCommandMessage();

	virtual void execute(ICommandParameter* param);

private:
	NodeIdentifier *nodeId;
	NodeNotifyActiveSyncCommand *command;
};

} /* namespace codablecash */

#endif /* BC_P2P_PROCESSOR_NODENOTIFYACTIVESYNCCOMMANDMESSAGE_H_ */
