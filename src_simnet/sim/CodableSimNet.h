/*
 * CodableSimNet.h
 *
 *  Created on: Sep 2, 2026
 *      Author: iizuka
 */

#ifndef SIM_CODABLESIMNET_H_
#define SIM_CODABLESIMNET_H_

#include "base/ArrayList.h"
#include <cstdint>

namespace alinous {
class File;
}
using namespace alinous;

namespace codablecash {

class ZoneSimulator;
class JsonObject;
class CodablecashSystemParam;
class INetworkSeeder;
class ZoneInstanceConfig;
class ISystemLogger;
class NodeIdentifierSource;

class CodableSimNet {
public:
	explicit CodableSimNet(ISystemLogger* logger);
	virtual ~CodableSimNet();

	void initBlank(const File* baseDir, INetworkSeeder* seeder);
private:
	void initzones(int numZones, INetworkSeeder* seeder);

public:
	CodablecashSystemParam* getSystemParam() const noexcept {
		return this->param;
	}

	// from zero
	void installNode(uint16_t zone, const ZoneInstanceConfig* config, const NodeIdentifierSource* idSource);

	// init network
	void initBlankNodes();
	void generateNetwork(); // genesis block

	// start
	void startsNetwork(); // start mining, staking

	// control mining
	void stopMining();
	void resumeMining();

	// backup
	void backupBlockchainNetwork(const File* toDir);
	// from data
	void restoreBlockchainNetwork(const File* fromDir);

	// json config;
	JsonObject* makeJsonSettingObject();


private:
	ISystemLogger* logger;
	CodablecashSystemParam* param;
	ArrayList<ZoneSimulator>* zones;

	File* baseDir;
};

} /* namespace codablecash */

#endif /* SIM_CODABLESIMNET_H_ */
