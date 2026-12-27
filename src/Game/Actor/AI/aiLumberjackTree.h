// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LumberjackTree : public ksys::act::ai::Ai {
  public:
    static LumberjackTree* construct(LumberjackTree* self, const InitArg* arg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

    bool hasPreDeleteCb();

  protected:
    u8 mStatePad[0x17c]{};
    gptr<const be<f32>> mFallInterval_s{};
    gptr<const be<f32>> mFellImpRate_s{};
    gptr<const be<f32>> mFellRotRate_s{};
    gptr<const be<f32>> mCutOffsetLower_s{};
    gptr<const be<f32>> mCutOffsetUpper_s{};
    gptr<const be<f32>> mAlphaLower_s{};
    gptr<const be<f32>> mAlphaSpeed_s{};
    gptr<const be<f32>> mCutRate_m{};
    gptr<const be<f32>> mAngleY_m{};
    sead::SafeString mDropTable_m{};
    gptr<be<s32>> mLumberjackType_a{};
    gptr<sead::Vector3f> mForceSetDropPos_a{};
    gptr<sead::Vector3f> mMoveDirection_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LumberjackTree, mFallInterval_s, 0x19c);
        BOTW_CHECK_OFFSET(LumberjackTree, mFellImpRate_s, 0x1a0);
        BOTW_CHECK_OFFSET(LumberjackTree, mFellRotRate_s, 0x1a4);
        BOTW_CHECK_OFFSET(LumberjackTree, mCutOffsetLower_s, 0x1a8);
        BOTW_CHECK_OFFSET(LumberjackTree, mCutOffsetUpper_s, 0x1ac);
        BOTW_CHECK_OFFSET(LumberjackTree, mAlphaLower_s, 0x1b0);
        BOTW_CHECK_OFFSET(LumberjackTree, mAlphaSpeed_s, 0x1b4);
        BOTW_CHECK_OFFSET(LumberjackTree, mCutRate_m, 0x1b8);
        BOTW_CHECK_OFFSET(LumberjackTree, mAngleY_m, 0x1bc);
        BOTW_CHECK_OFFSET(LumberjackTree, mDropTable_m, 0x1c0);
        BOTW_CHECK_OFFSET(LumberjackTree, mLumberjackType_a, 0x1c8);
        BOTW_CHECK_OFFSET(LumberjackTree, mForceSetDropPos_a, 0x1cc);
        BOTW_CHECK_OFFSET(LumberjackTree, mMoveDirection_a, 0x1d0);
    }
};
BOTW_CHECK_SIZE(LumberjackTree, 0x1d4);

} // namespace uking::ai
