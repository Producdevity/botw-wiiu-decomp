// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class DominoRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mPointVelTh_s{};
    gptr<const be<f32>> mLinearRate_s{};
    gptr<const be<f32>> mAngRate_s{};
    gptr<const be<f32>> mCheckHeightRate_s{};
    gptr<const be<f32>> mFriction_s{};
    gptr<const be<bool>> mIsIgnoreWater_s{};
    gptr<const be<bool>> mIsBreakable_m{};
    gptr<const be<bool>> mEnableToEmitSpEffect_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DominoRoot, mPointVelTh_s, 0x20);
        BOTW_CHECK_OFFSET(DominoRoot, mLinearRate_s, 0x24);
        BOTW_CHECK_OFFSET(DominoRoot, mAngRate_s, 0x28);
        BOTW_CHECK_OFFSET(DominoRoot, mCheckHeightRate_s, 0x2c);
        BOTW_CHECK_OFFSET(DominoRoot, mFriction_s, 0x30);
        BOTW_CHECK_OFFSET(DominoRoot, mIsIgnoreWater_s, 0x34);
        BOTW_CHECK_OFFSET(DominoRoot, mIsBreakable_m, 0x38);
        BOTW_CHECK_OFFSET(DominoRoot, mEnableToEmitSpEffect_m, 0x3c);
    }
};
BOTW_CHECK_SIZE(DominoRoot, 0x40);

} // namespace uking::ai
