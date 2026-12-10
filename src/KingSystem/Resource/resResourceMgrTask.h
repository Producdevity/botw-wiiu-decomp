// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/types.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys::res {

struct ResourceUnitView {
    BOTW_PAD(0x00, 0x5c);
    gptr<void> mCache;
    BOTW_PAD(0x60, 0x2c);
    u8 mTask1[0xe8];
    u8 mTask3[0x40];
};
BOTW_CHECK_OFFSET(ResourceUnitView, mCache, 0x5c);
BOTW_CHECK_OFFSET(ResourceUnitView, mTask1, 0x8c);
BOTW_CHECK_OFFSET(ResourceUnitView, mTask3, 0x174);

class ResourceMgrTask {
  public:
    void systemCalc_();
    void requestDeleteUnit(gptr<ResourceUnitView>* p_unit);
    void requestClearCacheForSync(gptr<ResourceUnitView>* p_unit, bool clear_immediately,
                                  bool delete_immediately);
    ResourceUnitView* clearCachesAndGetUnit(const void* arg);

    BOTW_PAD(0x00, 0xe4);
    gptr<u8> mResourceControlThread;
    gptr<void> mResourceMemoryThread;
    BOTW_PAD(0xec, 0x14);
    gptr<void> mTask1;
    BOTW_PAD(0x104, 0x04);
    gptr<void> mClearCachesTask;
    BOTW_PAD(0x10c, 0x100);
    u8 mUnitClearCacheForSyncFn[0x30];
    u8 mClearCachesFn[0x78];
    u8 mUnitDeleteFn[0x10];
    u8 mUnitPool[0x20];
    BOTW_PAD(0x2e4, 0x486c4);
    gptr<void> mTexHandleMgr;
};
BOTW_CHECK_OFFSET(ResourceMgrTask, mResourceControlThread, 0xe4);
BOTW_CHECK_OFFSET(ResourceMgrTask, mResourceMemoryThread, 0xe8);
BOTW_CHECK_OFFSET(ResourceMgrTask, mTask1, 0x100);
BOTW_CHECK_OFFSET(ResourceMgrTask, mClearCachesTask, 0x108);
BOTW_CHECK_OFFSET(ResourceMgrTask, mUnitClearCacheForSyncFn, 0x20c);
BOTW_CHECK_OFFSET(ResourceMgrTask, mClearCachesFn, 0x23c);
BOTW_CHECK_OFFSET(ResourceMgrTask, mUnitDeleteFn, 0x2b4);
BOTW_CHECK_OFFSET(ResourceMgrTask, mUnitPool, 0x2c4);
BOTW_CHECK_OFFSET(ResourceMgrTask, mTexHandleMgr, 0x489a8);

} // namespace ksys::res
