// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WarpPlayerToAnchorGimmickReset : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mWaitFrameAfterReset_s{};
    sead::SafeString mAnchorName_m{};
    sead::SafeString mAnchorUniqueName_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WarpPlayerToAnchorGimmickReset, mWaitFrameAfterReset_s, 0x10);
        BOTW_CHECK_OFFSET(WarpPlayerToAnchorGimmickReset, mAnchorName_m, 0x14);
        BOTW_CHECK_OFFSET(WarpPlayerToAnchorGimmickReset, mAnchorUniqueName_m, 0x1c);
    }
};
BOTW_CHECK_SIZE(WarpPlayerToAnchorGimmickReset, 0x24);

} // namespace uking::action
