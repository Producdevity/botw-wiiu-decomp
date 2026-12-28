// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <array>

#include "Game/Actor/AI/aiObjectPropsCommon.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KorokAnswerResponceRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mEffectDispSize_m{};
    gptr<const be<bool>> mIsNoResponceSound_m{};
    sead::SafeString mEffectDispActorName_m{};
    gptr<const sead::Vector3f> mEffectDIspOffset_m{};
    props::ActorHandle mTargetLink{};
    u8 mStarted{};
    u8 mSoundStarted{};
    BOTW_PAD(0x42, 0x02);
    std::array<u8, 0x10> mSoundHandle{};
    std::array<u8, 0x10> mEffectHandle{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KorokAnswerResponceRoot, mEffectDispSize_m, 0x20);
        BOTW_CHECK_OFFSET(KorokAnswerResponceRoot, mIsNoResponceSound_m, 0x24);
        BOTW_CHECK_OFFSET(KorokAnswerResponceRoot, mEffectDispActorName_m, 0x28);
        BOTW_CHECK_OFFSET(KorokAnswerResponceRoot, mEffectDIspOffset_m, 0x30);
        BOTW_CHECK_OFFSET(KorokAnswerResponceRoot, mTargetLink, 0x34);
        BOTW_CHECK_OFFSET(KorokAnswerResponceRoot, mStarted, 0x40);
        BOTW_CHECK_OFFSET(KorokAnswerResponceRoot, mSoundStarted, 0x41);
        BOTW_CHECK_OFFSET(KorokAnswerResponceRoot, mSoundHandle, 0x44);
        BOTW_CHECK_OFFSET(KorokAnswerResponceRoot, mEffectHandle, 0x54);
    }
};
BOTW_CHECK_SIZE(KorokAnswerResponceRoot, 0x64);

} // namespace uking::ai
