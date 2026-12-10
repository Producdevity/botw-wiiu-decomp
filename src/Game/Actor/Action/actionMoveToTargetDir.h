// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MoveToTargetDir : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x14);
    gptr<sead::Vector3f> mFrontDir_d{};
    gptr<sead::Vector3f> mDynTargetPos_d{};
    gptr<sead::Vector3f> mDynStartPos_d{};
    gptr<const be<f32>> mRailMoveSpeed_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MoveToTargetDir, mFrontDir_d, 0x24);
        BOTW_CHECK_OFFSET(MoveToTargetDir, mDynTargetPos_d, 0x28);
        BOTW_CHECK_OFFSET(MoveToTargetDir, mDynStartPos_d, 0x2c);
        BOTW_CHECK_OFFSET(MoveToTargetDir, mRailMoveSpeed_m, 0x30);
    }
};
BOTW_CHECK_SIZE(MoveToTargetDir, 0x34);

} // namespace uking::action
