// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class StoneShootEnemyBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x2c]{};
    sead::SafeString mShootItemName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StoneShootEnemyBattle, mShootItemName_s, 0x4c);
    }
};
BOTW_CHECK_SIZE(StoneShootEnemyBattle, 0x54);

} // namespace uking::ai
