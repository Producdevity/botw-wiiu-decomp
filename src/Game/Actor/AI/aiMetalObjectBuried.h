// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MetalObjectBuried : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

  protected:
    gptr<const be<f32>> mPullOutSpeed_s{};
    gptr<const be<f32>> mCheckGroundRadiusScale_s{};
    gptr<const be<bool>> mIsIgnoreResistanceArea_s{};
    gptr<const be<bool>> mIsCheckGrabYPosFix_s{};
    gptr<const be<bool>> mIsCheckSelfY_s{};
    gptr<const be<bool>> mIsInGround_m{};
    gptr<const be<bool>> mEnableRevival_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MetalObjectBuried, mPullOutSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(MetalObjectBuried, mCheckGroundRadiusScale_s, 0x24);
        BOTW_CHECK_OFFSET(MetalObjectBuried, mIsIgnoreResistanceArea_s, 0x28);
        BOTW_CHECK_OFFSET(MetalObjectBuried, mIsCheckGrabYPosFix_s, 0x2c);
        BOTW_CHECK_OFFSET(MetalObjectBuried, mIsCheckSelfY_s, 0x30);
        BOTW_CHECK_OFFSET(MetalObjectBuried, mIsInGround_m, 0x34);
        BOTW_CHECK_OFFSET(MetalObjectBuried, mEnableRevival_m, 0x38);
    }
};
BOTW_CHECK_SIZE(MetalObjectBuried, 0x3c);

} // namespace uking::ai
