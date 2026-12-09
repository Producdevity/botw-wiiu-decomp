// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkAddLinearImpulse : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mPower_s{};
    gptr<const sead::Vector3f> mDirection_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkAddLinearImpulse, mPower_s, 0x10);
        BOTW_CHECK_OFFSET(ForkAddLinearImpulse, mDirection_s, 0x14);
    }
};
BOTW_CHECK_SIZE(ForkAddLinearImpulse, 0x18);

} // namespace uking::action
