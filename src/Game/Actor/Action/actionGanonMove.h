// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GanonMove : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mMoveSpeed_s{};
    gptr<const be<f32>> mMoveAccel_s{};
    gptr<const be<f32>> mAvoidMoveSpeed_s{};
    gptr<const be<f32>> mAvoidMoveAccel_s{};
    gptr<const be<bool>> mIsUpEqualGravity_s{};
    sead::SafeString mASName_s{};
    gptr<be<bool>> mIsChangeable_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mDstPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonMove, mMoveSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(GanonMove, mMoveAccel_s, 0x14);
        BOTW_CHECK_OFFSET(GanonMove, mAvoidMoveSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(GanonMove, mAvoidMoveAccel_s, 0x1c);
        BOTW_CHECK_OFFSET(GanonMove, mIsUpEqualGravity_s, 0x20);
        BOTW_CHECK_OFFSET(GanonMove, mASName_s, 0x24);
        BOTW_CHECK_OFFSET(GanonMove, mIsChangeable_d, 0x2c);
        BOTW_CHECK_OFFSET(GanonMove, mTargetPos_d, 0x30);
        BOTW_CHECK_OFFSET(GanonMove, mDstPos_d, 0x34);
    }
};
BOTW_CHECK_SIZE(GanonMove, 0x38);

} // namespace uking::action
