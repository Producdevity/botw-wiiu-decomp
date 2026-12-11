// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossFlameBall : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0xec]{};
    gptr<const be<s32>> mChemicalIndex_s{};
    gptr<const be<s32>> mAtAttr_s{};
    gptr<const be<f32>> mMoveSpeed_s{};
    gptr<const be<f32>> mMoveOffset_s{};
    gptr<const be<f32>> mCountOffset_s{};
    gptr<const be<bool>> mIsInfluence_s{};
    gptr<const be<s32>> mCount_m{};
    gptr<const sead::Vector3f> mPosOffset_m{};
    be<f32> mDelayTimer{};
    be<f32> mMaxTimer{};
    be<u8> mFlag134{};
    be<u8> mFlag135{};
    BOTW_PAD(0x136, 0x02);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossFlameBall, mChemicalIndex_s, 0x10c);
        BOTW_CHECK_OFFSET(SiteBossFlameBall, mAtAttr_s, 0x110);
        BOTW_CHECK_OFFSET(SiteBossFlameBall, mMoveSpeed_s, 0x114);
        BOTW_CHECK_OFFSET(SiteBossFlameBall, mMoveOffset_s, 0x118);
        BOTW_CHECK_OFFSET(SiteBossFlameBall, mCountOffset_s, 0x11c);
        BOTW_CHECK_OFFSET(SiteBossFlameBall, mIsInfluence_s, 0x120);
        BOTW_CHECK_OFFSET(SiteBossFlameBall, mCount_m, 0x124);
        BOTW_CHECK_OFFSET(SiteBossFlameBall, mPosOffset_m, 0x128);
        BOTW_CHECK_OFFSET(SiteBossFlameBall, mDelayTimer, 0x12c);
        BOTW_CHECK_OFFSET(SiteBossFlameBall, mMaxTimer, 0x130);
        BOTW_CHECK_OFFSET(SiteBossFlameBall, mFlag134, 0x134);
        BOTW_CHECK_OFFSET(SiteBossFlameBall, mFlag135, 0x135);
    }
};
BOTW_CHECK_SIZE(SiteBossFlameBall, 0x138);

} // namespace uking::ai
