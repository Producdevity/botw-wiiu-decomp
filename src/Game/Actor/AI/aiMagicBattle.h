// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MagicBattle : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<s32>> mEnlargeTime_s{};
    gptr<const be<s32>> mMagicPer_s{};
    gptr<const be<s32>> mAttackPowDirect_s{};
    gptr<const be<f32>> mAttackRatio_s{};
    gptr<const be<f32>> mBreathSize_s{};
    sead::SafeString mMagicName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MagicBattle, mEnlargeTime_s, 0x4c);
        BOTW_CHECK_OFFSET(MagicBattle, mMagicPer_s, 0x50);
        BOTW_CHECK_OFFSET(MagicBattle, mAttackPowDirect_s, 0x54);
        BOTW_CHECK_OFFSET(MagicBattle, mAttackRatio_s, 0x58);
        BOTW_CHECK_OFFSET(MagicBattle, mBreathSize_s, 0x5c);
        BOTW_CHECK_OFFSET(MagicBattle, mMagicName_s, 0x60);
    }
};
BOTW_CHECK_SIZE(MagicBattle, 0x68);

} // namespace uking::ai
