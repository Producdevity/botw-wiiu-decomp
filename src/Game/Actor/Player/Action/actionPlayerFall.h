// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerFall : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mNoClimbTime_s{};
    gptr<const be<f32>> mNoClimbTimeTired_s{};
    gptr<const be<f32>> mNoDispDisableAppTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerFall, mNoClimbTime_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerFall, mNoClimbTimeTired_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerFall, mNoDispDisableAppTime_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(PlayerFall, 0x20);

} // namespace uking::action
