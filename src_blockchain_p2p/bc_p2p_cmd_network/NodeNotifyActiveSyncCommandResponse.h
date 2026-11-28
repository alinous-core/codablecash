/*
 * NodeNotifyActiveSyncCommandResponse.h
 *
 *  Created on: Nov 26, 2026
 *      Author: iizuka
 */

#ifndef BC_P2P_CMD_NETWORK_NODENOTIFYACTIVESYNCCOMMANDRESPONSE_H_
#define BC_P2P_CMD_NETWORK_NODENOTIFYACTIVESYNCCOMMANDRESPONSE_H_

#include "pubsub_cmd/AbstractCommandResponse.h"

namespace codablecash {

class NodeNotifyActiveSyncCommandResponse : public AbstractCommandResponse {
public:
	NodeNotifyActiveSyncCommandResponse();
	virtual ~NodeNotifyActiveSyncCommandResponse();

	virtual void fromBinary(ByteBuffer* buff);
	virtual int binarySize() const;
	virtual void toBinary(ByteBuffer* buff) const;

	virtual UnicodeString* toString() const noexcept;
};

} /* namespace codablecash */

#endif /* BC_P2P_CMD_NETWORK_NODENOTIFYACTIVESYNCCOMMANDRESPONSE_H_ */
