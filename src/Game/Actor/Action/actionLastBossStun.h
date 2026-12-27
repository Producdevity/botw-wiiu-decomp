// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossStun : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mStunTime_s{};
    gptr<const be<f32>> mAddStunTime_s{};
    gptr<const be<f32>> mShockWaveDownTime_s{};
    u8 mFlag1c{};
    u8 mFlag1d{};
    u8 mFlag1e{};
    u8 mFlag1f{};
    be<f32> mTimer{};
    be<f32> mMaxTimer{};
    be<f32> mField28{};
    sead::Vector3f mVec2c{};
    BOTW_PAD(0x38, 0x10);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossStun, mStunTime_s, 0x10);
        BOTW_CHECK_OFFSET(LastBossStun, mAddStunTime_s, 0x14);
        BOTW_CHECK_OFFSET(LastBossStun, mShockWaveDownTime_s, 0x18);
        BOTW_CHECK_OFFSET(LastBossStun, mFlag1c, 0x1c);
        BOTW_CHECK_OFFSET(LastBossStun, mFlag1d, 0x1d);
        BOTW_CHECK_OFFSET(LastBossStun, mFlag1e, 0x1e);
        BOTW_CHECK_OFFSET(LastBossStun, mFlag1f, 0x1f);
        BOTW_CHECK_OFFSET(LastBossStun, mTimer, 0x20);
        BOTW_CHECK_OFFSET(LastBossStun, mMaxTimer, 0x24);
        BOTW_CHECK_OFFSET(LastBossStun, mField28, 0x28);
        BOTW_CHECK_OFFSET(LastBossStun, mVec2c, 0x2c);
    }
};
BOTW_CHECK_SIZE(LastBossStun, 0x48);

} // namespace uking::action
