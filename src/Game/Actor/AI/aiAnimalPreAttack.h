// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AnimalPreAttack : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mForceEndTime_s{};
    gptr<const be<f32>> mKeepDistCheckLength_s{};
    gptr<const be<f32>> mBackCliffCheckLength_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalPreAttack, mForceEndTime_s, 0x20);
        BOTW_CHECK_OFFSET(AnimalPreAttack, mKeepDistCheckLength_s, 0x24);
        BOTW_CHECK_OFFSET(AnimalPreAttack, mBackCliffCheckLength_s, 0x28);
        BOTW_CHECK_OFFSET(AnimalPreAttack, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(AnimalPreAttack, 0x30);

} // namespace uking::ai
