/*
 * ZoneSimulator.cpp
 *
 *  Created on: Sep 3, 2026
 *      Author: iizuka
 */

#include "sim/ZoneSimulator.h"
#include "sim/InstanceSimulator.h"

#include "json_object/JsonObject.h"
#include "json_object/JsonArrayObject.h"
#include "json_object/JsonValuePair.h"
#include "json_object/JsonStringValue.h"
#include "json_object/JsonNumericValue.h"

#include "base/StackRelease.h"
#include "base/UnicodeString.h"

#include "base_io/File.h"

#include "bc/ISystemLogger.h"

#include "bc_network/NodeIdentifierSource.h"
namespace codablecash {

ZoneSimulator::ZoneSimulator(uint16_t zone, uint16_t numZones, INetworkSeeder* seeder, const File* baseDir, ISystemLogger* logger, const CodablecashSystemParam* param) {
	this->param = param;
	this->logger = logger;
	this->zone = zone;
	this->numZones = numZones;
	this->seeder = seeder;
	this->list = new ArrayList<InstanceSimulator>();

	{
		char zonech[4];
		Mem::memset(zonech, 0, 4);
		::sprintf(zonech, "%03d", (uint8_t)this->zone);
		UnicodeString seg(zonech);

		this->baseDir = baseDir->get(&seg);
	}
}

ZoneSimulator::~ZoneSimulator() {
	shutdown();

	delete this->baseDir;
}

void ZoneSimulator::shutdown() {
	if(this->list != nullptr){
		int maxLoop = this->list->size();
		for(int i = 0; i != maxLoop; ++i){
			InstanceSimulator* node = this->list->get(i);
			node->shutdown();
		}

		this->list->deleteElements();

		delete this->list, this->list = nullptr;
	}
}

void ZoneSimulator::init() {
	if(!this->baseDir->exists()){
		this->baseDir->mkdirs();
	}
}

JsonObject* ZoneSimulator::makeJsonSettingObject() {
	JsonObject* obj = new JsonObject(); __STP(obj);

	{
		JsonValuePair* pair = new JsonValuePair();
		pair->setKey(new JsonStringValue(L"zone"));
		pair->setValue(new JsonNumericValue(this->zone));
		obj->add(pair);
	}

	JsonArrayObject* instArray = new JsonArrayObject();
	{
		JsonValuePair* pair = new JsonValuePair();
		pair->setKey(new JsonStringValue(L"zoneConfigs"));
		pair->setValue(instArray);
		obj->add(pair);
	}

	int maxLoop = this->list->size();
	for(int i = 0; i != maxLoop; ++i){
		InstanceSimulator* node = this->list->get(i);

		JsonObject* jsonObject = node->makeJsonSettingObject();
		instArray->add(jsonObject);
	}

	return __STP_MV(obj);
}

void ZoneSimulator::installNode(const ZoneInstanceConfig *config, const NodeIdentifierSource* idSource) {
	int serial = this->list->size();

	UnicodeString baseSeg(L"inst");
	baseSeg.append(serial, L"%d");
	File* instBase = this->baseDir->get(&baseSeg); __STP(instBase);

	InstanceSimulator* instSim = new InstanceSimulator(config, idSource, instBase, this->logger, this->param);

	this->list->addElement(instSim);
}

void ZoneSimulator::initBlankNodes() {
	int maxLoop = this->list->size();
	for(int i = 0; i != maxLoop; ++i){
		InstanceSimulator* inst = this->list->get(i);

		inst->initBlankNodes(this->zone, this->numZones);
	}
}

void ZoneSimulator::generateNetwork() {
	int maxLoop = this->list->size();
	for(int i = 0; i != maxLoop; ++i){
		InstanceSimulator* inst = this->list->get(i);

		inst->generateNetwork(this->zone);
	}
}

} /* namespace codablecash */
