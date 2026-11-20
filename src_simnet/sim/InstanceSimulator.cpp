/*
 * InstanceSimulator.cpp
 *
 *  Created on: Sep 6, 2026
 *      Author: iizuka
 */

#include "sim/InstanceSimulator.h"
#include "sim/ZoneInstanceConfig.h"

#include "bc_network/NodeIdentifierSource.h"

#include "bc_network_instance/CodablecashNetworkNode.h"
#include "bc_network_instance/CodablecashNetworkNodeConfig.h"

#include "base/StackRelease.h"

#include "base_io/File.h"

#include "json_object/JsonObject.h"
#include "json_object/JsonValuePair.h"
#include "json_object/JsonStringValue.h"

#include "bc/ISystemLogger.h"
#include "bc/CodablecashSystemParam.h"

namespace codablecash {

InstanceSimulator::InstanceSimulator(const ZoneInstanceConfig* config, const NodeIdentifierSource* idSource, File* baseDir, ISystemLogger* logger, const CodablecashSystemParam* param) {
	this->param = param;
	this->idSource = dynamic_cast<NodeIdentifierSource*>(idSource->copyData());
	this->netnode = nullptr;
	this->config = new ZoneInstanceConfig(*config);
	this->logger = logger;
	this->baseDir = new File(*baseDir);
}

InstanceSimulator::~InstanceSimulator() {
	shutdown();

	delete this->idSource;

	this->logger = nullptr;
	delete this->baseDir;
}

void InstanceSimulator::shutdown() {
	if(this->netnode != nullptr){
		this->netnode->shutdown();
		delete this->netnode, this->netnode = nullptr;
	}
}

JsonObject* InstanceSimulator::makeJsonSettingObject() {
	JsonObject* obj = new JsonObject(); __STP(obj);

	{
		JsonValuePair* pair = new JsonValuePair(); __STP(pair);
		pair->setKey(new JsonStringValue(L"config"));

		JsonObject* jsonObject = this->config->toJsonObject();
		pair->setValue(jsonObject);

		obj->add(__STP_MV(pair));
	}

	return __STP_MV(obj);
}

bool InstanceSimulator::initBlankNodes(uint16_t zone, uint16_t numZones) {
	CodablecashNetworkNodeConfig* nwconfig = this->config->toNetworkConfig(this->param, this->idSource); __STP(nwconfig);
	CodablecashNetworkNode node(this->baseDir, nwconfig, this->logger);

	bool bl = node.initBlank(zone, numZones);
	return bl;
	// FIXME
}

void InstanceSimulator::generateNetwork(uint16_t zone) {
	GenesisBalanceConfig* gconfig = this->config->getGenConfig();
	if(gconfig != nullptr){
		CodablecashNetworkNodeConfig* nwconfig = this->config->toNetworkConfig(this->param, this->idSource); __STP(nwconfig);
		CodablecashNetworkNode node(this->baseDir, nwconfig, this->logger);

		node.generateNetwork(zone);
	}
}

} /* namespace codablecash */
