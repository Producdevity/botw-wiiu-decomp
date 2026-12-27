// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LevelFlyRise : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mHeight_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mRotRatio_s{};
    sead::SafeString mASName_s{};
    u8 mSpeedCtrl[0x0c]{};
    u8 mTurnCtrl[0x24]{};
    sead::Vector3f mStartPos{};
    be<f32> mRiseTimer{};
    be<f32> mField68{};
    be<f32> mField6c{};
    be<f32> mPrevY{};
    u8 mField74[0x08]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LevelFlyRise, mHeight_s, 0x10);
        BOTW_CHECK_OFFSET(LevelFlyRise, mSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(LevelFlyRise, mPosReduceRatio_s, 0x18);
        BOTW_CHECK_OFFSET(LevelFlyRise, mRotRatio_s, 0x1c);
        BOTW_CHECK_OFFSET(LevelFlyRise, mASName_s, 0x20);
        BOTW_CHECK_OFFSET(LevelFlyRise, mSpeedCtrl, 0x28);
        BOTW_CHECK_OFFSET(LevelFlyRise, mTurnCtrl, 0x34);
        BOTW_CHECK_OFFSET(LevelFlyRise, mStartPos, 0x58);
        BOTW_CHECK_OFFSET(LevelFlyRise, mRiseTimer, 0x64);
        BOTW_CHECK_OFFSET(LevelFlyRise, mPrevY, 0x70);
        BOTW_CHECK_OFFSET(LevelFlyRise, mField74, 0x74);
    }
};
BOTW_CHECK_SIZE(LevelFlyRise, 0x7c);

} // namespace uking::action
