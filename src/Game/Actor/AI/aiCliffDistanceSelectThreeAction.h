// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class CliffDistanceSelectThreeAction : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<f32>> mCheckDist_s{};
    gptr<const be<f32>> mNearCliffDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CliffDistanceSelectThreeAction, mCheckDist_s, 0x20);
        BOTW_CHECK_OFFSET(CliffDistanceSelectThreeAction, mNearCliffDist_s, 0x24);
    }
};
BOTW_CHECK_SIZE(CliffDistanceSelectThreeAction, 0x28);

} // namespace uking::ai
