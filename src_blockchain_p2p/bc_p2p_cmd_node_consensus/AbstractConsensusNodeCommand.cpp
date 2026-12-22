/*
 * AbstractConsensusNodeCommand.cpp
 *
 *  Created on: 2024/05/01
 *      Author: iizuka
 */


#include "bc_p2p_cmd_node_consensus/AbstractConsensusNodeCommand.h"
#include "base_timestamp/SystemTimestamp.h"

#include "bc/CodablecashSystemParam.h"
#include "bc/CodablecashNodeInstance.h"
#include "bc_p2p_cmd_network/NodeNetworkInfo.h"

#include "bc_network/NodeIdentifier.h"

namespace codablecash {


AbstractConsensusNodeCommand::AbstractConsensusNodeCommand(const AbstractConsensusNodeCommand &inst)
		: AbstractNodeCommand(inst) {
}

AbstractConsensusNodeCommand::AbstractConsensusNodeCommand(uint32_t type) : AbstractNodeCommand(type) {

}

AbstractConsensusNodeCommand::~AbstractConsensusNodeCommand() {

}

int AbstractConsensusNodeCommand::binarySize() const {
	int total = AbstractNodeCommand::binarySize();

	return total;
}

void AbstractConsensusNodeCommand::toBinary(ByteBuffer *buff) const {
	AbstractNodeCommand::toBinary(buff);
}

void AbstractConsensusNodeCommand::fromBinary(ByteBuffer *buff) {
	AbstractNodeCommand::fromBinary(buff);
}

} /* namespace codablecash */
