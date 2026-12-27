// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ChallengeChainRing : public ksys::act::ai::Action {
  public:
    static ChallengeChainRing* construct(ChallengeChainRing* self, const InitArg& arg);

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x7c4]{};
    gptr<const be<f32>> mChainRingOrbitSpeed_m{};
    gptr<const be<bool>> mIsFirstNode_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChallengeChainRing, mChainRingOrbitSpeed_m, 0x7d4);
        BOTW_CHECK_OFFSET(ChallengeChainRing, mIsFirstNode_m, 0x7d8);
    }
};
BOTW_CHECK_SIZE(ChallengeChainRing, 0x7dc);

} // namespace uking::action
