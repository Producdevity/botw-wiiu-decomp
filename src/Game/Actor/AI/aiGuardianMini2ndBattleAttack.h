// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianMini2ndBattleAttack : public ksys::act::ai::Ai {
  public:
    static GuardianMini2ndBattleAttack* construct(GuardianMini2ndBattleAttack* self,
                                                  const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mAscendingCurrentName_s{};
    gptr<const be<s32>> mAscendingCurrentTime_s{};
    gptr<be<s32>> mGuardianMiniChanceTimeState_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMini2ndBattleAttack, mAscendingCurrentName_s, 0x20);
        BOTW_CHECK_OFFSET(GuardianMini2ndBattleAttack, mAscendingCurrentTime_s, 0x28);
        BOTW_CHECK_OFFSET(GuardianMini2ndBattleAttack, mGuardianMiniChanceTimeState_a, 0x2c);
    }
};
BOTW_CHECK_SIZE(GuardianMini2ndBattleAttack, 0x30);

} // namespace uking::ai
