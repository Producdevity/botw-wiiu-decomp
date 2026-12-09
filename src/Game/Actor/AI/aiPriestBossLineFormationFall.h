// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossLineFormationFall : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x30]{};
    gptr<const be<f32>> mWarpHightOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossLineFormationFall, mWarpHightOffset_s, 0x50);
    }
};
BOTW_CHECK_SIZE(PriestBossLineFormationFall, 0x54);

} // namespace uking::ai
