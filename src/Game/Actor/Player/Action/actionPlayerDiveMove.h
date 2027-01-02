// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerDiveMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mAnmDrivenDist_s{};
    gptr<const be<f32>> mFinishDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<u32> mState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerDiveMove, mAnmDrivenDist_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerDiveMove, mFinishDist_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerDiveMove, mTargetPos_d, 0x1c);
        BOTW_CHECK_OFFSET(PlayerDiveMove, mState, 0x20);
    }
};
BOTW_CHECK_SIZE(PlayerDiveMove, 0x24);

} // namespace uking::action
