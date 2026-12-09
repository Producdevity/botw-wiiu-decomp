// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KeeseRoam : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mMinOffsetY_s{};
    gptr<const be<f32>> mMaxOffsetY_s{};
    gptr<const be<f32>> mRoamRadius_s{};
    gptr<const be<f32>> mMinMoveDist_s{};
    gptr<const be<f32>> mMaxMoveDist_s{};
    gptr<const be<f32>> mNoWaitRatio_s{};
    gptr<sead::Vector3f> mCentralPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KeeseRoam, mMinOffsetY_s, 0x20);
        BOTW_CHECK_OFFSET(KeeseRoam, mMaxOffsetY_s, 0x24);
        BOTW_CHECK_OFFSET(KeeseRoam, mRoamRadius_s, 0x28);
        BOTW_CHECK_OFFSET(KeeseRoam, mMinMoveDist_s, 0x2c);
        BOTW_CHECK_OFFSET(KeeseRoam, mMaxMoveDist_s, 0x30);
        BOTW_CHECK_OFFSET(KeeseRoam, mNoWaitRatio_s, 0x34);
        BOTW_CHECK_OFFSET(KeeseRoam, mCentralPos_d, 0x38);
    }
};
BOTW_CHECK_SIZE(KeeseRoam, 0x3c);

} // namespace uking::ai
