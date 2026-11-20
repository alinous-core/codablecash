/*
 * test_single_network.cpp
 *
 *  Created on: Sep 25, 2026
 *      Author: iizuka
 */

#include "test_utils/t_macros.h"

#include "../test_utils/TestPortSelection.h"

#include "sim/CodableSimNet.h"
#include "sim/ZoneInstanceConfig.h"

#include "bc_network_instance/ArrayNetworkSheeder.h"
#include "bc_network_instance/GenesisBalanceConfig.h"

#include "bc_p2p_info/P2pNodeRecord.h"

#include "bc_wallet_encoder/PasswordEncoder.h"

#include "bc_wallet_net/WalletConfig.h"
#include "bc_wallet_net/NetworkWallet.h"

#include "bc/DebugDefaultLogger.h"

#include "bc_base/BalanceUnit.h"
#include "bc_base/AddressDescriptor.h"

#include "bc_block_generator/MiningConfig.h"

#include "bc_network_instance/FinalizerConfig.h"

#include "bc_network/NodeIdentifierSource.h"
using namespace codablecash;


TEST_GROUP(TestSingleSimNetworkGroup) {
	TEST_SETUP(){this->env->setup();}
	TEST_TEARDOWN(){this->env->teardown();}
};


TEST(TestSingleSimNetworkGroup, case01) {
	File projectFolder = this->env->testCaseDir();

	UnicodeString* hostName = Os::getHostname(); __STP(hostName);

	StackTestPortGetter portSel;
	int port1 = portSel.allocPort();

	DebugDefaultLogger logger;
	logger.addSection(ISystemLogger::DEBUG_NODE_TRANSFER_RESPONSE);
	logger.addSection(ISystemLogger::DEBUG_TRX_MEMPOOL_REGISTER);

	ArrayNetworkSheeder seeder;

	CodableSimNet simnet(&logger);
	File* dirsim = projectFolder.get(L"wallet00"); __STP(dirsim);
	simnet.initBlank(dirsim, &seeder);

	// wallet
	UnicodeString pass(L"changeit");
	PasswordEncoder enc(&pass);
	WalletConfig walletConfig;
	File* dirWallet00 = projectFolder.get(L"wallet00"); __STP(dirWallet00);

	NetworkWallet* wallet = NetworkWallet::createNewWallet(dirWallet00, &pass, 0, 10, &logger, simnet.getSystemParam(), &walletConfig); __STP(wallet);

	{
		ZoneInstanceConfig config;
		config.setName(L"first");
		config.setPort(port1);
		config.setProtocol(P2pNodeRecord::TCP_IP_V4);
		config.setHost(hostName);

		{
			GenesisBalanceConfig gconfig;
			AddressDescriptor* desc = wallet->getAddressDescriptor(0, 0); __STP(desc);
			BalanceUnit amount(1000L * 10000L * 10000L);
			gconfig.addBalance(amount, desc);
			config.setGenesisConfig(&gconfig);
		}
		{
			// mining
			MiningConfig minerConfig;
			AddressDescriptor* desc2 = wallet->getAddressDescriptor(0, 1); __STP(desc2);
			minerConfig.setAddressDescriptor(desc2);
			config.setMiningConfig(&minerConfig);
		}
		{
			FinalizerConfig fconfig;
			NodeIdentifierSource* voteSource = NodeIdentifierSource::create(); __STP(voteSource);
			fconfig.setVoterSource(voteSource);
		}

		NodeIdentifierSource* idSource = NodeIdentifierSource::create(); __STP(idSource);
		simnet.installNode(0, &config, idSource);
	}

	simnet.initBlankNodes();
	simnet.generateNetwork();

}
