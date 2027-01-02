// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "math/seadVector.h"

namespace uking::action {

class LyzalfosFlame : public ksys::act::ai::Action {
  public:
    struct FlameTimer {
        be<f32> current{};
        be<f32> max{};
        be<f32> step{};
    };
    BOTW_CHECK_SIZE(FlameTimer, 0xc);

    static LyzalfosFlame* construct(LyzalfosFlame* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();
    void enter_(ksys::act::ai::InlineParamPack* params);

  protected:
    u8 mStatePad[0x48]{};
    gptr<const be<s32>> mLengthFrame_s{};
    gptr<const be<s32>> mAtResetTime_s{};
    gptr<const be<s32>> mAtChaseFrame_s{};
    gptr<const be<s32>> mBindGrabNodeIdx_s{};
    gptr<const be<f32>> mChaseMax_s{};
    gptr<const be<f32>> mChaseRate_s{};
    gptr<const sead::Vector3f> mOffsetRot_s{};
    u8 mNodeLink[0x18]{};
    be<u32> mBindNodeName{};
    be<s16> mBindNodeIdxA{};
    be<s16> mBindNodeIdxB{};
    BOTW_PAD(0x94, 0x1c);
    u8 mLocalBindMtx[0x30]{};
    be<u32> mBindMode{};
    sead::Vector3f mStartPos{};
    be<f32> mLength{};
    be<f32> mFieldF4{};
    be<f32> mFieldF8{};
    be<f32> mScale{};
    be<f32> mLengthRate{};
    be<f32> mChase{};
    sead::Vector3f mDir{};
    BOTW_PAD(0x114, 0xc);
    FlameTimer mHitResetTimer{};
    FlameTimer mChaseResetTimer{};
    FlameTimer mTimer138{};
    BOTW_PAD(0x144, 0x8);
    u8 mIsShieldHit{};
    BOTW_PAD(0x14d, 0x3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LyzalfosFlame, mLengthFrame_s, 0x58);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mAtResetTime_s, 0x5c);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mAtChaseFrame_s, 0x60);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mBindGrabNodeIdx_s, 0x64);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mChaseMax_s, 0x68);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mChaseRate_s, 0x6c);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mOffsetRot_s, 0x70);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mNodeLink, 0x74);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mBindNodeName, 0x8c);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mBindNodeIdxA, 0x90);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mBindNodeIdxB, 0x92);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mLocalBindMtx, 0xb0);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mBindMode, 0xe0);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mStartPos, 0xe4);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mLength, 0xf0);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mScale, 0xfc);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mLengthRate, 0x100);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mChase, 0x104);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mDir, 0x108);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mHitResetTimer, 0x120);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mChaseResetTimer, 0x12c);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mTimer138, 0x138);
        BOTW_CHECK_OFFSET(LyzalfosFlame, mIsShieldHit, 0x14c);
    }
};
BOTW_CHECK_SIZE(LyzalfosFlame, 0x150);

} // namespace uking::action
