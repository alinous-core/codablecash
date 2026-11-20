/*
 * ZoneSimulator.h
 *
 *  Created on: Sep 3, 2026
 *      Author: iizuka
 */

#ifndef SIM_ZONESIMULATOR_H_
#define SIM_ZONESIMULATOR_H_
#include <cstdint>

#include "base/ArrayList.h"

namespace alinous {
class File;
}
using namespace alinous;

namespace codablecash {

class InstanceSimulator;
class INetworkSeeder;
class GenesisBalanceConfig;
class MiningConfig;
class FinalizerConfig;
class JsonObject;
class ZoneInstanceConfig;
class ISystemLogger;
class CodablecashSystemParam;
class NodeIdentifierSource;

class ZoneSimulator {
public:
	explicit ZoneSimulator(uint16_t zone, uint16_t numZones, INetworkSeeder* seeder, const File* baseDir, ISystemLogger* logger, const CodablecashSystemParam* param);
	virtual ~ZoneSimulator();

	void shutdown();
	void init();

	void installNode(const ZoneInstanceConfig* config, const NodeIdentifierSource* idSource);

	void initBlankNodes();
	void generateNetwork();

	JsonObject* makeJsonSettingObject();

private:
	const CodablecashSystemParam* param;
	File* baseDir;
	ISystemLogger* logger;
	INetworkSeeder* seeder;
	uint16_t zone;
	uint16_t numZones;
	ArrayList<InstanceSimulator>* list;
};

} /* namespace codablecash */

#endif /* SIM_ZONESIMULATOR_H_ */
