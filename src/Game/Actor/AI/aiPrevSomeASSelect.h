// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"
#include <array>
#include "prim/seadSafeString.h"

namespace uking::ai {

class PrevSomeASSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;
    bool isFailed() const;
    void enter_(ksys::act::ai::InlineParamPack* params);

  protected:
    gptr<const be<s32>> mSeqBank_s{};
    gptr<const be<s32>> mTargetBone_s{};
    std::array<sead::SafeString, 6> mASNames_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PrevSomeASSelect, mSeqBank_s, 0x20);
        BOTW_CHECK_OFFSET(PrevSomeASSelect, mTargetBone_s, 0x24);
        BOTW_CHECK_OFFSET(PrevSomeASSelect, mASNames_s, 0x28);
    }
};
BOTW_CHECK_SIZE(PrevSomeASSelect, 0x58);

} // namespace uking::ai
