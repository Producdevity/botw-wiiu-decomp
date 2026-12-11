// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class SetLocalBoneOffsetRandom : public ksys::act::ai::Behavior {
  public:
    static void destroy(SetLocalBoneOffsetRandom* self, u32 flags);
    bool init_(void* heap);
    void enter();
    void leave();

  protected:
    sead::SafeString mBoneNameParam;
    gptr<const sead::Vector3f> mMaxPos;
    gptr<const sead::Vector3f> mMinPos;
    gptr<const sead::Vector3f> mMaxRot;
    gptr<const sead::Vector3f> mMinRot;
    be<u32> mBoneOffsetNode;
    BOTW_PAD(0x30, 0x14);
    be<u32> mBoneName;
    BOTW_PAD(0x48, 0x1c);
    be<u32> mOffsetMtx;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetLocalBoneOffsetRandom, mBoneNameParam, 0x14);
        BOTW_CHECK_OFFSET(SetLocalBoneOffsetRandom, mMaxPos, 0x1c);
        BOTW_CHECK_OFFSET(SetLocalBoneOffsetRandom, mMinPos, 0x20);
        BOTW_CHECK_OFFSET(SetLocalBoneOffsetRandom, mMaxRot, 0x24);
        BOTW_CHECK_OFFSET(SetLocalBoneOffsetRandom, mMinRot, 0x28);
        BOTW_CHECK_OFFSET(SetLocalBoneOffsetRandom, mBoneOffsetNode, 0x2c);
        BOTW_CHECK_OFFSET(SetLocalBoneOffsetRandom, mBoneName, 0x44);
        BOTW_CHECK_OFFSET(SetLocalBoneOffsetRandom, mOffsetMtx, 0x64);
    }
};

} // namespace uking::behavior
