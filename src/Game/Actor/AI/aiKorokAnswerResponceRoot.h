// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KorokAnswerResponceRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mEffectDispSize_m{};
    gptr<const be<bool>> mIsNoResponceSound_m{};
    sead::SafeString mEffectDispActorName_m{};
    gptr<const sead::Vector3f> mEffectDIspOffset_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KorokAnswerResponceRoot, mEffectDispSize_m, 0x20);
        BOTW_CHECK_OFFSET(KorokAnswerResponceRoot, mIsNoResponceSound_m, 0x24);
        BOTW_CHECK_OFFSET(KorokAnswerResponceRoot, mEffectDispActorName_m, 0x28);
        BOTW_CHECK_OFFSET(KorokAnswerResponceRoot, mEffectDIspOffset_m, 0x30);
    }
};
BOTW_CHECK_SIZE(KorokAnswerResponceRoot, 0x34);

} // namespace uking::ai
