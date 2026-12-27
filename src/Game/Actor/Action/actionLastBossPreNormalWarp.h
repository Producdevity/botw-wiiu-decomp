// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossPreNormalWarp : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mPreWarpWaitTime_s{};
    gptr<const be<f32>> mPosReduce_s{};
    gptr<const be<bool>> mIsDeleteEffect_s{};
    sead::SafeString mASName_s{};
    gptr<be<bool>> mIsPartsWarpEffectSync_d{};
    be<f32> mWaitTimer{};
    be<f32> mWaitTimerInit{};
    be<f32> mField30{};
    be<f32> mField34{};
    be<f32> mField38{};
    be<f32> mField3c{};
    be<f32> mField40{};
    be<u8> mFlag44{};
    be<u8> mFlag45{};
    be<u8> mFlag46{};
    BOTW_PAD(0x47, 0x01);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mPreWarpWaitTime_s, 0x10);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mPosReduce_s, 0x14);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mIsDeleteEffect_s, 0x18);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mASName_s, 0x1c);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mIsPartsWarpEffectSync_d, 0x24);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mWaitTimer, 0x28);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mWaitTimerInit, 0x2c);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mField30, 0x30);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mField34, 0x34);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mField38, 0x38);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mField3c, 0x3c);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mField40, 0x40);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mFlag44, 0x44);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mFlag45, 0x45);
        BOTW_CHECK_OFFSET(LastBossPreNormalWarp, mFlag46, 0x46);
    }
};
BOTW_CHECK_SIZE(LastBossPreNormalWarp, 0x48);

} // namespace uking::action
