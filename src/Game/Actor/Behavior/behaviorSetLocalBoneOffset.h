// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetLocalBoneOffset : public ksys::act::ai::Behavior {
  public:
    static void destroy(SetLocalBoneOffset* self, u32 flags);
    bool init_(sead::Heap* heap);
    void enter();
    void leave();

  protected:
    sead::SafeString mBoneNameParam;
    gptr<const sead::Vector3f> mRotParam;
    gptr<const sead::Vector3f> mOffsetParam;
    be<u32> mBoneOffsetNode;
    BOTW_PAD(0x28, 0x14);
    be<u32> mBoneName;
    BOTW_PAD(0x40, 0x1c);
    be<u32> mOffsetVec;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetLocalBoneOffset, mBoneNameParam, 0x14);
        BOTW_CHECK_OFFSET(SetLocalBoneOffset, mRotParam, 0x1c);
        BOTW_CHECK_OFFSET(SetLocalBoneOffset, mOffsetParam, 0x20);
        BOTW_CHECK_OFFSET(SetLocalBoneOffset, mBoneOffsetNode, 0x24);
        BOTW_CHECK_OFFSET(SetLocalBoneOffset, mBoneName, 0x3c);
        BOTW_CHECK_OFFSET(SetLocalBoneOffset, mOffsetVec, 0x5c);
    }
};

} // namespace uking::behavior
