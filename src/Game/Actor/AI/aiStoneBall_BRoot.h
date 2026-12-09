// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class StoneBall_BRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mWeaponImpulseAmplifyPower_s{};
    gptr<const be<f32>> mBombImpulseAmplifyPower_s{};
    gptr<const be<f32>> mDoubleBombImpulseAmplifyPower_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StoneBall_BRoot, mWeaponImpulseAmplifyPower_s, 0x20);
        BOTW_CHECK_OFFSET(StoneBall_BRoot, mBombImpulseAmplifyPower_s, 0x24);
        BOTW_CHECK_OFFSET(StoneBall_BRoot, mDoubleBombImpulseAmplifyPower_s, 0x28);
    }
};
BOTW_CHECK_SIZE(StoneBall_BRoot, 0x2c);

} // namespace uking::ai
