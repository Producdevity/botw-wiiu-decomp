// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KorokPotRootAI : public ksys::act::ai::Ai {
  public:
    static KorokPotRootAI* construct(KorokPotRootAI* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();
    void calc_();

  protected:
    gptr<const be<f32>> mCrayLaunchSpeedRate_s{};
    gptr<const be<f32>> mCrayLaunchAngularSpeed_s{};
    gptr<const be<f32>> mCrayLaunchSpeed_m{};
    gptr<const be<bool>> mIsCrayShot_m{};
    be<f32> mMtx30[12]{};
    u8 mFlag60{};
    u8 mFlag61{};
    u8 mPad62[2]{};
    be<f32> mTimer64{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KorokPotRootAI, mCrayLaunchSpeedRate_s, 0x20);
        BOTW_CHECK_OFFSET(KorokPotRootAI, mCrayLaunchAngularSpeed_s, 0x24);
        BOTW_CHECK_OFFSET(KorokPotRootAI, mCrayLaunchSpeed_m, 0x28);
        BOTW_CHECK_OFFSET(KorokPotRootAI, mIsCrayShot_m, 0x2c);
        BOTW_CHECK_OFFSET(KorokPotRootAI, mMtx30, 0x30);
        BOTW_CHECK_OFFSET(KorokPotRootAI, mFlag60, 0x60);
        BOTW_CHECK_OFFSET(KorokPotRootAI, mFlag61, 0x61);
        BOTW_CHECK_OFFSET(KorokPotRootAI, mTimer64, 0x64);
    }
};
BOTW_CHECK_SIZE(KorokPotRootAI, 0x68);

} // namespace uking::ai
