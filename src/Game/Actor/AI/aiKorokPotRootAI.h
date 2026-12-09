// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KorokPotRootAI : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mCrayLaunchSpeedRate_s{};
    gptr<const be<f32>> mCrayLaunchAngularSpeed_s{};
    gptr<const be<f32>> mCrayLaunchSpeed_m{};
    gptr<const be<bool>> mIsCrayShot_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KorokPotRootAI, mCrayLaunchSpeedRate_s, 0x20);
        BOTW_CHECK_OFFSET(KorokPotRootAI, mCrayLaunchAngularSpeed_s, 0x24);
        BOTW_CHECK_OFFSET(KorokPotRootAI, mCrayLaunchSpeed_m, 0x28);
        BOTW_CHECK_OFFSET(KorokPotRootAI, mIsCrayShot_m, 0x2c);
    }
};
BOTW_CHECK_SIZE(KorokPotRootAI, 0x30);

} // namespace uking::ai
