// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HuntingDead : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<bool>> mIsUseOffsetY_s{};
    sead::SafeString mOffsetBoneName_s{};
    gptr<const sead::Vector3f> mExtraOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HuntingDead, mInWaterDepth_s, 0x10);
        BOTW_CHECK_OFFSET(HuntingDead, mIsUseOffsetY_s, 0x14);
        BOTW_CHECK_OFFSET(HuntingDead, mOffsetBoneName_s, 0x18);
        BOTW_CHECK_OFFSET(HuntingDead, mExtraOffset_s, 0x20);
    }
};
BOTW_CHECK_SIZE(HuntingDead, 0x24);

} // namespace uking::action
