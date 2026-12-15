/*
 * DnsListCheckCommandMessage.h
 *
 *  Created on: Dec 1, 2026
 *      Author: iizuka
 */

#ifndef BC_P2P_PROCESSOR_DNSLISTCHECKCOMMANDMESSAGE_H_
#define BC_P2P_PROCESSOR_DNSLISTCHECKCOMMANDMESSAGE_H_

#include "bc_p2p_processor/AbstractNetworkInfoCommandMessage.h"

#include "base/ArrayList.h"

using namespace alinous;

namespace codablecash {

class P2pNodeRecord;
class P2pNodeDnsManager;
class ISystemLogger;

class DnsListCheckCommandMessage : public AbstractNetworkInfoCommandMessage {
public:
	DnsListCheckCommandMessage();
	virtual ~DnsListCheckCommandMessage();

	virtual void execute(ICommandParameter* param);

	void setList(const ArrayList<P2pNodeRecord> *l);

#ifdef __DEBUG__
	void __checkRecord(const P2pNodeRecord* rec, P2pNodeDnsManager* dnsManager, ISystemLogger* logger);
#endif

private:
	void checkRecord(const P2pNodeRecord* rec, P2pNodeDnsManager* dnsManager, ISystemLogger* logger);

private:
	ArrayList<P2pNodeRecord> *list;
};

} /* namespace codablecash */

#endif /* BC_P2P_PROCESSOR_DNSLISTCHECKCOMMANDMESSAGE_H_ */
