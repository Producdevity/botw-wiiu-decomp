// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class StopForLimitedTime : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<bool>> mKeepActRotation_s{};
    gptr<const be<bool>> mEnableStaticCompoundRotate_s{};
    gptr<const be<bool>> mIsSetEndByTime_s{};
    sead::SafeString mASKeyName_s{};
    gptr<be<f32>> mDynStopTime_d{};
    gptr<sead::Vector3f> mDynStopPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StopForLimitedTime, mKeepActRotation_s, 0x10);
        BOTW_CHECK_OFFSET(StopForLimitedTime, mEnableStaticCompoundRotate_s, 0x14);
        BOTW_CHECK_OFFSET(StopForLimitedTime, mIsSetEndByTime_s, 0x18);
        BOTW_CHECK_OFFSET(StopForLimitedTime, mASKeyName_s, 0x1c);
        BOTW_CHECK_OFFSET(StopForLimitedTime, mDynStopTime_d, 0x24);
        BOTW_CHECK_OFFSET(StopForLimitedTime, mDynStopPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(StopForLimitedTime, 0x2c);

} // namespace uking::action
