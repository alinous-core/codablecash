/*
 * test_array_network_seeder.cpp
 *
 *  Created on: Sep 28, 2026
 *      Author: iizuka
 */
#include "test_utils/t_macros.h"

#include "bc_network_instance/ArrayNetworkSheeder.h"

#include "bc_network/NodeIdentifier.h"
#include "bc_network/NodeIdentifierSource.h"

#include "bc_p2p_info/P2pNodeRecord.h"

#include "bc/BlockchainSoftwareVersion.h"


using namespace codablecash;

TEST_GROUP(TestArrayNetworkSeederGroup) {
	TEST_SETUP(){}
	TEST_TEARDOWN(){}
};

TEST(TestArrayNetworkSeederGroup, case01) {
	ArrayNetworkSheeder seeder;

	NodeIdentifierSource* src01 = NodeIdentifierSource::create(); __STP(src01);
	NodeIdentifierSource* src02 = NodeIdentifierSource::create(); __STP(src02);

	NodeIdentifier nodeId01 = src01->toNodeIdentifier();
	NodeIdentifier nodeId02 = src02->toNodeIdentifier();

	UnicodeString can01(L"node01");
	UnicodeString can02(L"node02");

	BlockchainSoftwareVersion ver(1, 0 ,0, BlockchainSoftwareVersion::MAIN_NET);

	P2pNodeRecord* rec01 = P2pNodeRecord::createIpV6Record(0, &nodeId01, &can01, L"localhost", 1000, &ver); __STP(rec01);
	P2pNodeRecord* rec02 = P2pNodeRecord::createIpV6Record(0, &nodeId02, &can02, L"localhost2", 1000, &ver); __STP(rec02);

	seeder.addRecord(rec01);
	seeder.addRecord(rec01);

	seeder.addRecord(rec02);

	CHECK(seeder.getNumZones() == 1);
}
