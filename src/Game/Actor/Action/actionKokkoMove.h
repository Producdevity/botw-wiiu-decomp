// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class KokkoMove : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mAngularSpeed_s{};
    gptr<const be<f32>> mNavMeshGoalDistanceTolerance_s{};
    gptr<const be<bool>> mIsIgnoreSameAS_s{};
    gptr<const be<bool>> mIsCancelRequestedPathFirst_s{};
    gptr<const be<bool>> mIsChangeable_s{};
    gptr<const be<bool>> mAvoidPlayer_s{};
    gptr<const be<bool>> mUseLocalSteering_s{};
    sead::SafeString mASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    BOTW_PAD(0x3c, 0x1c);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KokkoMove, mSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(KokkoMove, mAngularSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(KokkoMove, mNavMeshGoalDistanceTolerance_s, 0x18);
        BOTW_CHECK_OFFSET(KokkoMove, mIsIgnoreSameAS_s, 0x1c);
        BOTW_CHECK_OFFSET(KokkoMove, mIsCancelRequestedPathFirst_s, 0x20);
        BOTW_CHECK_OFFSET(KokkoMove, mIsChangeable_s, 0x24);
        BOTW_CHECK_OFFSET(KokkoMove, mAvoidPlayer_s, 0x28);
        BOTW_CHECK_OFFSET(KokkoMove, mUseLocalSteering_s, 0x2c);
        BOTW_CHECK_OFFSET(KokkoMove, mASName_s, 0x30);
        BOTW_CHECK_OFFSET(KokkoMove, mTargetPos_d, 0x38);
    }
};
BOTW_CHECK_SIZE(KokkoMove, 0x58);

} // namespace uking::action
