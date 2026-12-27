// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PriestBossSynchroMode : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mBasePad[0x4]{};
    gptr<be<s32>> mAttackType_a{};
    gptr<be<u8>> mBoolVar_a{};
    be<u32> mState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossSynchroMode, mAttackType_a, 0x24);
        BOTW_CHECK_OFFSET(PriestBossSynchroMode, mBoolVar_a, 0x28);
        BOTW_CHECK_OFFSET(PriestBossSynchroMode, mState, 0x2c);
    }
};
BOTW_CHECK_SIZE(PriestBossSynchroMode, 0x30);

} // namespace uking::ai
