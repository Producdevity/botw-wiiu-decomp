// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossSpearAttackVertical : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x80);
    gptr<void> mProc90{};
    be<u8> mFlag94{};
    BOTW_PAD(0x95, 0x03);
    gptr<const be<s32>> mShockWaveAttackPower_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSpearAttackVertical, mProc90, 0x90);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackVertical, mFlag94, 0x94);
        BOTW_CHECK_OFFSET(SiteBossSpearAttackVertical, mShockWaveAttackPower_s, 0x98);
    }
};
BOTW_CHECK_SIZE(SiteBossSpearAttackVertical, 0x9c);

} // namespace uking::action
