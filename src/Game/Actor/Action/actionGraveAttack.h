// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GraveAttack : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mAttackPower_m{};
    gptr<const be<s32>> mTime_s{};
    gptr<const be<s32>> mKeepTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GraveAttack, mAttackPower_m, 0x10);
        BOTW_CHECK_OFFSET(GraveAttack, mTime_s, 0x14);
        BOTW_CHECK_OFFSET(GraveAttack, mKeepTime_s, 0x18);
    }
};
BOTW_CHECK_SIZE(GraveAttack, 0x1c);

} // namespace uking::action
