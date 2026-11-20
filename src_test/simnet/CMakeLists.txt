
set(testsrc
	test_array_network_seeder.cpp
	test_nameinfo.cpp
	test_sim_config.cpp
	test_simnet_client.cpp
	test_single_network.cpp
)
handle_sub(testall "${testsrc}" test simnet)




