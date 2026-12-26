// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class NearCreateSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;
    bool isFailed() const;
    void enter_(ksys::act::ai::InlineParamPack* params);

  protected:
    bool isNearCreate() const;

    gptr<const be<bool>> mIsNearCreate_m{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(NearCreateSelect, mIsNearCreate_m, 0x20); }
};
BOTW_CHECK_SIZE(NearCreateSelect, 0x24);

} // namespace uking::ai
