// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ApplyHorizontalImpulse : public ksys::act::ai::Action {
  public:
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<sead::Vector3f> mDynVel_d{};
    gptr<sead::Vector3f> mDynAngVel_d{};
    gptr<const be<bool>> mIsBreakable_m{};
    gptr<const be<bool>> mEnableToEmitSpEffect_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ApplyHorizontalImpulse, mDynVel_d, 0x10);
        BOTW_CHECK_OFFSET(ApplyHorizontalImpulse, mDynAngVel_d, 0x14);
        BOTW_CHECK_OFFSET(ApplyHorizontalImpulse, mIsBreakable_m, 0x18);
        BOTW_CHECK_OFFSET(ApplyHorizontalImpulse, mEnableToEmitSpEffect_m, 0x1c);
    }
};
BOTW_CHECK_SIZE(ApplyHorizontalImpulse, 0x20);

} // namespace uking::action
