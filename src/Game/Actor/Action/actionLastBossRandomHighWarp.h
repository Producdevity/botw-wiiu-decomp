// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossRandomHighWarp : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x88]{};
    gptr<const be<s32>> mHighPosWarpRate_s{};
    gptr<const be<s32>> mRandomRate_s{};
    gptr<const be<f32>> mHighOffsetY_s{};
    gptr<const be<f32>> mLifeCondition_s{};
    u8 mPada8[0x4]{};
    be<s32> mWarpNum{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossRandomHighWarp, mHighPosWarpRate_s, 0x98);
        BOTW_CHECK_OFFSET(LastBossRandomHighWarp, mRandomRate_s, 0x9c);
        BOTW_CHECK_OFFSET(LastBossRandomHighWarp, mHighOffsetY_s, 0xa0);
        BOTW_CHECK_OFFSET(LastBossRandomHighWarp, mLifeCondition_s, 0xa4);
        BOTW_CHECK_OFFSET(LastBossRandomHighWarp, mWarpNum, 0xac);
    }
};
BOTW_CHECK_SIZE(LastBossRandomHighWarp, 0xb0);

} // namespace uking::action
