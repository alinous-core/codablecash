

set(__src
	AbstractShardExtentionValidator.cpp
	BlockchainController.cpp
	BlockchainStatusCache.cpp
	BlockHead.cpp
	BlockHeadElement.cpp
	BlockIdChangedException.cpp
	BlockStack.cpp
	BlockStackElement.cpp
	HeadBlockDetector.cpp
	IBlockchainStoreProvider.cpp
	ZoneStatusCache.cpp
)
handle_sub(codablecashlib "${__src}" blockchain bc_status_cache)

