// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayASForDemo : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mAnimeDrivenSettings_s{};
    gptr<be<s32>> mTargetIndex_d{};
    gptr<be<s32>> mSeqBank_d{};
    gptr<be<s32>> mIsEnabledAnimeDriven_d{};
    gptr<be<s32>> mClothWarpMode_d{};
    gptr<be<f32>> mMorphingFrame_d{};
    gptr<be<bool>> mIsIgnoreSame_d{};
    sead::SafeString mASName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayASForDemo, mAnimeDrivenSettings_s, 0x10);
        BOTW_CHECK_OFFSET(PlayASForDemo, mTargetIndex_d, 0x14);
        BOTW_CHECK_OFFSET(PlayASForDemo, mSeqBank_d, 0x18);
        BOTW_CHECK_OFFSET(PlayASForDemo, mIsEnabledAnimeDriven_d, 0x1c);
        BOTW_CHECK_OFFSET(PlayASForDemo, mClothWarpMode_d, 0x20);
        BOTW_CHECK_OFFSET(PlayASForDemo, mMorphingFrame_d, 0x24);
        BOTW_CHECK_OFFSET(PlayASForDemo, mIsIgnoreSame_d, 0x28);
        BOTW_CHECK_OFFSET(PlayASForDemo, mASName_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(PlayASForDemo, 0x34);

} // namespace uking::action
