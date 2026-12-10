// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WillBallParabolaAttack : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mMaxSpeed_s{};
    gptr<const be<f32>> mMaxHeight_s{};
    gptr<const be<f32>> mMinMoveXZ_s{};
    gptr<const be<f32>> mGravityScale_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WillBallParabolaAttack, mMaxSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(WillBallParabolaAttack, mMaxHeight_s, 0x14);
        BOTW_CHECK_OFFSET(WillBallParabolaAttack, mMinMoveXZ_s, 0x18);
        BOTW_CHECK_OFFSET(WillBallParabolaAttack, mGravityScale_s, 0x1c);
        BOTW_CHECK_OFFSET(WillBallParabolaAttack, mTargetPos_d, 0x20);
    }
};
BOTW_CHECK_SIZE(WillBallParabolaAttack, 0x24);

} // namespace uking::action
