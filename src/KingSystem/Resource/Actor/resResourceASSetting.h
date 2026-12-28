// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/types.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys::res {

class ASSetting {
  public:
    static ASSetting* construct(ASSetting* self);

    BOTW_PAD(0x00, 0x20);
    gptr<const void> mVtable{};
    sead::FixedSafeString<64> mType{};
    BOTW_PAD(0x70, 0x11c);
    u8 mResourceBase[0x20]{};
    be<s32> mBlenderBoneCount{};
    gptr<void> mBlenderBones{};
    u8 mBlenderBoneList[0x24]{};
};
BOTW_CHECK_OFFSET(ASSetting, mVtable, 0x20);
BOTW_CHECK_OFFSET(ASSetting, mType, 0x24);
BOTW_CHECK_OFFSET(ASSetting, mResourceBase, 0x18c);
BOTW_CHECK_OFFSET(ASSetting, mBlenderBoneCount, 0x1ac);
BOTW_CHECK_OFFSET(ASSetting, mBlenderBones, 0x1b0);
BOTW_CHECK_OFFSET(ASSetting, mBlenderBoneList, 0x1b4);
BOTW_CHECK_SIZE(ASSetting, 0x1d8);

class ASSettingMgr {
  public:
    void init(const sead::SafeString& config_path, sead::Heap* heap);

    BOTW_PAD(0x00, 0x14);
    u8 mHandle[0x30];
};
BOTW_CHECK_OFFSET(ASSettingMgr, mHandle, 0x14);

} // namespace ksys::res
