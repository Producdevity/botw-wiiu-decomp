// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LevelFlyRise : public ksys::act::ai::Action {
  public:
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mHeight_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mRotRatio_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LevelFlyRise, mHeight_s, 0x10);
        BOTW_CHECK_OFFSET(LevelFlyRise, mSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(LevelFlyRise, mPosReduceRatio_s, 0x18);
        BOTW_CHECK_OFFSET(LevelFlyRise, mRotRatio_s, 0x1c);
        BOTW_CHECK_OFFSET(LevelFlyRise, mASName_s, 0x20);
    }
};
BOTW_CHECK_SIZE(LevelFlyRise, 0x28);

} // namespace uking::action
