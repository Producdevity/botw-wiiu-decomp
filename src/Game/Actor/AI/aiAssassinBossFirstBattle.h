// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinBossFirstBattle : public ksys::act::ai::Ai {
  public:
    static void destroy(AssassinBossFirstBattle* self, u32 flags);
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<s32>> mIronBallNum_s{};
    gptr<const be<f32>> mGuardAngle_s{};
    gptr<const be<f32>> mAttackInterseptDist_s{};
    sead::SafeString mIronBallKeyName_s{};
    be<s32> mBufferCount{};
    gptr<u8> mBufferData{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBossFirstBattle, mIronBallNum_s, 0x4c);
        BOTW_CHECK_OFFSET(AssassinBossFirstBattle, mGuardAngle_s, 0x50);
        BOTW_CHECK_OFFSET(AssassinBossFirstBattle, mAttackInterseptDist_s, 0x54);
        BOTW_CHECK_OFFSET(AssassinBossFirstBattle, mIronBallKeyName_s, 0x58);
        BOTW_CHECK_OFFSET(AssassinBossFirstBattle, mBufferCount, 0x60);
        BOTW_CHECK_OFFSET(AssassinBossFirstBattle, mBufferData, 0x64);
    }
};
BOTW_CHECK_SIZE(AssassinBossFirstBattle, 0x68);

} // namespace uking::ai
