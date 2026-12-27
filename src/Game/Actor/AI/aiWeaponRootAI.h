// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WeaponRootAI : public ksys::act::ai::Ai {
  public:
    static WeaponRootAI* construct(WeaponRootAI* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isChangeable() const;

  protected:
    u8 mStatePad[0x44]{};
    gptr<const be<f32>> mBlinkFrame_s{};
    gptr<const be<f32>> mFallOutSpeed_s{};
    gptr<const be<f32>> mLandNoiseLevel_s{};
    gptr<const be<bool>> mIsFixedPlace_m{};
    gptr<const be<bool>> mIsEmitLandNoise_m{};
    u8 mStatePad78[0x1c]{};
    u8 mFlag94{};
    u8 mPad95[3]{};
    BOTW_PAD(0x98, 0x10);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WeaponRootAI, mBlinkFrame_s, 0x64);
        BOTW_CHECK_OFFSET(WeaponRootAI, mFallOutSpeed_s, 0x68);
        BOTW_CHECK_OFFSET(WeaponRootAI, mLandNoiseLevel_s, 0x6c);
        BOTW_CHECK_OFFSET(WeaponRootAI, mIsFixedPlace_m, 0x70);
        BOTW_CHECK_OFFSET(WeaponRootAI, mIsEmitLandNoise_m, 0x74);
        BOTW_CHECK_OFFSET(WeaponRootAI, mFlag94, 0x94);
    }
};
BOTW_CHECK_SIZE(WeaponRootAI, 0xa8);

} // namespace uking::ai
