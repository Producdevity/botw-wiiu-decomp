// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "math/seadVector.h"

namespace uking::action {

class WarpPlayerToAnchorGimmickReset : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mWaitFrameAfterReset_s{};
    sead::SafeString mAnchorName_m{};
    sead::SafeString mAnchorUniqueName_m{};
    sead::Vector3f mPlayerScale{};
    u8 mIsReset{};
    u8 mPad31[0x3]{};
    be<f32> mWaitTime{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpPlayerToAnchorGimmickReset, mWaitFrameAfterReset_s, 0x10);
        BOTW_CHECK_OFFSET(WarpPlayerToAnchorGimmickReset, mAnchorName_m, 0x14);
        BOTW_CHECK_OFFSET(WarpPlayerToAnchorGimmickReset, mAnchorUniqueName_m, 0x1c);
        BOTW_CHECK_OFFSET(WarpPlayerToAnchorGimmickReset, mPlayerScale, 0x24);
        BOTW_CHECK_OFFSET(WarpPlayerToAnchorGimmickReset, mIsReset, 0x30);
        BOTW_CHECK_OFFSET(WarpPlayerToAnchorGimmickReset, mWaitTime, 0x34);
    }
};
BOTW_CHECK_SIZE(WarpPlayerToAnchorGimmickReset, 0x38);

} // namespace uking::action
