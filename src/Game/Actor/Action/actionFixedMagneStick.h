// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FixedMagneStick : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mGrabbedMagneReleaseTime_m{};
    gptr<be<f32>> mMagneStickLength_a{};
    gptr<be<bool>> mIsTargetFixedAcceptor_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FixedMagneStick, mGrabbedMagneReleaseTime_m, 0x10);
        BOTW_CHECK_OFFSET(FixedMagneStick, mMagneStickLength_a, 0x14);
        BOTW_CHECK_OFFSET(FixedMagneStick, mIsTargetFixedAcceptor_a, 0x18);
    }
};
BOTW_CHECK_SIZE(FixedMagneStick, 0x1c);

} // namespace uking::action
