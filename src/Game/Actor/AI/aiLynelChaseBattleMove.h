// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LynelChaseBattleMove : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mSlowDownDist_s{};
    gptr<const be<f32>> mSpeedUpDist_s{};
    gptr<const be<f32>> mBaseDist_s{};
    gptr<const be<f32>> mOutDist_s{};
    gptr<const be<f32>> mCloseStartDist_s{};
    BOTW_PAD(0x34, 0x4);
    be<f32> mField38{};
    be<f32> mField3c{};
    be<f32> mField40{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelChaseBattleMove, mSlowDownDist_s, 0x20);
        BOTW_CHECK_OFFSET(LynelChaseBattleMove, mSpeedUpDist_s, 0x24);
        BOTW_CHECK_OFFSET(LynelChaseBattleMove, mBaseDist_s, 0x28);
        BOTW_CHECK_OFFSET(LynelChaseBattleMove, mOutDist_s, 0x2c);
        BOTW_CHECK_OFFSET(LynelChaseBattleMove, mCloseStartDist_s, 0x30);
        BOTW_CHECK_OFFSET(LynelChaseBattleMove, mField38, 0x38);
        BOTW_CHECK_OFFSET(LynelChaseBattleMove, mField3c, 0x3c);
        BOTW_CHECK_OFFSET(LynelChaseBattleMove, mField40, 0x40);
    }
};
BOTW_CHECK_SIZE(LynelChaseBattleMove, 0x44);

} // namespace uking::ai
