/*
 * CodableSimNetConfigParamSetup.cpp
 *
 *  Created on: Sep 26, 2026
 *      Author: iizuka
 */

#include "sim/CodableSimNetConfigParamSetup.h"

#include "bc/CodablecashSystemParam.h"

namespace codablecash {

void CodableSimNetConfigParamSetup::setupConfig01(CodablecashSystemParam &param) {
	param.setPowHashrateBlocks(10);
	param.setPowBlockTimeMills(50);

	param.setVoteMissingLimit(1);
	param.setTicketMatureIntervalHeight(2);
	param.setTicketExpireHeight(4);
	param.setVoteExtendCapacityCount(4);

	param.setVoteLockinIntervalHeight(2);

	param.setTicketPriceDefault(2);
	param.setTicketPriceWindow(3);
	param.setTicketIdealNumber(100);

	param.setThreadsNodeTransferProcessor(2);
	param.setThreadsNetworkInfoTransferProcessor(2);

	param.setNumConnectionOwnShard(2);
	param.setNumConnectionExtShard(2);

	param.setNumInitialSyncNodes(3);

	param.setConsensusTrxMaxHops(3);
	param.setConsensusTrxAllowedDelayMillis(5000);
	param.setConsensusPosVoteLimitMillis(3000);
}

} /* namespace codablecash */
