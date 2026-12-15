/*
 * NodeNotifyActiveSyncCommandResponse.h
 *
 *  Created on: Nov 26, 2026
 *      Author: iizuka
 */

#ifndef BC_P2P_CMD_NETWORK_NODENOTIFYACTIVESYNCCOMMANDRESPONSE_H_
#define BC_P2P_CMD_NETWORK_NODENOTIFYACTIVESYNCCOMMANDRESPONSE_H_

#include "pubsub_cmd/AbstractCommandResponse.h"

#include "base/ArrayList.h"

namespace codablecash {

class P2pNodeRecord;

class NodeNotifyActiveSyncCommandResponse : public AbstractCommandResponse {
public:
	NodeNotifyActiveSyncCommandResponse();
	virtual ~NodeNotifyActiveSyncCommandResponse();

	virtual void fromBinary(ByteBuffer* buff);
	virtual int binarySize() const;
	virtual void toBinary(ByteBuffer* buff) const;

	virtual UnicodeString* toString() const noexcept;

	void addAll(const ArrayList<P2pNodeRecord>* inlist) noexcept;

	const ArrayList<P2pNodeRecord>* getRecordList() const noexcept {
		return this->list;
	}

private:
	ArrayList<P2pNodeRecord>* list;
};

} /* namespace codablecash */

#endif /* BC_P2P_CMD_NETWORK_NODENOTIFYACTIVESYNCCOMMANDRESPONSE_H_ */
