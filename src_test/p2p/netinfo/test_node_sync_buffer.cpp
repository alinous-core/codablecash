/*
 * test_node_sync_buffer.cpp
 *
 *  Created on: Dec 3, 2026
 *      Author: iizuka
 */
#include "test_utils/t_macros.h"

#include "bc_p2p_info/P2pNodeSyncBuffer.h"
#include "bc_p2p_info/P2pNodeRecord.h"

#include "bc_network/NodeIdentifierSource.h"
#include "bc_network/NodeIdentifier.h"

#include "base/StackRelease.h"

#include "bc/BlockchainSoftwareVersion.h"


using namespace codablecash;


TEST_GROUP(TestNodeSyncBufferGroup) {
	TEST_SETUP(){
		env->setup();
	}
	TEST_TEARDOWN(){
		env->teardown();
	}
};

TEST(TestNodeSyncBufferGroup, case01) {
	P2pNodeSyncBuffer buff(2);

	NodeIdentifierSource* src01 = NodeIdentifierSource::create(); __STP(src01);
	NodeIdentifierSource* src02 = NodeIdentifierSource::create(); __STP(src02);
	NodeIdentifierSource* src03 = NodeIdentifierSource::create(); __STP(src03);
	NodeIdentifierSource* src04 = NodeIdentifierSource::create(); __STP(src04);
	NodeIdentifierSource* src05 = NodeIdentifierSource::create(); __STP(src05);

	NodeIdentifier nodeId01 = src01->toNodeIdentifier();
	NodeIdentifier nodeId02 = src02->toNodeIdentifier();
	NodeIdentifier nodeId03 = src03->toNodeIdentifier();
	NodeIdentifier nodeId04 = src04->toNodeIdentifier();
	NodeIdentifier nodeId05 = src05->toNodeIdentifier();

	BlockchainSoftwareVersion version(0, 1, 0, BlockchainSoftwareVersion::MAIN_NET);

	UnicodeString can01(L"can01");
	P2pNodeRecord* rec01 = P2pNodeRecord::createIpV6Record(0, &nodeId01, &can01, L"node01", 123, &version); __STP(rec01);
	P2pNodeRecord* rec01_2 = P2pNodeRecord::createIpV6Record(1, &nodeId01, &can01, L"node01", 123, &version); __STP(rec01_2);

	UnicodeString can02(L"can02");
	P2pNodeRecord* rec02 = P2pNodeRecord::createIpV6Record(0, &nodeId02, &can02, L"node02", 123, &version); __STP(rec02);

	UnicodeString can03(L"can03");
	P2pNodeRecord* rec03 = P2pNodeRecord::createIpV6Record(0, &nodeId03, &can03, L"node03", 123, &version); __STP(rec03);

	UnicodeString can04(L"can04");
	P2pNodeRecord* rec04 = P2pNodeRecord::createIpV6Record(0, &nodeId04, &can04, L"node04", 123, &version); __STP(rec04);

	UnicodeString can05(L"can05");
	P2pNodeRecord* rec05 = P2pNodeRecord::createIpV6Record(0, &nodeId05, &can05, L"node05", 123, &version); __STP(rec05);

	buff.add(rec01);
	buff.add(rec02);
	buff.add(rec03);
	buff.add(rec04);
	buff.add(rec05);
}

TEST(TestNodeSyncBufferGroup, case02) {
	P2pNodeSyncBuffer buff(2);

	NodeIdentifierSource* src01 = NodeIdentifierSource::create(); __STP(src01);

	NodeIdentifier nodeId01 = src01->toNodeIdentifier();

	BlockchainSoftwareVersion version(0, 1, 0, BlockchainSoftwareVersion::MAIN_NET);

	UnicodeString can01(L"can01");
	P2pNodeRecord* rec01 = P2pNodeRecord::createIpV6Record(0, &nodeId01, &can01, L"node01", 123, &version); __STP(rec01);
	P2pNodeRecord* rec01_2 = P2pNodeRecord::createIpV6Record(1, &nodeId01, &can01, L"node01", 123, &version); __STP(rec01_2);

	buff.add(rec01);
	buff.add(rec01_2);
}


