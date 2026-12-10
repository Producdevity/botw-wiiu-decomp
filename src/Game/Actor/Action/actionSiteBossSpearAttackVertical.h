// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossSpearAttackVertical : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x88]{};
    gptr<const be<s32>> mShockWaveAttackPower_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSpearAttackVertical, mShockWaveAttackPower_s, 0x98);
    }
};
BOTW_CHECK_SIZE(SiteBossSpearAttackVertical, 0x9c);

} // namespace uking::action
