// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GolemSleepTypeSelect : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;

    bool isFailed() const;

  protected:
    sead::SafeString mSleepType_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GolemSleepTypeSelect, mSleepType_s, 0x20); }
};
BOTW_CHECK_SIZE(GolemSleepTypeSelect, 0x28);

} // namespace uking::ai
