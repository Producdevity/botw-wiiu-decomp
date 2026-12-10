// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerGrabThrow : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mOverThrowSpeedYB_s{};
    gptr<const be<f32>> mOverThrowSpeedFB_s{};
    gptr<const be<f32>> mOverThrowSpeedYL_s{};
    gptr<const be<f32>> mOverThrowSpeedFL_s{};
    gptr<const be<f32>> mOverThrowInertiaRate_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerGrabThrow, mOverThrowSpeedYB_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerGrabThrow, mOverThrowSpeedFB_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerGrabThrow, mOverThrowSpeedYL_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerGrabThrow, mOverThrowSpeedFL_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerGrabThrow, mOverThrowInertiaRate_s, 0x24);
    }
};
BOTW_CHECK_SIZE(PlayerGrabThrow, 0x28);

} // namespace uking::action
