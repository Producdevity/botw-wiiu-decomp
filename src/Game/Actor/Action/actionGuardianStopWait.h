// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianStopWait : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<const be<f32>> mSpeed_s{};
    gptr<be<f32>> mDynStopTime_d{};
    gptr<sead::Vector3f> mDynStopPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianStopWait, mSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(GuardianStopWait, mDynStopTime_d, 0x18);
        BOTW_CHECK_OFFSET(GuardianStopWait, mDynStopPos_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(GuardianStopWait, 0x20);

} // namespace uking::action
