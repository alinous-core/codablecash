/*
 * P2pDnsManager.cpp
 *
 *  Created on: 2023/09/06
 *      Author: iizuka
 */

#include "bc_p2p_info/P2pNodeDatabase.h"
#include "bc_p2p_info/P2pNodeRecord.h"
#include "bc_p2p_info/P2pNodeDnsManager.h"
#include "bc_p2p_info/P2pNodeSyncBuffer.h"

#include "bc_p2p_client/P2pClient.h"

#include "base/Exception.h"
#include "base/StackRelease.h"

#include "bc_p2p_cmd_client/DownloadDnsInfoCommand.h"
#include "bc_p2p_cmd_client/DownloadDnsInfoCommandResponse.h"

#include "pubsub_cmd/AbstractCommandResponse.h"

#include "base_thread/SysMutex.h"
#include "base_thread/StackUnlocker.h"

#include "bc/ISystemLogger.h"

#include "bc_p2p_cmd_network/NodeNetworkInfo.h"


namespace codablecash {

P2pNodeDnsManager::P2pNodeDnsManager(const File* baseDir) {
	this->database = new P2pNodeDatabase(baseDir);
	this->mutex = new SysMutex();

	this->syncBuffer = new P2pNodeSyncBuffer(256);
}

P2pNodeDnsManager::~P2pNodeDnsManager() {
	delete this->database;
	delete this->mutex;

	delete this->syncBuffer;
}

void P2pNodeDnsManager::createBlankDatabase() {
	this->database->createBlankDatabase();
}

void P2pNodeDnsManager::open() {
	StackUnlocker __lock(this->mutex, __FILE__, __LINE__);

	this->database->open();
}

void P2pNodeDnsManager::close() {
	StackUnlocker __lock(this->mutex, __FILE__, __LINE__);

	this->database->close();
}

void P2pNodeDnsManager::importSeeds(int numZone, const P2pNodeRecord *nodeRecord, ISystemLogger *logger) {
	StackUnlocker __lock(this->mutex, __FILE__, __LINE__);

	const UnicodeString* host = nodeRecord->getHost();
	int port = nodeRecord->getPort();

	try{
		for(int i = 0; i != numZone; ++i){
			doImportSeeds(i, host, port, logger);
		}

		// add seed
		this->database->importNode(nodeRecord);
	}
	catch(Exception* e){
		__STP(e);
		logger->logException(e);
	}
}

void P2pNodeDnsManager::doImportSeeds(uint16_t zone, const UnicodeString *host, int port, ISystemLogger *logger) {
	P2pClient client(zone, logger);
	client.connectIpV6(host, port);

	DownloadDnsInfoCommand command(zone);

	client.sign(&command);
	AbstractCommandResponse* response = client.sendCommnad(&command); __STP(response);

	// client close
	client.close();

	DownloadDnsInfoCommandResponse* dnsInfoResponse = dynamic_cast<DownloadDnsInfoCommandResponse*>(response);
	if(dnsInfoResponse != nullptr){
		const ArrayList<P2pNodeRecord>* list = dnsInfoResponse->getRecords();

		int maxLoop = list->size();
		for(int i = 0; i != maxLoop; ++i){
			P2pNodeRecord* rec = list->get(i);

			this->database->importNode(rec);
		}
	}
}

ArrayList<P2pNodeRecord>* P2pNodeDnsManager::getZoneRecords(uint16_t zone, int maxNum) {
	StackUnlocker __lock(this->mutex, __FILE__, __LINE__);

	return this->database->getZoneRecords(zone, maxNum);
}

bool P2pNodeDnsManager::removeRecord(const NodeIdentifier *nodeId) {
	StackUnlocker __lock(this->mutex, __FILE__, __LINE__);

	return this->database->removeRecord(nodeId);
}

P2pNodeRecord* P2pNodeDnsManager::findRecordByNodeId(const NodeIdentifier *nodeId) {
	StackUnlocker __lock(this->mutex, __FILE__, __LINE__);

	P2pNodeRecord* record = this->database->findRecord(nodeId); __STP(record);
	return __STP_MV(record);
}

void P2pNodeDnsManager::updateOrAddRecord(const NodeNetworkInfo *nodeNetInfo, ISystemLogger* logger) {
	StackUnlocker __lock(this->mutex, __FILE__, __LINE__);

	P2pNodeRecord* p2pNodeRecord = nodeNetInfo->toP2pNodeRecord(); __STP(p2pNodeRecord);

	this->database->updateP2pRecord(p2pNodeRecord);
	this->syncBuffer->add(p2pNodeRecord);
}

void P2pNodeDnsManager::updateOrAddRecord(const P2pNodeRecord *p2pNodeRecord, ISystemLogger *logger) {
	StackUnlocker __lock(this->mutex, __FILE__, __LINE__);

	this->database->updateP2pRecord(p2pNodeRecord);
	this->syncBuffer->add(p2pNodeRecord);
}

ArrayList<P2pNodeRecord>* P2pNodeDnsManager::getSyncTargets(int num) const noexcept {
	StackUnlocker __lock(this->mutex, __FILE__, __LINE__);

	return this->syncBuffer->getSyncTargets(num);
}

} /* namespace codablecash */
