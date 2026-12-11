// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PrevASSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool isFinished() const;
    bool isFailed() const;

  protected:
    sead::SafeString mASName_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PrevASSelect, mASName_s, 0x20); }
};
BOTW_CHECK_SIZE(PrevASSelect, 0x28);

} // namespace uking::ai
