// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RideHorseAction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<ksys::act::BaseProcLink> mHorse_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(RideHorseAction, mHorse_d, 0x10); }
};
BOTW_CHECK_SIZE(RideHorseAction, 0x14);

} // namespace uking::action
