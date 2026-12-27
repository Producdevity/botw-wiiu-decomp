// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"

namespace uking::action {

class PlayerFall : public PlayerAction {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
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
