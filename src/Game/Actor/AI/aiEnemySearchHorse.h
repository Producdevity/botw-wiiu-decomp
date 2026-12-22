// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemySearchHorse : public ksys::act::ai::Ai {
  public:
    static EnemySearchHorse* construct(EnemySearchHorse* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mRepathTime_s{};
    gptr<const be<f32>> mSearchDist_s{};
    gptr<const be<f32>> mRideRadius_s{};
    gptr<const be<bool>> mNoWeaponRiding_s{};
    BOTW_PAD(0x30, 0x94);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemySearchHorse, mRepathTime_s, 0x20);
        BOTW_CHECK_OFFSET(EnemySearchHorse, mSearchDist_s, 0x24);
        BOTW_CHECK_OFFSET(EnemySearchHorse, mRideRadius_s, 0x28);
        BOTW_CHECK_OFFSET(EnemySearchHorse, mNoWeaponRiding_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(EnemySearchHorse, 0xc4);

} // namespace uking::ai
