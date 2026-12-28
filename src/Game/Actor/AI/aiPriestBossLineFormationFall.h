// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestBossLineFormationFall : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x30]{};
    gptr<const be<f32>> mWarpHightOffset_s{};
    sead::Vector3f mOffset{};
    u8 mFlag60{};
    BOTW_PAD(0x61, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossLineFormationFall, mWarpHightOffset_s, 0x50);
        BOTW_CHECK_OFFSET(PriestBossLineFormationFall, mOffset, 0x54);
        BOTW_CHECK_OFFSET(PriestBossLineFormationFall, mFlag60, 0x60);
    }
};
BOTW_CHECK_SIZE(PriestBossLineFormationFall, 0x64);

} // namespace uking::ai
