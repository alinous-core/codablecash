/*
 * NodeNotifyActiveSyncCommand.h
 *
 *  Created on: Nov 24, 2026
 *      Author: iizuka
 */

#ifndef BC_P2P_CMD_NETWORK_NODENOTIFYACTIVESYNCCOMMAND_H_
#define BC_P2P_CMD_NETWORK_NODENOTIFYACTIVESYNCCOMMAND_H_

#include "bc_p2p_cmd_network/AbstractNodeNetworkNotifyCommand.h"

namespace codablecash {

class NodeNetworkInfo;

class NodeNotifyActiveSyncCommand : public AbstractNodeNetworkNotifyCommand {
public:
	NodeNotifyActiveSyncCommand(const NodeNotifyActiveSyncCommand& inst);
	NodeNotifyActiveSyncCommand();
	virtual ~NodeNotifyActiveSyncCommand();

	virtual int binarySize() const;
	virtual void toBinary(ByteBuffer* buff) const;
	virtual void fromBinary(ByteBuffer* buff);

	virtual IBlockObject* copyData() const noexcept;

	void setNodeNetInfo(const NodeNetworkInfo* nodeNetInfo) noexcept;


protected:
	virtual ByteBuffer* getSignBinary() const;

	virtual AbstractCommandResponse* executeAsNode(BlockchainNodeHandshake* nodeHandShake, CodablecashNodeInstance* inst, bool suspend) const;

private:
	NodeNetworkInfo* nodeNetInfo;
};

} /* namespace codablecash */

#endif /* BC_P2P_CMD_NETWORK_NODENOTIFYACTIVESYNCCOMMAND_H_ */
