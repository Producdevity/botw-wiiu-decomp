// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class NPCSearch : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsHearing_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTarget_d{};
    BOTW_PAD(0x2c, 0x4);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCSearch, mIsHearing_d, 0x20);
        BOTW_CHECK_OFFSET(NPCSearch, mTargetPos_d, 0x24);
        BOTW_CHECK_OFFSET(NPCSearch, mTarget_d, 0x28);
    }
};
BOTW_CHECK_SIZE(NPCSearch, 0x30);

} // namespace uking::ai
