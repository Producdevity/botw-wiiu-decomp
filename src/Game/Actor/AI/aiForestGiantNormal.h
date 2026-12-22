// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ForestGiantNormal : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool handleMessage_(const ksys::Message& msg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x284]{};
    gptr<const be<f32>> mSleepingHearAwnRatio_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForestGiantNormal, mSleepingHearAwnRatio_s, 0x2a4);
    }
};
BOTW_CHECK_SIZE(ForestGiantNormal, 0x2a8);

} // namespace uking::ai
