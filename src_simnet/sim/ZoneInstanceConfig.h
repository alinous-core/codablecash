/*
 * ZoneInstanceConfig.h
 *
 *  Created on: Sep 6, 2026
 *      Author: iizuka
 */

#ifndef SIM_ZONEINSTANCECONFIG_H_
#define SIM_ZONEINSTANCECONFIG_H_

namespace alinous {
class UnicodeString;
}
using namespace alinous;

namespace codablecash {

class GenesisBalanceConfig;
class MiningConfig;
class FinalizerConfig;
class JsonObject;
class CodablecashNetworkNodeConfig;
class CodablecashSystemParam;
class NodeIdentifierSource;

class ZoneInstanceConfig {
public:
	ZoneInstanceConfig(const ZoneInstanceConfig& inst);
	ZoneInstanceConfig();
	virtual ~ZoneInstanceConfig();

	void setGenesisConfig(const GenesisBalanceConfig* genConfig);
	void setMiningConfig(const MiningConfig* minerConfig);
	void setFinalizerConfig(const FinalizerConfig* fconfig);
	void setName(const wchar_t* name);
	void setName(const UnicodeString* name);
	void setProtocol(int protocol);
	void setHost(const UnicodeString* host);
	void setPort(int port);

	GenesisBalanceConfig* getGenConfig() const noexcept {
		return this->genConfig;
	}

	JsonObject* toJsonObject() const;
	static ZoneInstanceConfig* fromJson(const JsonObject* jobj);

	CodablecashNetworkNodeConfig* toNetworkConfig(const CodablecashSystemParam* param, const NodeIdentifierSource* keys) const;

private:
	int protocol;
	UnicodeString* host;
	int port;
	UnicodeString* name;
	GenesisBalanceConfig* genConfig;
	MiningConfig* minerConfig;
	FinalizerConfig* fconfig;
};

} /* namespace codablecash */

#endif /* SIM_ZONEINSTANCECONFIG_H_ */
