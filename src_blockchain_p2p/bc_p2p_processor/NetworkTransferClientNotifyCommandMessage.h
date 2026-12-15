/*
 * NetworkTransferClientNotifyCommand.h
 *
 *  Created on: 2023/10/07
 *      Author: iizuka
 */

#ifndef BC_P2P_PROCESSOR_NETWORKTRANSFERCLIENTNOTIFYCOMMANDMESSAGE_H_
#define BC_P2P_PROCESSOR_NETWORKTRANSFERCLIENTNOTIFYCOMMANDMESSAGE_H_

#include "bc_p2p_processor/AbstractNetworkTransferCommandMessage.h"

namespace codablecash {

class NodeIdentifier;
class AbstractClientNotifyCommand;

class NetworkTransferClientNotifyCommandMessage : public AbstractNetworkTransferCommandMessage {
public:
	NetworkTransferClientNotifyCommandMessage(const NodeIdentifier *nodeId, const AbstractClientNotifyCommand *command);
	virtual ~NetworkTransferClientNotifyCommandMessage();

	virtual void execute(ICommandParameter* param);

private:
	NodeIdentifier *nodeId; // destination
	AbstractClientNotifyCommand *command;
};

} /* namespace codablecash */

#endif /* BC_P2P_PROCESSOR_NETWORKTRANSFERCLIENTNOTIFYCOMMANDMESSAGE_H_ */
