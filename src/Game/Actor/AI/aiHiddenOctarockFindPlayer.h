// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HiddenOctarockFindPlayer : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mLostTimer_s{};
    gptr<const be<f32>> mFarDist_s{};
    gptr<const be<f32>> mActorRadius_s{};
    gptr<const be<f32>> mLostDistOffset_s{};
    gptr<const be<f32>> mNoticeDelayTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HiddenOctarockFindPlayer, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(HiddenOctarockFindPlayer, mLostTimer_s, 0x24);
        BOTW_CHECK_OFFSET(HiddenOctarockFindPlayer, mFarDist_s, 0x28);
        BOTW_CHECK_OFFSET(HiddenOctarockFindPlayer, mActorRadius_s, 0x2c);
        BOTW_CHECK_OFFSET(HiddenOctarockFindPlayer, mLostDistOffset_s, 0x30);
        BOTW_CHECK_OFFSET(HiddenOctarockFindPlayer, mNoticeDelayTime_s, 0x34);
    }
};
BOTW_CHECK_SIZE(HiddenOctarockFindPlayer, 0x38);

} // namespace uking::ai
