/*
 * CodableSimNet.cpp
 *
 *  Created on: Sep 2, 2026
 *      Author: iizuka
 */

#include "sim/CodableSimNet.h"
#include "sim/ZoneSimulator.h"
#include "sim/CodableSimNetConfigParamSetup.h"

#include "json_object/JsonObject.h"
#include "json_object/JsonArrayObject.h"
#include "json_object/JsonStringValue.h"
#include "json_object/JsonValuePair.h"

#include "base/StackRelease.h"

#include "base_io/File.h"

#include "bc/CodablecashSystemParam.h"
#include "bc/ExceptionThrower.h"

#include "sim/SimulatorExcetion.h"
namespace codablecash {

CodableSimNet::CodableSimNet(ISystemLogger* logger) {
	this->logger = logger;
	this->param = new CodablecashSystemParam();
	CodableSimNetConfigParamSetup::setupConfig01(*this->param);

	this->zones = new ArrayList<ZoneSimulator>();

	this->baseDir = nullptr;
}

CodableSimNet::~CodableSimNet() {
	int maxLoop = this->zones->size();
	for(int i = 0; i != maxLoop; ++i){
		ZoneSimulator* zsim = this->zones->get(i);
		zsim->shutdown();
	}

	this->zones->deleteElements();
	delete this->zones;

	delete this->baseDir;

	delete this->param;
}

JsonObject* CodableSimNet::makeJsonSettingObject() {
	JsonObject* topObject = new JsonObject(); __STP(topObject);

	JsonArrayObject* zonesArray = new JsonArrayObject();

	{
		JsonValuePair* pair = new JsonValuePair();
		pair->setKey(new JsonStringValue(L"zoneConfigs"));
		pair->setValue(zonesArray);
		topObject->add(pair);
	}

	int maxLoop = this->zones->size();
	for(int i = 0; i != maxLoop; ++i){
		ZoneSimulator* zsim = this->zones->get(i);

		JsonObject* obj = zsim->makeJsonSettingObject();
		zonesArray->add(obj);
	}

	return __STP_MV(topObject);
}

void CodableSimNet::initBlank(const File *baseDir, INetworkSeeder* seeder) {
	this->baseDir = new File(*baseDir);

	initzones(1, seeder);
}

void CodableSimNet::initzones(int numZones, INetworkSeeder* seeder) {
	for(int i = 0; i != numZones; ++i){
		int num = this->zones->size();

		if(i >= num){
			ZoneSimulator* zsim = new ZoneSimulator(i, numZones, seeder, this->baseDir, this->logger, this->param); __STP(zsim);
			zsim->init();

			this->zones->addElement(__STP_MV(zsim));
		}
	}
}

void CodableSimNet::installNode(uint16_t zone, const ZoneInstanceConfig *config, const NodeIdentifierSource* idSource) {
	ZoneSimulator* zsim = this->zones->get(zone);
	zsim->installNode(config, idSource);
}

void CodableSimNet::initBlankNodes() {
	int maxLoop = this->zones->size();
	for(int i = 0; i != maxLoop; ++i){
		ZoneSimulator* zone = this->zones->get(i);
		zone->initBlankNodes();
	}
}

void CodableSimNet::generateNetwork() {
	ExceptionThrower<SimulatorExcetion>::throwExceptionIfCondition(this->zones->size() == 0, L"There are no zones.", __FILE__, __LINE__);

	ZoneSimulator* zone = this->zones->get(0);
	zone->generateNetwork();
}

} /* namespace codablecash */
