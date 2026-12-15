/*
 * test_dns_list_check_command.cpp
 *
 *  Created on: Dec 5, 2026
 *      Author: iizuka
 */
#include "test_utils/t_macros.h"

#include "bc_p2p_processor/DnsListCheckCommandMessage.h"

#include "bc_p2p_info/P2pNodeDnsManager.h"
#include "bc_p2p_info/P2pNodeRecord.h"

#include "bc/DebugDefaultLogger.h"
#include "bc/BlockchainSoftwareVersion.h"

#include "bc_network/NodeIdentifierSource.h"
#include "bc_network/NodeIdentifier.h"


using namespace codablecash;

TEST_GROUP(TestDnsListCheckCommandGroup) {
	TEST_SETUP(){
		env->setup();
	}
	TEST_TEARDOWN(){
		env->teardown();
	}
};

TEST(TestDnsListCheckCommandGroup, case01){
	File projectFolder = this->env->testCaseDir();
	_ST(File, baseDir, projectFolder.get(L"codable_home"))

	ISystemLogger* logger = new DebugDefaultLogger(); __STP(logger);

	{
		P2pNodeDnsManager* dnsManager = new P2pNodeDnsManager(baseDir); __STP(dnsManager);
		dnsManager->createBlankDatabase();
	}

	P2pNodeDnsManager* dnsManager = new P2pNodeDnsManager(baseDir); __STP(dnsManager);
	dnsManager->open();

	DnsListCheckCommandMessage cmd;

	NodeIdentifierSource* src01 = NodeIdentifierSource::create(); __STP(src01);
	NodeIdentifier nodeId01 = src01->toNodeIdentifier();
	BlockchainSoftwareVersion version(0, 1, 0, BlockchainSoftwareVersion::MAIN_NET);

	UnicodeString can01(L"can01");
	P2pNodeRecord* rec01 = P2pNodeRecord::createIpV6Record(0, &nodeId01, &can01, L"node01", 123, &version); __STP(rec01);

	cmd.__checkRecord(rec01, dnsManager, logger);


	dnsManager->close();

}
