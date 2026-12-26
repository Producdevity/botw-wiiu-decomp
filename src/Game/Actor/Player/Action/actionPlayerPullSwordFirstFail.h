// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "prim/seadSafeString.h"

namespace uking::action {

class PlayerPullSwordFirstFail : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();
    void calc_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mFirstFailureWait_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerPullSwordFirstFail, mFirstFailureWait_s, 0x14);
    }
};
BOTW_CHECK_SIZE(PlayerPullSwordFirstFail, 0x18);

} // namespace uking::action
