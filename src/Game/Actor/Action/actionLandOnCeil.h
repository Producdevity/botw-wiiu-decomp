// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LandOnCeil : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mRotRatio_s{};
    gptr<const be<f32>> mGravityScale_s{};
    gptr<const be<bool>> mIsCreateOnFace_m{};
    sead::Vector3f mHitPos{};
    sead::Vector3f mHitNormal{};
    sead::Vector3f mTangent{};
    u8 mTurnCtrl[0x24]{};
    be<f32> mInitPosX{};
    be<f32> mInitPosY{};
    be<f32> mInitPosZ{};
    be<s32> mState{};
    be<f32> mSavedRadius{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LandOnCeil, mRotRatio_s, 0x10);
        BOTW_CHECK_OFFSET(LandOnCeil, mGravityScale_s, 0x14);
        BOTW_CHECK_OFFSET(LandOnCeil, mIsCreateOnFace_m, 0x18);
        BOTW_CHECK_OFFSET(LandOnCeil, mHitPos, 0x1c);
        BOTW_CHECK_OFFSET(LandOnCeil, mHitNormal, 0x28);
        BOTW_CHECK_OFFSET(LandOnCeil, mTangent, 0x34);
        BOTW_CHECK_OFFSET(LandOnCeil, mTurnCtrl, 0x40);
        BOTW_CHECK_OFFSET(LandOnCeil, mInitPosX, 0x64);
        BOTW_CHECK_OFFSET(LandOnCeil, mInitPosY, 0x68);
        BOTW_CHECK_OFFSET(LandOnCeil, mInitPosZ, 0x6c);
        BOTW_CHECK_OFFSET(LandOnCeil, mState, 0x70);
        BOTW_CHECK_OFFSET(LandOnCeil, mSavedRadius, 0x74);
    }
};
BOTW_CHECK_SIZE(LandOnCeil, 0x78);

} // namespace uking::action
