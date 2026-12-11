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

    void loadShopGameDataInfo(const sead::SafeString& path);
    u32 getRevivalFlagHandle(const sead::SafeString& actor_name,
                             const map::MubinIter* mubin_iter) const;
    void allocParam1();
    void allocRetryBuffer(sead::Heap* heap);
    void startSyncOnLoadEnd();

    gptr<const void> mVtable;
    BOTW_PAD(0x04, 0x6b0);
    u8 mShopGameDataInfoHandle[0x30];
    ByamlIterStorage mShopAreaInfoValues;
    gptr<const void> mShopAreaInfoHashes;
    ByamlIterStorage mShopSoldOutInfoValues;
    gptr<const void> mShopSoldOutInfoHashes;
    BOTW_PAD(0x6fc, 0x10);
    gptr<gptr<TriggerParam>> mParamBufferPtr;
    BOTW_PAD(0x710, 0x10);
    gptr<TriggerParam> mFlagBuffer1;
    gptr<TriggerParam> mFlagBuffer;
    gptr<TriggerParam> mRetryBuffer;
    gptr<TriggerParam> mGimmickResetBuffer;
    be<u32> mBitFlags;
    BOTW_PAD(0x734, 0x0c);
    be<u32> mFlagHandleVersion;
    BOTW_PAD(0x744, 0x80);
    gptr<void> mMapNameProvider;
    BOTW_PAD(0x7c8, 0x50);
    be<s32> mSyncStep;
};
BOTW_CHECK_OFFSET(Manager, mShopGameDataInfoHandle, 0x6b4);
BOTW_CHECK_OFFSET(Manager, mShopAreaInfoValues, 0x6e4);
BOTW_CHECK_OFFSET(Manager, mShopAreaInfoHashes, 0x6ec);
BOTW_CHECK_OFFSET(Manager, mShopSoldOutInfoValues, 0x6f0);
BOTW_CHECK_OFFSET(Manager, mShopSoldOutInfoHashes, 0x6f8);
BOTW_CHECK_OFFSET(Manager, mParamBufferPtr, 0x70c);
BOTW_CHECK_OFFSET(Manager, mFlagBuffer1, 0x720);
BOTW_CHECK_OFFSET(Manager, mFlagBuffer, 0x724);
BOTW_CHECK_OFFSET(Manager, mRetryBuffer, 0x728);
BOTW_CHECK_OFFSET(Manager, mBitFlags, 0x730);
BOTW_CHECK_OFFSET(Manager, mFlagHandleVersion, 0x740);
BOTW_CHECK_OFFSET(Manager, mMapNameProvider, 0x7c4);
BOTW_CHECK_OFFSET(Manager, mSyncStep, 0x818);

} // namespace ksys::gdt
