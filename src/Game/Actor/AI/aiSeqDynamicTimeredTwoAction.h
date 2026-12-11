// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SeqDynamicTimeredTwoAction : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x28);
    gptr<be<s32>> mDynFirstActionTime_d{};
    gptr<be<s32>> mDynSecondActionTime_d{};
    gptr<be<s32>> mDynAllActionTime_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SeqDynamicTimeredTwoAction, mDynFirstActionTime_d, 0x48);
        BOTW_CHECK_OFFSET(SeqDynamicTimeredTwoAction, mDynSecondActionTime_d, 0x4c);
        BOTW_CHECK_OFFSET(SeqDynamicTimeredTwoAction, mDynAllActionTime_d, 0x50);
    }
};
BOTW_CHECK_SIZE(SeqDynamicTimeredTwoAction, 0x54);

} // namespace uking::ai
