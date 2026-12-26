// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "Game/Actor/linkHandle.h"

namespace uking::action {

class RemainElectricCannonCharge : public ksys::act::ai::Action {
  public:
    void leave_();
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mChargeTime_s{};
    u8 mPad14[0x4]{};
    actor::LinkHandle mEffect{};
    u8 mPad20[0x4]{};
    u8 mEvent[0x16c]{};
    be<u32> mEventId{};
    u8 mPad194[0x4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainElectricCannonCharge, mChargeTime_s, 0x10);
        BOTW_CHECK_OFFSET(RemainElectricCannonCharge, mEffect, 0x18);
        BOTW_CHECK_OFFSET(RemainElectricCannonCharge, mEvent, 0x24);
        BOTW_CHECK_OFFSET(RemainElectricCannonCharge, mEventId, 0x190);
    }
};
BOTW_CHECK_SIZE(RemainElectricCannonCharge, 0x198);

} // namespace uking::action
