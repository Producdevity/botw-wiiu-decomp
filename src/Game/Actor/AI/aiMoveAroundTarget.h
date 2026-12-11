// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MoveAroundTarget : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mTurnTimeBase_s{};
    gptr<const be<s32>> mTurnTimeRand_s{};
    gptr<const be<f32>> mStartRange_s{};
    gptr<const be<f32>> mEndRange_s{};
    gptr<const be<f32>> mChangeRangeRate_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<f32> mVec38[3]{};
    u8 mPad44[0x0c]{};
    be<f32> mRange50{};
    be<f32> mRange54{};
    be<f32> mRangeRate58{};
    be<f32> mTurnTimer5C{};
    be<s32> mTurnMin60{};
    be<s32> mTurnMax64{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MoveAroundTarget, mTurnTimeBase_s, 0x20);
        BOTW_CHECK_OFFSET(MoveAroundTarget, mTurnTimeRand_s, 0x24);
        BOTW_CHECK_OFFSET(MoveAroundTarget, mStartRange_s, 0x28);
        BOTW_CHECK_OFFSET(MoveAroundTarget, mEndRange_s, 0x2c);
        BOTW_CHECK_OFFSET(MoveAroundTarget, mChangeRangeRate_s, 0x30);
        BOTW_CHECK_OFFSET(MoveAroundTarget, mTargetPos_d, 0x34);
        BOTW_CHECK_OFFSET(MoveAroundTarget, mVec38, 0x38);
        BOTW_CHECK_OFFSET(MoveAroundTarget, mRange50, 0x50);
        BOTW_CHECK_OFFSET(MoveAroundTarget, mRange54, 0x54);
        BOTW_CHECK_OFFSET(MoveAroundTarget, mRangeRate58, 0x58);
        BOTW_CHECK_OFFSET(MoveAroundTarget, mTurnTimer5C, 0x5c);
        BOTW_CHECK_OFFSET(MoveAroundTarget, mTurnMin60, 0x60);
        BOTW_CHECK_OFFSET(MoveAroundTarget, mTurnMax64, 0x64);
    }
};
BOTW_CHECK_SIZE(MoveAroundTarget, 0x68);

} // namespace uking::ai
