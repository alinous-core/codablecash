/*
 * NodeHostory.cpp
 *
 *  Created on: 2024/05/01
 *      Author: iizuka
 */

#include "bc_network/NodeIdentifier.h"

#include "base/UnicodeString.h"
#include "base/StackRelease.h"

#include "base_timestamp/SystemTimestamp.h"

#include "bc_base/BinaryUtils.h"
#include "bc_p2p_cmd_network/NodeNetworkInfo.h"

#include "bc_p2p_info/P2pNodeRecord.h"

#include "ipconnect/IpV4ClientConnection.h"
#include "ipconnect/IpV6ClientConnection.h"

#include "bc/ExceptionThrower.h"
#include "bc/BlockchainSoftwareVersion.h"

#include "ipconnect/UnexpectedProtocolException.h"



namespace codablecash {


NodeNetworkInfo::NodeNetworkInfo(const NodeNetworkInfo &inst) {
	this->zone = inst.zone;
	this->nodeId = inst.nodeId != nullptr ? dynamic_cast<NodeIdentifier*>(inst.nodeId->copyData()) : nullptr;
	this->canonicalName = inst.canonicalName != nullptr ? new UnicodeString(inst.canonicalName) : nullptr;

	this->timestamp = inst.timestamp != nullptr ? dynamic_cast<SystemTimestamp*>(inst.timestamp->copyData()) : nullptr;

	this->protocol = inst.protocol;
	this->host = new UnicodeString(inst.host);
	this->port = inst.port;

	this->version = inst.version != nullptr ? new BlockchainSoftwareVersion(*inst.version) : nullptr;
}

NodeNetworkInfo::NodeNetworkInfo(uint16_t zone, const NodeIdentifier* nodeId,  const SystemTimestamp *timestamp, int protocol, const UnicodeString* host, uint32_t port, const BlockchainSoftwareVersion* version) {
	this->zone = zone;
	this->nodeId = dynamic_cast<NodeIdentifier*>(nodeId->copyData());
	this->canonicalName = nullptr;
	this->timestamp = new SystemTimestamp(*timestamp);

	this->protocol = protocol;
	this->host = host != nullptr ? new UnicodeString(*host) : new UnicodeString(L"");
	this->port = port;

	this->version = version != nullptr ? new BlockchainSoftwareVersion(*version) : nullptr;
}

NodeNetworkInfo::~NodeNetworkInfo() {
	delete this->nodeId;
	delete this->canonicalName;
	delete this->timestamp;

	delete this->host;

	delete this->version;
}

void NodeNetworkInfo::setCanonicalName(const UnicodeString *str) noexcept {
	delete this->canonicalName;
	this->canonicalName = str != nullptr ? new UnicodeString(str) : nullptr;
}

int NodeNetworkInfo::binarySize() const {
	BinaryUtils::checkNotNull(this->nodeId);
	BinaryUtils::checkNotNull(this->timestamp);
	BinaryUtils::checkNotNull(this->host);
	BinaryUtils::checkNotNull(this->version);

	int total = sizeof(uint16_t); // zone
	total += this->nodeId->binarySize();

	total += sizeof(uint8_t);
	if(this->canonicalName != nullptr){
		total += BinaryUtils::stringSize(this->canonicalName);
	}

	total += this->timestamp->binarySize();

	total += sizeof(uint16_t); // protocol
	total += BinaryUtils::stringSize(this->host);
	total += sizeof(uint32_t); // port

	total += this->version->binarySize();

	return total;
}

void NodeNetworkInfo::toBinary(ByteBuffer *buff) const {
	BinaryUtils::checkNotNull(this->nodeId);
	BinaryUtils::checkNotNull(this->timestamp);
	BinaryUtils::checkNotNull(this->host);
	BinaryUtils::checkNotNull(this->version);

	buff->putShort(this->zone);
	this->nodeId->toBinary(buff);

	uint8_t bl = (this->canonicalName != nullptr) ? 1 : 0;
	buff->put(bl);
	if(bl > 0){
		BinaryUtils::putString(buff, this->canonicalName);
	}

	this->timestamp->toBinary(buff);

	buff->putShort(this->protocol);
	BinaryUtils::putString(buff, this->host);
	buff->putInt(this->port);

	this->version->toBinary(buff);
}

NodeNetworkInfo* NodeNetworkInfo::fromBinary(ByteBuffer *buff) {
	uint16_t zone = buff->getShort();
	NodeIdentifier* nodeId = NodeIdentifier::fromBinary(buff); __STP(nodeId);

	UnicodeString* canonicalName = nullptr;
	uint8_t bl = buff->get();
	if(bl > 0){
		canonicalName = BinaryUtils::getString(buff);
	}
	__STP(canonicalName);

	SystemTimestamp* timestamp = SystemTimestamp::fromBinary(buff); __STP(timestamp);

	int protocol = buff->getShort();
	UnicodeString* host = BinaryUtils::getString(buff); __STP(host);
	uint32_t port = buff->getInt();

	BlockchainSoftwareVersion* version = BlockchainSoftwareVersion::createFromBinary(buff); __STP(version);
	BinaryUtils::checkNotNull(version);

	NodeNetworkInfo* inst = new NodeNetworkInfo(zone, nodeId, timestamp, protocol, host, port, version);
	inst->setTimestamp(timestamp);
	inst->setCanonicalName(canonicalName);

	return inst;
}

void NodeNetworkInfo::setTimestamp(const SystemTimestamp *tm) noexcept {
	delete this->timestamp;
	this->timestamp = dynamic_cast<SystemTimestamp*>(tm->copyData());
}

IClientSocket* NodeNetworkInfo::getConnection() {
	IClientSocket* con = nullptr;

	if(this->protocol == P2pNodeRecord::TCP_IP_V4){
		con = new IpV4ClientConnection();
	}
	else if(this->protocol == P2pNodeRecord::TCP_IP_V6){
		con = new IpV6ClientConnection();
	}
	__STP(con);

	ExceptionThrower<UnexpectedProtocolException>::throwExceptionIfCondition(con == nullptr, L"Unsupported Protocol", __FILE__, __LINE__);

	con->connect(this->host, this->port);

	return __STP_MV(con);
}

P2pNodeRecord* NodeNetworkInfo::toP2pNodeRecord() const noexcept {
	P2pNodeRecord* record = nullptr;

	if(this->protocol == P2pNodeRecord::TCP_IP_V4){
		record = P2pNodeRecord::createIpV4Record(this->zone, this->nodeId, this->canonicalName, this->host, this->port, this->version);
	}else{
		record = P2pNodeRecord::createIpV6Record(this->zone, this->nodeId, this->canonicalName, this->host, this->port, this->version);
	}
	__STP(record);

	return __STP_MV(record);
}

void NodeNetworkInfo::setHost(const UnicodeString *host) noexcept {
	delete this->host;
	this->host = new UnicodeString(host);
}

} /* namespace codablecash */
