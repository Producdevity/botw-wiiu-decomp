// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemySomeIgniteBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x40]{};
    gptr<const be<s32>> mIgniteNum_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EnemySomeIgniteBattle, mIgniteNum_s, 0x60); }
};
BOTW_CHECK_SIZE(EnemySomeIgniteBattle, 0x64);

} // namespace uking::ai
