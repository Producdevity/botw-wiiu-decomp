// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RangeSelectAction : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<bool>> mIsSelectEveryFrame_s{};
    gptr<const be<bool>> mIsRangeXZ_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RangeSelectAction, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(RangeSelectAction, mIsSelectEveryFrame_s, 0x24);
        BOTW_CHECK_OFFSET(RangeSelectAction, mIsRangeXZ_s, 0x28);
        BOTW_CHECK_OFFSET(RangeSelectAction, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(RangeSelectAction, 0x30);

} // namespace uking::ai
