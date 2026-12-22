

set(__src
	BlockHeadListner.cpp
	BlockHeightStatus.cpp
	BlockHeightStatusDataFactory.cpp
	BlockVotingStatus.cpp
)
handle_sub(codablecashlib "${__src}" blockchain bc_block_head_listner)
