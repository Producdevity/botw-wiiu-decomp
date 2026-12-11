// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class CapturedActDeadSelector : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<u8>> mIsHandPlace_s{};
    gptr<const be<u8>> mIsDrop_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CapturedActDeadSelector, mIsHandPlace_s, 0x20);
        BOTW_CHECK_OFFSET(CapturedActDeadSelector, mIsDrop_s, 0x24);
    }
};
BOTW_CHECK_SIZE(CapturedActDeadSelector, 0x28);

} // namespace uking::ai
