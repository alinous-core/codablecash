/*
 * BlockHeadListner.h
 *
 *  Created on: Dec 21, 2026
 *      Author: iizuka
 */

#ifndef BC_BLOCK_HEAD_LISTNER_BLOCKHEADLISTNER_H_
#define BC_BLOCK_HEAD_LISTNER_BLOCKHEADLISTNER_H_
#include <cstdint>

namespace alinous {
class SysMutex;
class File;
class DiskCacheManager;
class Btree;
}
using namespace alinous;

namespace codablecash {

class VoteBlockTransaction;
class BlockHeaderId;

class BlockHeadListner {
public:
	static const constexpr wchar_t* NAME_DIR{L"block_head_listner"};
	static const constexpr wchar_t* NAME_DATA{L"height_data"};

	BlockHeadListner(const File* baseDir);
	virtual ~BlockHeadListner();

	void initBlank();

	void open();
	void close();

	void onBlockAccepted(uint64_t height, const BlockHeaderId* headerId);
	void onVoted(const VoteBlockTransaction* voteTrx);

	void checkMining();

private:
	File* baseDir;
	DiskCacheManager* cacheManager;

	Btree* heightData;

	SysMutex* lock;
};

} /* namespace codablecash */

#endif /* BC_BLOCK_HEAD_LISTNER_BLOCKHEADLISTNER_H_ */
