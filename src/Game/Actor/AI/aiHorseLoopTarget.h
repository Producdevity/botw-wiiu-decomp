// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HorseLoopTarget : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mTargetName_s{};
    gptr<const be<bool>> mIsFlip_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseLoopTarget, mTargetName_s, 0x20);
        BOTW_CHECK_OFFSET(HorseLoopTarget, mIsFlip_s, 0x28);
    }
};
BOTW_CHECK_SIZE(HorseLoopTarget, 0x2c);

} // namespace uking::ai
