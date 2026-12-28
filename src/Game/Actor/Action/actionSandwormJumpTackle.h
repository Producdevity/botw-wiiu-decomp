// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SandwormJumpTackle : public ksys::act::ai::Action {
  public:
    static SandwormJumpTackle* construct(SandwormJumpTackle* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();
    bool handleAck_(const ksys::MessageAck* ack);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4c]{};
    gptr<const be<f32>> mPosReduceRate_s{};
    gptr<const be<f32>> mGravityScale_s{};
    sead::SafeString mAtkColName_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    gptr<void> mMoveActor{};
    u8 mMoveBuffer[0x14]{};
    sead::Vector3f mSavedPos{};
    be<u8> mFlag94{};
    BOTW_PAD(0x95, 0x3);
    be<u32> mPhase{};
    be<u8> mDidHitGround{};
    BOTW_PAD(0x9d, 0x3);
    be<s16> mBoneModelIdx{};
    be<s16> mBoneIdx{};
    u8 mBoneState[0x1c]{};
    be<u32> mTailData[4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mPosReduceRate_s, 0x5c);
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mGravityScale_s, 0x60);
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mAtkColName_s, 0x64);
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mTargetActor_d, 0x6c);
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mMoveActor, 0x70);
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mMoveBuffer, 0x74);
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mSavedPos, 0x88);
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mFlag94, 0x94);
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mPhase, 0x98);
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mDidHitGround, 0x9c);
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mBoneModelIdx, 0xa0);
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mBoneIdx, 0xa2);
        BOTW_CHECK_OFFSET(SandwormJumpTackle, mTailData, 0xc0);
    }
};
BOTW_CHECK_SIZE(SandwormJumpTackle, 0xd0);

} // namespace uking::action
