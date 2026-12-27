// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class LastBossShootGaleArrowRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x24);
    sead::SafeString mArrowName{};
    BOTW_PAD(0x4c, 0x8);
    be<s32> mArrowIdx{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossShootGaleArrowRoot, mArrowName, 0x44);
        BOTW_CHECK_OFFSET(LastBossShootGaleArrowRoot, mArrowIdx, 0x54);
    }
};
BOTW_CHECK_SIZE(LastBossShootGaleArrowRoot, 0x58);

} // namespace uking::ai
