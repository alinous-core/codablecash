/*
 * P2pDnsManager.h
 *
 *  Created on: 2023/09/06
 *      Author: iizuka
 */

#ifndef BC_P2P_INFO_P2PNODEDNSMANAGER_H_
#define BC_P2P_INFO_P2PNODEDNSMANAGER_H_

#include "base/ArrayList.h"

#include <cstdint>

namespace alinous {
class File;
class SysMutex;
}
using namespace alinous;

namespace codablecash {

class P2pNodeDatabase;
class P2pNodeRecord;
class ISystemLogger;
class NodeIdentifier;
class NodeNetworkInfo;
class P2pNodeSyncBuffer;

class P2pNodeDnsManager {
public:
	explicit P2pNodeDnsManager(const File* baseDir);
	virtual ~P2pNodeDnsManager();

	void createBlankDatabase();
	void open();
	void close();

	void importSeeds(int numZone, const P2pNodeRecord* nodeRecord, ISystemLogger* logger);

	ArrayList<P2pNodeRecord>* getZoneRecords(uint16_t zone, int maxNum);

	bool removeRecord(const NodeIdentifier* nodeId);
	P2pNodeRecord* findRecordByNodeId(const NodeIdentifier* nodeId);

	void updateOrAddRecord(const NodeNetworkInfo *nodeNetInfo, ISystemLogger* logger);
	void updateOrAddRecord(const P2pNodeRecord* p2pNodeRecord, ISystemLogger* logger);

	ArrayList<P2pNodeRecord>* getSyncTargets(int num) const noexcept;

private:
	void doImportSeeds(uint16_t zone, const UnicodeString* host, int port, ISystemLogger *logger);

private:
	P2pNodeDatabase* database;
	SysMutex* mutex;

	// buffer
	P2pNodeSyncBuffer* syncBuffer;
};

} /* namespace codablecash */

#endif /* BC_P2P_INFO_P2PNODEDNSMANAGER_H_ */
