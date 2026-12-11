// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SeqPredictOctarockAttack : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mTargetVel_d{};
    be<bool> mIsFirstFrame{};
    u8 mAlignPad[0x3]{};
    sead::Vector3f mSavedTargetPos{};
    sead::Vector3f mSavedTargetVel{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SeqPredictOctarockAttack, mTargetPos_d, 0x20);
        BOTW_CHECK_OFFSET(SeqPredictOctarockAttack, mTargetVel_d, 0x24);
        BOTW_CHECK_OFFSET(SeqPredictOctarockAttack, mIsFirstFrame, 0x28);
        BOTW_CHECK_OFFSET(SeqPredictOctarockAttack, mSavedTargetPos, 0x2c);
        BOTW_CHECK_OFFSET(SeqPredictOctarockAttack, mSavedTargetVel, 0x38);
    }
};
BOTW_CHECK_SIZE(SeqPredictOctarockAttack, 0x44);

} // namespace uking::ai
