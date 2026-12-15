
set(testsrc
	test_dns_list_check_command.cpp
	test_network_infodb_zone.cpp
	test_network_infodb.cpp
	test_node_sync_buffer.cpp
)
handle_sub(testall "${testsrc}" test p2p/netinfo)

