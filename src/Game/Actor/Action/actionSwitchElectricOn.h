// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwitchElectricOn : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mElecReq_s{};
    gptr<const be<f32>> mVolReq_s{};
    gptr<const be<f32>> mTargetVol_s{};
    gptr<const be<f32>> mMinEnergyRate_s{};
    gptr<const be<bool>> mUseSklAnm_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwitchElectricOn, mElecReq_s, 0x10);
        BOTW_CHECK_OFFSET(SwitchElectricOn, mVolReq_s, 0x14);
        BOTW_CHECK_OFFSET(SwitchElectricOn, mTargetVol_s, 0x18);
        BOTW_CHECK_OFFSET(SwitchElectricOn, mMinEnergyRate_s, 0x1c);
        BOTW_CHECK_OFFSET(SwitchElectricOn, mUseSklAnm_s, 0x20);
    }
};
BOTW_CHECK_SIZE(SwitchElectricOn, 0x24);

} // namespace uking::action
