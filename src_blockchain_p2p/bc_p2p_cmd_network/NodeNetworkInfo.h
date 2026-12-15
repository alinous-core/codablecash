/*
 * NodeHostory.h
 *
 *  Created on: 2024/05/01
 *      Author: iizuka
 */

#ifndef BC_P2P_CMD_NODE_CONSENSUS_NODENETWORKINFO_H_
#define BC_P2P_CMD_NODE_CONSENSUS_NODENETWORKINFO_H_

#include <cstdint>

namespace alinous {
class UnicodeString;
class SystemTimestamp;
class ByteBuffer;
}
using namespace alinous;

namespace codablecash {

class NodeIdentifier;
class IClientSocket;
class P2pNodeRecord;
class BlockchainSoftwareVersion;

class NodeNetworkInfo {
public:
	NodeNetworkInfo(const NodeNetworkInfo& inst);
	NodeNetworkInfo(uint16_t zone, const NodeIdentifier* nodeId, const SystemTimestamp *timestamp, int protocol, const UnicodeString* host, uint32_t port, const BlockchainSoftwareVersion* version);
	virtual ~NodeNetworkInfo();

	int binarySize() const;
	void toBinary(ByteBuffer* buff) const;
	static NodeNetworkInfo* fromBinary(ByteBuffer* buff);

	void setCanonicalName(const UnicodeString* str) noexcept;

	void setTimestamp(const SystemTimestamp* tm) noexcept;
	const SystemTimestamp* getTimestamp() const noexcept {
		return this->timestamp;
	}

	const NodeIdentifier* getNodeIdentifier() const noexcept {
		return this->nodeId;
	}

	const UnicodeString* getHost() const noexcept {
		return this->host;
	}
	void setHost(const UnicodeString* host) noexcept;

	IClientSocket* getConnection();

	P2pNodeRecord* toP2pNodeRecord() const noexcept;

	const BlockchainSoftwareVersion* getVersion() const noexcept {
		return this->version;
	}



private:
	/***
	 * Refer P2pNodeRecord class
	 */
	uint16_t zone;
	NodeIdentifier* nodeId;
	UnicodeString* canonicalName;
	SystemTimestamp* timestamp;

	/**
	 * defined at P2pNodeRecord
	 * 	static const constexpr int TCP_IP_V4{1};
	 *  static const constexpr int TCP_IP_V6{2};
	 */
	int protocol;
	UnicodeString* host;
	uint32_t port;

	// version
	BlockchainSoftwareVersion* version;

};

} /* namespace codablecash */

#endif /* BC_P2P_CMD_NODE_CONSENSUS_NODENETWORKINFO_H_ */
