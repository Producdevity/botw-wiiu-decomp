// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TargetOnMovableNavmeshSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<f32>> mCheckDist_s{};
    gptr<const be<f32>> mOnStopCheckDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TargetOnMovableNavmeshSelect, mCheckDist_s, 0x20);
        BOTW_CHECK_OFFSET(TargetOnMovableNavmeshSelect, mOnStopCheckDist_s, 0x24);
    }
};
BOTW_CHECK_SIZE(TargetOnMovableNavmeshSelect, 0x28);

} // namespace uking::ai
