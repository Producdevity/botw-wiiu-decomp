// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinBossBattle : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool handleMessage_(const ksys::Message& message);
    void loadParams_();

  protected:
    gptr<const be<s32>> mRetFrmDmgAtkTimer_s{};
    gptr<const be<f32>> mIntervalIntensity_s{};
    gptr<const be<f32>> mHomeDist_s{};
    gptr<const be<f32>> mBattleDist_s{};
    gptr<const be<f32>> mDyingLifeRatio_s{};
    gptr<const be<f32>> mBattleDistSecond_s{};
    gptr<const be<f32>> mReturnHeight_s{};
    sead::SafeString mAnchorName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBossBattle, mRetFrmDmgAtkTimer_s, 0x20);
        BOTW_CHECK_OFFSET(AssassinBossBattle, mIntervalIntensity_s, 0x24);
        BOTW_CHECK_OFFSET(AssassinBossBattle, mHomeDist_s, 0x28);
        BOTW_CHECK_OFFSET(AssassinBossBattle, mBattleDist_s, 0x2c);
        BOTW_CHECK_OFFSET(AssassinBossBattle, mDyingLifeRatio_s, 0x30);
        BOTW_CHECK_OFFSET(AssassinBossBattle, mBattleDistSecond_s, 0x34);
        BOTW_CHECK_OFFSET(AssassinBossBattle, mReturnHeight_s, 0x38);
        BOTW_CHECK_OFFSET(AssassinBossBattle, mAnchorName_s, 0x3c);
    }
};
BOTW_CHECK_SIZE(AssassinBossBattle, 0x44);

} // namespace uking::ai
