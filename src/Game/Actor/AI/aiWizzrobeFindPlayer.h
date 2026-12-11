// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WizzrobeFindPlayer : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    gptr<const be<f32>> mHomeTerritoryWidth_s{};
    gptr<const be<f32>> mHomeTerritoryHeight_s{};
    gptr<const be<f32>> mBattleTerritoryWidth_s{};
    gptr<be<bool>> mIsWizzrobeInBattleAreaFlag_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WizzrobeFindPlayer, mHomeTerritoryWidth_s, 0x20);
        BOTW_CHECK_OFFSET(WizzrobeFindPlayer, mHomeTerritoryHeight_s, 0x24);
        BOTW_CHECK_OFFSET(WizzrobeFindPlayer, mBattleTerritoryWidth_s, 0x28);
        BOTW_CHECK_OFFSET(WizzrobeFindPlayer, mIsWizzrobeInBattleAreaFlag_a, 0x2c);
    }
};
BOTW_CHECK_SIZE(WizzrobeFindPlayer, 0x30);

} // namespace uking::ai
