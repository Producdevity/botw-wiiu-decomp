// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/types.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
class Framework;
} // namespace sead

namespace ksys::map {
class MubinIter;
} // namespace ksys::map

namespace ksys::gdt {

struct TriggerParam;

struct ByamlIterStorage {
    gptr<const u8> mData;
    gptr<const u8> mRootNode;
};
BOTW_CHECK_SIZE(ByamlIterStorage, 0x08);

class Manager {
  public:
    enum BitFlag : u32 {
        SyncFlags = 0x100u,
        SyncOnLoadEnd = 0x200u,
        NoFlagsLoaded = 0x2000u,
        DisableRevival = 0x40000u,
    };

    void init(sead::Heap* heap, sead::Framework* framework);
    void loadShopGameDataInfo(const sead::SafeString& path);
    u32 getRevivalFlagHandle(const sead::SafeString& actor_name,
                             const map::MubinIter* mubin_iter) const;
    void allocParam1();
    void allocRetryBuffer(sead::Heap* heap);
    void syncStart();
    void startSyncOnLoadEnd();
    void fixQuestFlags();
    void fixQuestFlagsDlc2();

    gptr<const void> mVtable;
    BOTW_PAD(0x04, 0x1c);
    gptr<sead::Heap> mHeap;
    gptr<sead::Heap> mSaveAreaHeap;
    gptr<sead::Heap> mComHeap;
    BOTW_PAD(0x2c, 0x688);
    u8 mShopGameDataInfoHandle[0x30];
    ByamlIterStorage mShopAreaInfoValues;
    gptr<const void> mShopAreaInfoHashes;
    ByamlIterStorage mShopSoldOutInfoValues;
    gptr<const void> mShopSoldOutInfoHashes;
    gptr<gptr<TriggerParam>> mParamBufferPtr2;
    gptr<gptr<TriggerParam>> mFlagBufferPtr2;
    u8 mParam2Flag;
    u8 mParam2HasCopy;
    u8 mParam2ReadOnly;
    BOTW_PAD(0x707, 0x05);
    gptr<gptr<TriggerParam>> mParamBufferPtr;
    gptr<gptr<TriggerParam>> mFlagBufferPtr1;
    u8 mParam1Flag;
    u8 mParam1HasCopy;
    u8 mParam1ReadOnly;
    BOTW_PAD(0x717, 0x05);
    gptr<void> mLogBuf;
    gptr<TriggerParam> mFlagBuffer1;
    gptr<TriggerParam> mFlagBuffer;
    gptr<TriggerParam> mRetryBuffer;
    gptr<TriggerParam> mGimmickResetBuffer;
    be<u32> mBitFlags;
    BOTW_PAD(0x734, 0x08);
    be<u32> mField73c;
    be<u32> mFlagHandleVersion;
    BOTW_PAD(0x744, 0x20);
    u8 mCriticalSection[0x48];
    gptr<void> mInitCallback;
    BOTW_PAD(0x7b0, 0x14);
    gptr<void> mMapNameProvider;
    BOTW_PAD(0x7c8, 0x50);
    be<s32> mSyncStep;
};
BOTW_CHECK_OFFSET(Manager, mHeap, 0x20);
BOTW_CHECK_OFFSET(Manager, mSaveAreaHeap, 0x24);
BOTW_CHECK_OFFSET(Manager, mComHeap, 0x28);
BOTW_CHECK_OFFSET(Manager, mShopGameDataInfoHandle, 0x6b4);
BOTW_CHECK_OFFSET(Manager, mShopAreaInfoValues, 0x6e4);
BOTW_CHECK_OFFSET(Manager, mShopAreaInfoHashes, 0x6ec);
BOTW_CHECK_OFFSET(Manager, mShopSoldOutInfoValues, 0x6f0);
BOTW_CHECK_OFFSET(Manager, mShopSoldOutInfoHashes, 0x6f8);
BOTW_CHECK_OFFSET(Manager, mParamBufferPtr2, 0x6fc);
BOTW_CHECK_OFFSET(Manager, mFlagBufferPtr2, 0x700);
BOTW_CHECK_OFFSET(Manager, mParam2Flag, 0x704);
BOTW_CHECK_OFFSET(Manager, mParam2HasCopy, 0x705);
BOTW_CHECK_OFFSET(Manager, mParam2ReadOnly, 0x706);
BOTW_CHECK_OFFSET(Manager, mParamBufferPtr, 0x70c);
BOTW_CHECK_OFFSET(Manager, mFlagBufferPtr1, 0x710);
BOTW_CHECK_OFFSET(Manager, mParam1Flag, 0x714);
BOTW_CHECK_OFFSET(Manager, mParam1HasCopy, 0x715);
BOTW_CHECK_OFFSET(Manager, mParam1ReadOnly, 0x716);
BOTW_CHECK_OFFSET(Manager, mLogBuf, 0x71c);
BOTW_CHECK_OFFSET(Manager, mFlagBuffer1, 0x720);
BOTW_CHECK_OFFSET(Manager, mFlagBuffer, 0x724);
BOTW_CHECK_OFFSET(Manager, mRetryBuffer, 0x728);
BOTW_CHECK_OFFSET(Manager, mBitFlags, 0x730);
BOTW_CHECK_OFFSET(Manager, mField73c, 0x73c);
BOTW_CHECK_OFFSET(Manager, mFlagHandleVersion, 0x740);
BOTW_CHECK_OFFSET(Manager, mCriticalSection, 0x764);
BOTW_CHECK_OFFSET(Manager, mInitCallback, 0x7ac);
BOTW_CHECK_OFFSET(Manager, mMapNameProvider, 0x7c4);
BOTW_CHECK_OFFSET(Manager, mSyncStep, 0x818);

} // namespace ksys::gdt
