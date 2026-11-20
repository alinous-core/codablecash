/*
 * test_nameinfo.cpp
 *
 *  Created on: Oct 18, 2026
 *      Author: iizuka
 */
#include "test_utils/t_macros.h"

#include "base/ArrayList.h"

// https://docs.oracle.com/cd/E19455-01/806-2730/sockets-136/index.html
// https://manpages.debian.org/jessie/manpages-ja-dev/getnameinfo.3.ja.html

TEST_GROUP(TestNameInfoGroup) {
	TEST_SETUP(){}
	TEST_TEARDOWN(){}
};


TEST(TestNameInfoGroup, case01){
	UnicodeString* hostName = Os::getHostname(); __STP(hostName);
	CHECK(hostName != nullptr);

	ArrayList<UnicodeString>* list = Os::getIpAddress(hostName, false); __STP(list);
	list->setDeleteOnExit(true);

	UnicodeString* ipaddress = list->get(0);
	CHECK(ipaddress != nullptr);

	UnicodeString* h = Os::getHostFromIp(ipaddress); __STP(h);
}

TEST(TestNameInfoGroup, case02){
	UnicodeString* hostName = Os::getHostname(); __STP(hostName);
	CHECK(hostName != nullptr);

	ArrayList<UnicodeString>* list = Os::getIpAddress(hostName, true); __STP(list);
	list->setDeleteOnExit(true);

	UnicodeString* ipaddress = list->get(0);
	CHECK(ipaddress != nullptr);

	UnicodeString* h = Os::getHostFromIp(ipaddress); __STP(h);
}
