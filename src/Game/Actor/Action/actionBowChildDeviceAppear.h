// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BowChildDeviceAppear : public ksys::act::ai::Action {
  public:
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mInitSpeed_s{};
    gptr<const be<f32>> mEndTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BowChildDeviceAppear, mInitSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(BowChildDeviceAppear, mEndTime_s, 0x14);
    }
};
BOTW_CHECK_SIZE(BowChildDeviceAppear, 0x18);

} // namespace uking::action
