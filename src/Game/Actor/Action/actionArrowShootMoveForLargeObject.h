// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ArrowShootMoveForLargeObject : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xe4]{};
    gptr<const be<f32>> mRayCastDist_s{};
    sead::SafeString mCallSEKeyAtStick_s{};
    gptr<be<bool>> mIsReInitShoot_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ArrowShootMoveForLargeObject, mRayCastDist_s, 0xf4);
        BOTW_CHECK_OFFSET(ArrowShootMoveForLargeObject, mCallSEKeyAtStick_s, 0xf8);
        BOTW_CHECK_OFFSET(ArrowShootMoveForLargeObject, mIsReInitShoot_d, 0x100);
    }
};
BOTW_CHECK_SIZE(ArrowShootMoveForLargeObject, 0x104);

} // namespace uking::action
