// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinBattleRange : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<s32>> mScapeGoatCheckInterval_s{};
    gptr<const be<s32>> mServiceCheckInterval_s{};
    gptr<const be<s32>> mServicePer_s{};
    gptr<const be<f32>> mScapeGoatPer_s{};
    gptr<const be<f32>> mServiceDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBattleRange, mScapeGoatCheckInterval_s, 0x4c);
        BOTW_CHECK_OFFSET(AssassinBattleRange, mServiceCheckInterval_s, 0x50);
        BOTW_CHECK_OFFSET(AssassinBattleRange, mServicePer_s, 0x54);
        BOTW_CHECK_OFFSET(AssassinBattleRange, mScapeGoatPer_s, 0x58);
        BOTW_CHECK_OFFSET(AssassinBattleRange, mServiceDist_s, 0x5c);
    }
};
BOTW_CHECK_SIZE(AssassinBattleRange, 0x60);

} // namespace uking::ai
