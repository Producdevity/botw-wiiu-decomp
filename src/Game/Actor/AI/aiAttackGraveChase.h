// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AttackGraveChase : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mActionTime_s{};
    gptr<const be<s32>> mNearTime_s{};
    gptr<const be<f32>> mEndHeight_s{};
    gptr<const be<f32>> mEndNear_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    be<f32> mTimer{};
    u8 mIsNear{};
    BOTW_PAD(0x39, 3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AttackGraveChase, mActionTime_s, 0x20);
        BOTW_CHECK_OFFSET(AttackGraveChase, mNearTime_s, 0x24);
        BOTW_CHECK_OFFSET(AttackGraveChase, mEndHeight_s, 0x28);
        BOTW_CHECK_OFFSET(AttackGraveChase, mEndNear_s, 0x2c);
        BOTW_CHECK_OFFSET(AttackGraveChase, mTargetActor_d, 0x30);
        BOTW_CHECK_OFFSET(AttackGraveChase, mTimer, 0x34);
        BOTW_CHECK_OFFSET(AttackGraveChase, mIsNear, 0x38);
    }
};
BOTW_CHECK_SIZE(AttackGraveChase, 0x3c);

} // namespace uking::ai
