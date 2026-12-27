// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianMoveToPosition : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<bool>> mDecelerate_s{};
    gptr<sead::Vector3f> mDynTargetPos_d{};
    gptr<sead::Vector3f> mDynStartPos_d{};
    be<f32> mElapsedTime{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMoveToPosition, mSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(GuardianMoveToPosition, mDecelerate_s, 0x18);
        BOTW_CHECK_OFFSET(GuardianMoveToPosition, mDynTargetPos_d, 0x1c);
        BOTW_CHECK_OFFSET(GuardianMoveToPosition, mDynStartPos_d, 0x20);
        BOTW_CHECK_OFFSET(GuardianMoveToPosition, mElapsedTime, 0x24);
    }
};
BOTW_CHECK_SIZE(GuardianMoveToPosition, 0x28);

} // namespace uking::action
