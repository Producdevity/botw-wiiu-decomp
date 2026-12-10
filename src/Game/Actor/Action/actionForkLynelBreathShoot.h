// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkLynelBreathShoot : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x58);
    gptr<const be<s32>> mEnlargeTime_s{};
    gptr<const be<f32>> mAttackRatio_s{};
    gptr<const be<f32>> mBreathSize_s{};
    gptr<const be<f32>> mRange_s{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const sead::Vector3f> mShootDir_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkLynelBreathShoot, mEnlargeTime_s, 0x68);
        BOTW_CHECK_OFFSET(ForkLynelBreathShoot, mAttackRatio_s, 0x6c);
        BOTW_CHECK_OFFSET(ForkLynelBreathShoot, mBreathSize_s, 0x70);
        BOTW_CHECK_OFFSET(ForkLynelBreathShoot, mRange_s, 0x74);
        BOTW_CHECK_OFFSET(ForkLynelBreathShoot, mSpeed_s, 0x78);
        BOTW_CHECK_OFFSET(ForkLynelBreathShoot, mShootDir_s, 0x7c);
    }
};
BOTW_CHECK_SIZE(ForkLynelBreathShoot, 0x80);

} // namespace uking::action
