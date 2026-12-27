// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerWaterFall : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mSpeedClimb_s{};
    gptr<gptr<ksys::Rail>> mRailPtr_d{};
    gptr<sead::Vector3f> mFrontDir_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerWaterFall, mSpeedClimb_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerWaterFall, mRailPtr_d, 0x18);
        BOTW_CHECK_OFFSET(PlayerWaterFall, mFrontDir_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(PlayerWaterFall, 0x20);

} // namespace uking::action
