// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TornadoRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<bool>> mIsHitOnlyPlayer_s{};
    gptr<const be<s32>> mAtMinDamage_m{};
    gptr<const be<s32>> mAttackPower_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TornadoRoot, mIsHitOnlyPlayer_s, 0x20);
        BOTW_CHECK_OFFSET(TornadoRoot, mAtMinDamage_m, 0x24);
        BOTW_CHECK_OFFSET(TornadoRoot, mAttackPower_m, 0x28);
    }
};
BOTW_CHECK_SIZE(TornadoRoot, 0x2c);

} // namespace uking::ai
