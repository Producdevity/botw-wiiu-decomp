// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/types.h"
#include "utility/aglParameterIO.h"

namespace sead {
class WorkerMgr;
} // namespace sead

namespace ksys::world {

struct JobView {
    BOTW_PAD(0x00, 0x08);
    gptr<const void> mVtable;
};

struct JobPtrArray {
    be<s32> mPtrNum;
    be<s32> mPtrNumMax;
    gptr<gptr<JobView>> mPtrs;
};
BOTW_CHECK_SIZE(JobPtrArray, 0x0c);

class WorldInfo {
  public:
    static WorldInfo* construct(WorldInfo* self);

    BOTW_PAD(0x00, 0x20);
    gptr<const void> mParamIOVtable;
    BOTW_PAD(0x24, 0x168);
    gptr<const void> mResourceVtable;
    BOTW_PAD(0x190, 0x10);
    u8 mHandle[0x30];
    be<s32> mBufferSize;
    gptr<void> mBufferData;
};
BOTW_CHECK_SIZE(WorldInfo, 0x1d8);
BOTW_CHECK_OFFSET(WorldInfo, mParamIOVtable, 0x20);
BOTW_CHECK_OFFSET(WorldInfo, mResourceVtable, 0x18c);
BOTW_CHECK_OFFSET(WorldInfo, mHandle, 0x1a0);
BOTW_CHECK_OFFSET(WorldInfo, mBufferSize, 0x1d0);
BOTW_CHECK_OFFSET(WorldInfo, mBufferData, 0x1d4);

class DungeonEnv {
  public:
    static DungeonEnv* construct(DungeonEnv* self);

    agl::utl::IParameterIO mParamIO;
    gptr<const void> mResourceVtable;
    BOTW_PAD(0x190, 0x10);
    u8 mHandle[0x30];
    agl::utl::Parameter<s32> mParam1d0;
    agl::utl::Parameter<sead::FixedSafeString<32>> mParam1e0;
    agl::utl::Parameter<sead::FixedSafeString<32>> mParam218;
    agl::utl::IParameterObj mParamObj;
};
BOTW_CHECK_SIZE(DungeonEnv, 0x26c);
BOTW_CHECK_OFFSET(DungeonEnv, mResourceVtable, 0x18c);
BOTW_CHECK_OFFSET(DungeonEnv, mHandle, 0x1a0);
BOTW_CHECK_OFFSET(DungeonEnv, mParam1d0, 0x1d0);
BOTW_CHECK_OFFSET(DungeonEnv, mParam1e0, 0x1e0);
BOTW_CHECK_OFFSET(DungeonEnv, mParam218, 0x218);
BOTW_CHECK_OFFSET(DungeonEnv, mParamObj, 0x250);

class Manager {
  public:
    void loadWorldInfoRes();
    void calcManagers(sead::WorkerMgr* worker_mgr);

    BOTW_PAD(0x00, 0x1b4);
    u8 mWorldInfoResHandle[0x30];
    BOTW_PAD(0x1e4, 0x274);
    gptr<void> mInfoRes;
    JobPtrArray mMgrs;
    BOTW_PAD(0x468, 0x0c);
    be<u32> mFlags;
    BOTW_PAD(0x478, 0x04);
    u8 mJobQueue[0x40];
};
BOTW_CHECK_OFFSET(Manager, mWorldInfoResHandle, 0x1b4);
BOTW_CHECK_OFFSET(Manager, mInfoRes, 0x458);
BOTW_CHECK_OFFSET(Manager, mMgrs, 0x45c);
BOTW_CHECK_OFFSET(Manager, mFlags, 0x474);
BOTW_CHECK_OFFSET(Manager, mJobQueue, 0x47c);

} // namespace ksys::world
