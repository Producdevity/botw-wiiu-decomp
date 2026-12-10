// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LargeDamage : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mActionTime_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(LargeDamage, mActionTime_s, 0x10); }
};
BOTW_CHECK_SIZE(LargeDamage, 0x14);

} // namespace uking::action
