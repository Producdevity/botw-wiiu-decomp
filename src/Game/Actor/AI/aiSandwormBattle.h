// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SandwormBattle : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mAttackAngle_s{};
    gptr<const be<f32>> mAttackInterval_s{};
    gptr<const be<f32>> mAttackIntervalRand_s{};
    gptr<const be<f32>> mBattleFailTimer_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormBattle, mAttackAngle_s, 0x20);
        BOTW_CHECK_OFFSET(SandwormBattle, mAttackInterval_s, 0x24);
        BOTW_CHECK_OFFSET(SandwormBattle, mAttackIntervalRand_s, 0x28);
        BOTW_CHECK_OFFSET(SandwormBattle, mBattleFailTimer_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(SandwormBattle, 0x30);

} // namespace uking::ai
