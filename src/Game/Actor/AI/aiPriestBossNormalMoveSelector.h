// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class PriestBossNormalMoveSelector : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x4);
    gptr<sead::Vector3f> mMoveTargetPos_d{};
    BOTW_PAD(0x28, 0x4);
    be<s32> mActorMode2C{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossNormalMoveSelector, mMoveTargetPos_d, 0x24);
        BOTW_CHECK_OFFSET(PriestBossNormalMoveSelector, mActorMode2C, 0x2c);
    }
};
BOTW_CHECK_SIZE(PriestBossNormalMoveSelector, 0x30);

} // namespace uking::ai
