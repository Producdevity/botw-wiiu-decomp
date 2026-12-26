// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BombExplode : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<f32> mTimer{};
    u8 mPad14[0x18]{};
    gptr<void> mAttackBody{};
    be<f32> mMaxRadius{};
    be<f32> mRadius{};
    be<f32> mRadiusSpeed{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BombExplode, mTimer, 0x10);
        BOTW_CHECK_OFFSET(BombExplode, mAttackBody, 0x2c);
        BOTW_CHECK_OFFSET(BombExplode, mMaxRadius, 0x30);
        BOTW_CHECK_OFFSET(BombExplode, mRadius, 0x34);
        BOTW_CHECK_OFFSET(BombExplode, mRadiusSpeed, 0x38);
    }
};
BOTW_CHECK_SIZE(BombExplode, 0x3c);

} // namespace uking::action
