/*
 * test_network_infodb.cpp
 *
 *  Created on: 2023/08/11
 *      Author: iizuka
 */
#include "test_utils/t_macros.h"

#include "bc_p2p_info/P2pNodeDatabase.h"
#include "bc_p2p_info/P2pNodeRecord.h"

#include "bc_network/NodeIdentifierSource.h"
#include "bc_network/NodeIdentifier.h"

#include "bc/BlockchainSoftwareVersion.h"


using namespace codablecash;


TEST_GROUP(TestNetworkInfodbGroup) {
	TEST_SETUP(){
		env->setup();
	}
	TEST_TEARDOWN(){
		env->teardown();
	}
};

TEST(TestNetworkInfodbGroup, case01){
	File projectFolder = this->env->testCaseDir();
	_ST(File, baseDir, projectFolder.get(L"codable_home"))

	P2pNodeDatabase info(baseDir);
	info.createBlankDatabase();

	info.open();

	{
		NodeIdentifierSource* source = NodeIdentifierSource::create(); __STP(source);
		NodeIdentifier nodeId = source->toNodeIdentifier();

		{
			BlockchainSoftwareVersion ver(1, 0 ,0, BlockchainSoftwareVersion::MAIN_NET);
			P2pNodeRecord* rec = P2pNodeRecord::createIpV6Record(0, &nodeId, nullptr, L"testhost", 10000, &ver); __STP(rec);
			info.addRecord(rec);
		}

		{
			P2pNodeRecord* res = info.findRecord(&nodeId); __STP(res);
			CHECK(res != nullptr);
		}

		{
			info.removeRecord(&nodeId);
			P2pNodeRecord* res = info.findRecord(&nodeId); __STP(res);
			CHECK(res == nullptr);
		}
	}

	info.close();
}

TEST(TestNetworkInfodbGroup, case02){
	File projectFolder = this->env->testCaseDir();
	_ST(File, baseDir, projectFolder.get(L"codable_home"))

	P2pNodeDatabase info(baseDir);
	info.createBlankDatabase();
	info.open();

	NodeIdentifierSource* source = NodeIdentifierSource::create(); __STP(source);
	NodeIdentifier nodeId = source->toNodeIdentifier();
	NodeIdentifierSource* source2 = NodeIdentifierSource::create(); __STP(source2);
	NodeIdentifier nodeId2 = source2->toNodeIdentifier();

	{
		BlockchainSoftwareVersion ver(1, 0 ,0, BlockchainSoftwareVersion::MAIN_NET);
		P2pNodeRecord* rec = P2pNodeRecord::createIpV6Record(0, &nodeId, nullptr, L"testhost", 10000, &ver); __STP(rec);
		info.addRecord(rec);
	}
	{
		BlockchainSoftwareVersion ver(1, 0 ,0, BlockchainSoftwareVersion::MAIN_NET);
		P2pNodeRecord* rec = P2pNodeRecord::createIpV6Record(0, &nodeId2, nullptr, L"myhost", 10000, &ver); __STP(rec);
		info.addRecord(rec);
	}

	{
		P2pNodeRecord* res = info.findRecord(&nodeId); __STP(res);
		CHECK(res != nullptr);

		P2pNodeRecord* res2 = new P2pNodeRecord(*res); __STP(res2);
		P2pNodeRecord* res3 = dynamic_cast<P2pNodeRecord*>(res2->copyData()); __STP(res3);
		CHECK(res3 != nullptr);
	}

	{
		info.removeRecord(&nodeId);
		P2pNodeRecord* res = info.findRecord(&nodeId); __STP(res);
		CHECK(res == nullptr);
	}

	info.close();
}

TEST(TestNetworkInfodbGroup, update01){
	File projectFolder = this->env->testCaseDir();
	_ST(File, baseDir, projectFolder.get(L"codable_home"))

	P2pNodeDatabase info(baseDir);
	info.createBlankDatabase();
	info.open();

	NodeIdentifierSource* source = NodeIdentifierSource::create(); __STP(source);
	NodeIdentifier nodeId = source->toNodeIdentifier();
	NodeIdentifierSource* source2 = NodeIdentifierSource::create(); __STP(source2);
	NodeIdentifier nodeId2 = source2->toNodeIdentifier();

	uint64_t first, last;
	{
		BlockchainSoftwareVersion ver(1, 0 ,0, BlockchainSoftwareVersion::MAIN_NET);
		P2pNodeRecord* rec = P2pNodeRecord::createIpV6Record(0, &nodeId, nullptr, L"testhost", 10000, &ver); __STP(rec);
		info.updateP2pRecord(rec);

		first = rec->getLastUpdatedTime();
	}

	Os::usleep(1000*1000);

	{
		BlockchainSoftwareVersion ver(1, 0 ,0, BlockchainSoftwareVersion::MAIN_NET);
		P2pNodeRecord* rec = P2pNodeRecord::createIpV6Record(0, &nodeId, nullptr, L"testhost", 10000, &ver); __STP(rec);
		info.updateP2pRecord(rec);

		last = rec->getLastUpdatedTime();
	}

	CHECK(first < last);

	{
		P2pNodeRecord* rec = info.findRecord(&nodeId); __STP(rec);
		CHECK(rec != nullptr);

		uint64_t last2 = rec->getLastUpdatedTime();
		CHECK(last == last2);

		uint64_t cr = rec->getCreatedTime();

		rec->setLastUpdatedTime(last2);
	}


	info.close();
}

