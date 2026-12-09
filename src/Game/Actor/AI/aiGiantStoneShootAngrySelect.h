// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GiantStoneShootAngrySelect : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<s32>> mThrowableAngryRate_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<gptr<ksys::act::BaseProcHandle>> mIgniteHandle_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiantStoneShootAngrySelect, mThrowableAngryRate_s, 0x20);
        BOTW_CHECK_OFFSET(GiantStoneShootAngrySelect, mTargetPos_d, 0x24);
        BOTW_CHECK_OFFSET(GiantStoneShootAngrySelect, mIgniteHandle_d, 0x28);
    }
};
BOTW_CHECK_SIZE(GiantStoneShootAngrySelect, 0x2c);

} // namespace uking::ai
