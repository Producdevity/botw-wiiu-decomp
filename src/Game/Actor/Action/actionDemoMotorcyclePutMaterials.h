// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DemoMotorcyclePutMaterials : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mCloseSaddleFramesSincePut_s{};
    gptr<const be<f32>> mFinishCookFramesSincePut_s{};
    gptr<const be<f32>> mCloseSaddleFramesSincePutFairy_s{};
    gptr<const be<f32>> mFinishCookFramesSincePutFairy_s{};
    BOTW_PAD(0x20, 0x20);
    be<f32> mTimer{};
    BOTW_PAD(0x44, 0x04);
    be<s32> mIsFairy{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DemoMotorcyclePutMaterials, mCloseSaddleFramesSincePut_s, 0x10);
        BOTW_CHECK_OFFSET(DemoMotorcyclePutMaterials, mFinishCookFramesSincePut_s, 0x14);
        BOTW_CHECK_OFFSET(DemoMotorcyclePutMaterials, mCloseSaddleFramesSincePutFairy_s, 0x18);
        BOTW_CHECK_OFFSET(DemoMotorcyclePutMaterials, mFinishCookFramesSincePutFairy_s, 0x1c);
        BOTW_CHECK_OFFSET(DemoMotorcyclePutMaterials, mTimer, 0x40);
        BOTW_CHECK_OFFSET(DemoMotorcyclePutMaterials, mIsFairy, 0x48);
    }
};
BOTW_CHECK_SIZE(DemoMotorcyclePutMaterials, 0x4c);

} // namespace uking::action
