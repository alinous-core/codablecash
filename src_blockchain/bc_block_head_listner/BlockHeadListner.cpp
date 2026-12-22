/*
 * BlockHeadListner.cpp
 *
 *  Created on: Dec 21, 2026
 *      Author: iizuka
 */

#include "bc_block_head_listner/BlockHeadListner.h"

#include "base_thread/SysMutex.h"
#include "base_thread/StackUnlocker.h"

#include "base_io/File.h"

#include "base/UnicodeString.h"
#include "base/StackRelease.h"

#include "random_access_file/DiskCacheManager.h"

#include "btree/Btree.h"
#include "btree/BtreeConfig.h"

#include "btreekey/BtreeKeyFactory.h"

#include "bc_block_head_listner/BlockHeightStatusDataFactory.h"

namespace codablecash {

BlockHeadListner::BlockHeadListner(const File* baseDir) {
	this->lock = new SysMutex();

	this->baseDir = baseDir->get(NAME_DIR);
	this->cacheManager = new DiskCacheManager();
	this->heightData = nullptr;
}

BlockHeadListner::~BlockHeadListner() {
	close();
	delete this->lock;
	delete this->cacheManager;
}

void BlockHeadListner::initBlank() {
	if(this->baseDir->exists()){
		this->baseDir->deleteDir();
	}
	this->baseDir->mkdirs();

	UnicodeString fileName(NAME_DATA);

	BtreeKeyFactory* keyFactory = new BtreeKeyFactory(); __STP(keyFactory);
	BlockHeightStatusDataFactory* dataFactory = new BlockHeightStatusDataFactory(); __STP(dataFactory);

	Btree btree(this->baseDir, &fileName, this->cacheManager, keyFactory, dataFactory);

	BtreeConfig config;
	config.nodeNumber = 8;
	config.defaultSize = 1024;
	config.blockSize = 32;
	btree.create(&config);
}

void BlockHeadListner::open() {
	UnicodeString fileName(NAME_DATA);

	BtreeKeyFactory* keyFactory = new BtreeKeyFactory(); __STP(keyFactory);
	BlockHeightStatusDataFactory* dataFactory = new BlockHeightStatusDataFactory(); __STP(dataFactory);

	this->heightData = new Btree(this->baseDir, &fileName, this->cacheManager, keyFactory, dataFactory);
	BtreeOpenConfig opconf;
	opconf.numDataBuffer = 256;
	opconf.numNodeBuffer = 512;
	this->heightData->open(&opconf);
}

void BlockHeadListner::close() {
	if(this->heightData != nullptr){
		this->heightData->close();
		delete this->heightData, this->heightData = nullptr;
	}
}

void BlockHeadListner::onBlockAccepted(uint64_t height,const BlockHeaderId *headerId) {
	StackUnlocker __lock(this->lock, __FILE__, __LINE__);

}


void BlockHeadListner::onVoted(const VoteBlockTransaction *voteTrx) {
	StackUnlocker __lock(this->lock, __FILE__, __LINE__);

}

void BlockHeadListner::checkMining() {
}

} /* namespace codablecash */
