// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwitchElectricOff : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mVolReq_s{};
    gptr<const be<f32>> mTargetVol_s{};
    gptr<const be<bool>> mUseSklAnm_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwitchElectricOff, mVolReq_s, 0x10);
        BOTW_CHECK_OFFSET(SwitchElectricOff, mTargetVol_s, 0x14);
        BOTW_CHECK_OFFSET(SwitchElectricOff, mUseSklAnm_s, 0x18);
    }
};
BOTW_CHECK_SIZE(SwitchElectricOff, 0x1c);

} // namespace uking::action
