/*
 * DnsListCheckCommandMessage.cpp
 *
 *  Created on: Dec 1, 2026
 *      Author: iizuka
 */

#include "bc_p2p_processor/DnsListCheckCommandMessage.h"
#include "bc_p2p_processor/P2pRequestProcessor.h"

#include "bc_p2p_info/P2pNodeRecord.h"
#include "bc_p2p_info/P2pNodeDnsManager.h"

#include "bc/BlockchainSoftwareVersion.h"
#include "bc/BlockchainSoftwareVersionChecker.h"

#include "bc_p2p_cmd_network/NodeNetworkInfo.h"

#include "base/StackRelease.h"

#include "ipconnect/StackConnectionCloser.h"

#include "ipconnect/IClientSocket.h"
namespace codablecash {

DnsListCheckCommandMessage::DnsListCheckCommandMessage() {
	this->list = new ArrayList<P2pNodeRecord>();
}

DnsListCheckCommandMessage::~DnsListCheckCommandMessage() {
	this->list->deleteElements();
	delete this->list;
}

void DnsListCheckCommandMessage::execute(ICommandParameter *param) {
	P2pRequestProcessor* processor = dynamic_cast<P2pRequestProcessor*>(param);
	ISystemLogger* logger = processor->getLogger();

	P2pNodeDnsManager* dnsManager = processor->getP2pDnsManager();

	const BlockchainSoftwareVersion* systemVer = processor->getVersion();

	// FIMXE [dns]
	int maxLoop = this->list->size();
	for(int i = 0; i != maxLoop; ++i){
		const P2pNodeRecord* rec = this->list->get(i);

		const BlockchainSoftwareVersion* version = rec->getVersion();
		if(BlockchainSoftwareVersionChecker::checkVersion(systemVer, version)){
			checkRecord(rec, dnsManager, logger);
		}
	}
}

void DnsListCheckCommandMessage::checkRecord(const P2pNodeRecord *rec, P2pNodeDnsManager* dnsManager, ISystemLogger* logger) {
	bool update = true;

	// check already record exists
	const NodeIdentifier* nodeId = rec->getNodeIdentifier();

	P2pNodeRecord* lastRecord = dnsManager->findRecordByNodeId(nodeId);

	bool checkNet = lastRecord != nullptr ? !lastRecord->addressEquals(rec) : true;
	if(checkNet){
		NodeNetworkInfo* info = rec->toP2pNodeRecord(); __STP(info);
		IClientSocket* con = info->getConnection(); __STP(con);
		StackConnectionCloser _st_closer(con);

		update = con->isConnected();
	}

	// update
	if(update){
		dnsManager->updateOrAddRecord(rec, logger);
	}
}

#ifdef __DEBUG__
void DnsListCheckCommandMessage::__checkRecord(const P2pNodeRecord *rec,P2pNodeDnsManager *dnsManager, ISystemLogger *logger) {
	checkRecord(rec, dnsManager, logger);
}
#endif

void DnsListCheckCommandMessage::setList(const ArrayList<P2pNodeRecord> *l) {
	int maxLoop = l->size();
	for(int i = 0; i != maxLoop; ++i){
		const P2pNodeRecord* rec = l->get(i);
		this->list->addElement(new P2pNodeRecord(*rec));
	}
}

} /* namespace codablecash */
