// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BattleCloseDangerAvoidRun : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x84]{};
    gptr<const be<f32>> mAvoidSubAngle_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BattleCloseDangerAvoidRun, mAvoidSubAngle_s, 0x94);
    }
};
BOTW_CHECK_SIZE(BattleCloseDangerAvoidRun, 0x98);

} // namespace uking::action
