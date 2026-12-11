// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WetSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

    bool isFinished() const;

    bool isFailed() const;

  protected:
    gptr<const be<f32>> mWetRateThreashold_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(WetSelect, mWetRateThreashold_s, 0x20); }
};
BOTW_CHECK_SIZE(WetSelect, 0x24);

} // namespace uking::ai
