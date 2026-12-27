// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwarmGullMove : public ksys::act::ai::Action {
  public:
    static void destroy(SwarmGullMove* self, u32 flags);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    struct GullNode {
        gptr<GullNode> mNext{};
        u8 mData[0x14]{};
    };
    BOTW_CHECK_SIZE(GullNode, 0x18);

    sead::SafeString mASName_s{};
    gptr<const be<s32>> mSubUnitNum_m{};
    gptr<const be<f32>> mCreateMaxRadius_m{};
    gptr<const be<f32>> mCreateMinRadius_m{};
    gptr<const be<f32>> mCreateHeightRange_m{};
    gptr<const be<f32>> mRoundMaxRadius_m{};
    gptr<const be<f32>> mRoundMinRadius_m{};
    gptr<const be<f32>> mCrySoundIntervalMin_m{};
    gptr<const be<f32>> mCrySoundIntervalMax_m{};
    BOTW_PAD(0x38, 0xac);
    gptr<GullNode> mPoolBuffer{};
    gptr<GullNode> mFreeHead{};
    be<s32> mPoolCapacity{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwarmGullMove, mASName_s, 0x10);
        BOTW_CHECK_OFFSET(SwarmGullMove, mSubUnitNum_m, 0x18);
        BOTW_CHECK_OFFSET(SwarmGullMove, mCreateMaxRadius_m, 0x1c);
        BOTW_CHECK_OFFSET(SwarmGullMove, mCreateMinRadius_m, 0x20);
        BOTW_CHECK_OFFSET(SwarmGullMove, mCreateHeightRange_m, 0x24);
        BOTW_CHECK_OFFSET(SwarmGullMove, mRoundMaxRadius_m, 0x28);
        BOTW_CHECK_OFFSET(SwarmGullMove, mRoundMinRadius_m, 0x2c);
        BOTW_CHECK_OFFSET(SwarmGullMove, mCrySoundIntervalMin_m, 0x30);
        BOTW_CHECK_OFFSET(SwarmGullMove, mCrySoundIntervalMax_m, 0x34);
        BOTW_CHECK_OFFSET(SwarmGullMove, mPoolBuffer, 0xe4);
        BOTW_CHECK_OFFSET(SwarmGullMove, mFreeHead, 0xe8);
        BOTW_CHECK_OFFSET(SwarmGullMove, mPoolCapacity, 0xec);
    }
};
BOTW_CHECK_SIZE(SwarmGullMove, 0xf0);

} // namespace uking::action
