/*
 * P2pNodeRecord.h
 *
 *  Created on: 2023/08/11
 *      Author: iizuka
 */

#ifndef BC_P2P_INFO_P2PNODERECORD_H_
#define BC_P2P_INFO_P2PNODERECORD_H_

#include <cstdint>

#include "base/ArrayList.h"

#include "filestore_block/IBlockObject.h"

namespace alinous {
class UnicodeString;
}
using namespace alinous;

namespace codablecash {

class NodeIdentifier;
class P2PZoneConnectionInfo;
class BlockchainSoftwareVersion;
class NodeNetworkInfo;

class P2pNodeRecord : public IBlockObject {
public:
	static const constexpr int TCP_IP_V4{1};
	static const constexpr int TCP_IP_V6{2};

	static P2pNodeRecord* createIpV6Record(uint16_t zone, const NodeIdentifier* nodeId, const UnicodeString*canonicalName, const wchar_t* host, int port, const BlockchainSoftwareVersion* version);
	static P2pNodeRecord* createIpV6Record(uint16_t zone, const NodeIdentifier* nodeId, const UnicodeString*canonicalName, const UnicodeString* host, int port, const BlockchainSoftwareVersion* version);
	static P2pNodeRecord* createIpV4Record(uint16_t zone, const NodeIdentifier* nodeId, const UnicodeString*canonicalName, const UnicodeString* host, int port, const BlockchainSoftwareVersion* version);

	P2pNodeRecord(const P2pNodeRecord& inst);
	P2pNodeRecord();
	virtual ~P2pNodeRecord();

	virtual int binarySize() const;
	virtual void toBinary(ByteBuffer* out) const;
	static P2pNodeRecord* fromBinary(ByteBuffer* in);

	virtual IBlockObject* copyData() const noexcept;

	void setNodeId(const NodeIdentifier* nodeId);
	void setCanonicalName(const UnicodeString* cname);
	void setProtocol(int protocol);
	void setAddress(const UnicodeString* host, int port);
	void setPort(int port);

	void setVersion(const BlockchainSoftwareVersion* version);

	uint16_t getZone() const noexcept {
		return this->zone;
	}
	void setZone(uint16_t zone) noexcept {
		this->zone = zone;
	}
	const UnicodeString* getHost() const noexcept {
		return this->host;
	}
	int getPort() const noexcept {
		return this->port;
	}
	const NodeIdentifier* getNodeIdentifier() const noexcept {
		return this->nodeId;
	}
	const UnicodeString* getCanonicalName() const noexcept {
		return this->canonicalName;
	}
	int getProtocol() const noexcept {
		return this->protocol;
	}

	uint64_t getCreatedTime() const noexcept {
		return this->createdTime;
	}
	void setCreatedTime(uint64_t tm) noexcept {
		this->createdTime = tm;
	}

	uint64_t getLastUpdatedTime() const noexcept {
		return this->lastUpdatedTime;
	}
	void setLastUpdatedTime(uint64_t tm){
		this->lastUpdatedTime = tm;
	}

	const BlockchainSoftwareVersion* getVersion() const noexcept {
		return this->version;
	}

	void updateLastupdatedTime() noexcept;

	UnicodeString* toString() const noexcept;

	bool nodeIdEquals(const P2pNodeRecord* rec) const noexcept;
	bool addressEquals(const P2pNodeRecord* rec) const noexcept;

	NodeNetworkInfo* toP2pNodeRecord() const noexcept;

private:
	uint16_t zone;
	NodeIdentifier* nodeId;
	UnicodeString* canonicalName;

	int protocol;
	UnicodeString* host;
	uint32_t port;

	uint64_t lastUpdatedTime;
	uint64_t createdTime;

	// version
	BlockchainSoftwareVersion* version;
};

} /* namespace codablecash */

#endif /* BC_P2P_INFO_P2PNODERECORD_H_ */
