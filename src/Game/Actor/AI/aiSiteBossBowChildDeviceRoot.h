// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossBowChildDeviceRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);

  protected:
    gptr<const be<f32>> mXRotateSpeed_s{};
    gptr<const be<f32>> mSlowRate_s{};
    gptr<const be<s32>> mCount_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mXRotateSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mSlowRate_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossBowChildDeviceRoot, mCount_m, 0x28);
    }
};
BOTW_CHECK_SIZE(SiteBossBowChildDeviceRoot, 0x2c);

} // namespace uking::ai
