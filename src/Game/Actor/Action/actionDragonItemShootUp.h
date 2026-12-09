// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DragonItemShootUp : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mFlyAwaySpeed_s{};
    gptr<const be<f32>> mContactSpeedDownXZ_s{};
    gptr<const be<f32>> mContactSpeedDownY_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DragonItemShootUp, mFlyAwaySpeed_s, 0x10);
        BOTW_CHECK_OFFSET(DragonItemShootUp, mContactSpeedDownXZ_s, 0x14);
        BOTW_CHECK_OFFSET(DragonItemShootUp, mContactSpeedDownY_s, 0x18);
        BOTW_CHECK_OFFSET(DragonItemShootUp, mTargetPos_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(DragonItemShootUp, 0x20);

} // namespace uking::action
