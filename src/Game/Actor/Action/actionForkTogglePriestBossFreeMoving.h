// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkTogglePriestBossFreeMoving : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<bool>> mSetFreeMoving_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkTogglePriestBossFreeMoving, mSetFreeMoving_s, 0x10);
    }
};
BOTW_CHECK_SIZE(ForkTogglePriestBossFreeMoving, 0x14);

} // namespace uking::action
