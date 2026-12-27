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
    struct RawVec3 {
        be<u32> x;
        be<u32> y;
        be<u32> z;
    };

    void onStageInit(s32 stage_type, u8 flag_a, u8 flag_b);
    void loadWorldInfoRes();
    void calcManagers(sead::WorkerMgr* worker_mgr);

    BOTW_PAD(0x00, 0x14);
    agl::utl::IParameterIO mWorldInfoParamIO;
    BOTW_PAD(0x1a0, 0x14);
    u8 mWorldInfoResHandle[0x30];
    be<s32> mPresetCount;
    gptr<u8> mPresets;
    agl::utl::IParameterIO mDungeonEnvParamIO;
    BOTW_PAD(0x378, 0x14);
    u8 mDungeonEnvResHandle[0x30];
    agl::utl::Parameter<f32> mDgnParam3bc;
    agl::utl::Parameter<sead::FixedSafeString<32>> mDgnParam3cc;
    agl::utl::Parameter<sead::FixedSafeString<32>> mDgnParam404;
    agl::utl::IParameterObj mDgnParamObj;
    gptr<void> mInfoRes;
    JobPtrArray mMgrs;
    BOTW_PAD(0x468, 0x0c);
    be<u32> mFlags;
    BOTW_PAD(0x478, 0x04);
    u8 mJobQueue[0x40];
    BOTW_PAD(0x4bc, 0x44);
    RawVec3 mPos500;
    RawVec3 mPos50c;
    RawVec3 mPos518;
    RawVec3 mPos524;
    be<s32> mStageType;
    be<s32> mCurStageType;
    be<u32> mField538;
    be<s32> mField53c;
    be<u32> mField540;
    u8 mField544;
    BOTW_PAD(0x545, 0x03);
    be<u32> mPresetWeights[20];
    be<u32> mField598;
    be<u32> mField59c;
    be<u32> mField5a0;
    be<u32> mField5a4;
    be<u32> mField5a8;
    be<u32> mField5ac;
    be<u32> mField5b0;
    be<u32> mField5b4;
    be<u32> mField5b8;
    be<u32> mField5bc;
    be<u32> mField5c0;
    be<u32> mField5c4;
    be<u32> mField5c8;
    be<u32> mField5cc;
    be<u32> mField5d0;
    be<u32> mField5d4;
    be<u32> mField5d8;
    be<u32> mField5dc;
    be<u32> mField5e0;
    be<u32> mField5e4;
    be<u32> mField5e8;
    be<u32> mField5ec;
    be<u32> mField5f0;
    BOTW_PAD(0x5f4, 0x04);
    be<u32> mField5f8;
    be<u32> mField5fc;
    be<u32> mField600;
    be<u32> mField604;
    be<u32> mField608;
    be<u32> mField60c;
    be<u32> mField610;
    be<u32> mField614;
    be<u32> mField618;
    be<u32> mField61c;
    be<u32> mField620;
    be<u32> mField624;
    be<u32> mField628;
    be<u32> mField62c;
    be<u32> mField630;
    BOTW_PAD(0x634, 0x0c);
    be<u32> mField640;
    BOTW_PAD(0x644, 0x04);
    u8 mParamsInitialized;
    u8 mField649;
    u8 mField64a;
    u8 mField64b;
    u8 mField64c;
    u8 mField64d;
    u8 mField64e;
    BOTW_PAD(0x64f, 0x01);
    u8 mFlag650;
    u8 mFlag651;
    u8 mField652;
    u8 mField653;
};
BOTW_CHECK_OFFSET(Manager, mWorldInfoParamIO, 0x14);
BOTW_CHECK_OFFSET(Manager, mWorldInfoResHandle, 0x1b4);
BOTW_CHECK_OFFSET(Manager, mPresetCount, 0x1e4);
BOTW_CHECK_OFFSET(Manager, mPresets, 0x1e8);
BOTW_CHECK_OFFSET(Manager, mDungeonEnvParamIO, 0x1ec);
BOTW_CHECK_OFFSET(Manager, mDungeonEnvResHandle, 0x38c);
BOTW_CHECK_OFFSET(Manager, mDgnParam3bc, 0x3bc);
BOTW_CHECK_OFFSET(Manager, mDgnParam3cc, 0x3cc);
BOTW_CHECK_OFFSET(Manager, mDgnParam404, 0x404);
BOTW_CHECK_OFFSET(Manager, mDgnParamObj, 0x43c);
BOTW_CHECK_OFFSET(Manager, mInfoRes, 0x458);
BOTW_CHECK_OFFSET(Manager, mMgrs, 0x45c);
BOTW_CHECK_OFFSET(Manager, mFlags, 0x474);
BOTW_CHECK_OFFSET(Manager, mJobQueue, 0x47c);
BOTW_CHECK_OFFSET(Manager, mPos500, 0x500);
BOTW_CHECK_OFFSET(Manager, mPos518, 0x518);
BOTW_CHECK_OFFSET(Manager, mStageType, 0x530);
BOTW_CHECK_OFFSET(Manager, mCurStageType, 0x534);
BOTW_CHECK_OFFSET(Manager, mPresetWeights, 0x548);
BOTW_CHECK_OFFSET(Manager, mField598, 0x598);
BOTW_CHECK_OFFSET(Manager, mField5f8, 0x5f8);
BOTW_CHECK_OFFSET(Manager, mField640, 0x640);
BOTW_CHECK_OFFSET(Manager, mParamsInitialized, 0x648);
BOTW_CHECK_OFFSET(Manager, mFlag650, 0x650);
BOTW_CHECK_OFFSET(Manager, mFlag651, 0x651);
BOTW_CHECK_OFFSET(Manager, mField653, 0x653);

} // namespace ksys::world
