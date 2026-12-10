// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkStalEnemyForceDamage : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mDamage_s{};
    gptr<const be<s32>> mASTrigType_s{};
    gptr<const be<s32>> mDamageType_s{};
    gptr<const be<s32>> mDamageAttr_s{};
    gptr<const be<f32>> mLifeRate_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkStalEnemyForceDamage, mDamage_s, 0x10);
        BOTW_CHECK_OFFSET(ForkStalEnemyForceDamage, mASTrigType_s, 0x14);
        BOTW_CHECK_OFFSET(ForkStalEnemyForceDamage, mDamageType_s, 0x18);
        BOTW_CHECK_OFFSET(ForkStalEnemyForceDamage, mDamageAttr_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkStalEnemyForceDamage, mLifeRate_s, 0x20);
    }
};
BOTW_CHECK_SIZE(ForkStalEnemyForceDamage, 0x24);

} // namespace uking::action
