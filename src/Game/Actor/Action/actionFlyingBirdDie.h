// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FlyingBirdDie : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x84]{};
    gptr<const be<f32>> mEnableHitGroundCheckTimer_s{};
    gptr<const be<bool>> mIsChangeStateFallOnce_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FlyingBirdDie, mEnableHitGroundCheckTimer_s, 0x94);
        BOTW_CHECK_OFFSET(FlyingBirdDie, mIsChangeStateFallOnce_s, 0x98);
    }
};
BOTW_CHECK_SIZE(FlyingBirdDie, 0x9c);

} // namespace uking::action
