// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WaistRotEnemyArrowAttack : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0xc]{};
    gptr<const be<s32>> mRandomPredictFrame_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaistRotEnemyArrowAttack, mRandomPredictFrame_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(WaistRotEnemyArrowAttack, 0x30);

} // namespace uking::ai
