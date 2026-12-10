// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NpcRideWaitAction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0xc);
    gptr<be<f32>> mGearSpeed_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(NpcRideWaitAction, mGearSpeed_d, 0x1c); }
};
BOTW_CHECK_SIZE(NpcRideWaitAction, 0x20);

} // namespace uking::action
