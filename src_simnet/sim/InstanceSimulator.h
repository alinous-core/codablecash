/*
 * InstanceSimulator.h
 *
 *  Created on: Sep 6, 2026
 *      Author: iizuka
 */

#ifndef SIM_INSTANCESIMULATOR_H_
#define SIM_INSTANCESIMULATOR_H_
#include <cstdint>

namespace alinous {
class File;
}
using namespace alinous;

namespace codablecash {

class ZoneInstanceConfig;
class CodablecashNetworkNode;
class JsonObject;
class ISystemLogger;
class CodablecashSystemParam;
class NodeIdentifierSource;

class InstanceSimulator {
public:
	InstanceSimulator(const ZoneInstanceConfig* config, const NodeIdentifierSource* idSource, File* baseDir, ISystemLogger* logger, const CodablecashSystemParam* param);
	virtual ~InstanceSimulator();

	void shutdown();

	bool initBlankNodes(uint16_t zone, uint16_t numZones);
	void generateNetwork(uint16_t zone);


	JsonObject* makeJsonSettingObject();

private:
	const CodablecashSystemParam* param;
	ZoneInstanceConfig* config;
	File* baseDir;
	ISystemLogger* logger;

	CodablecashNetworkNode* netnode;
	NodeIdentifierSource* idSource;
};

} /* namespace codablecash */

#endif /* SIM_INSTANCESIMULATOR_H_ */
