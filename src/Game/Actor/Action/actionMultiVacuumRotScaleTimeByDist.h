// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MultiVacuumRotScaleTimeByDist : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x140]{};
    gptr<const be<f32>> mMaxTimeDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MultiVacuumRotScaleTimeByDist, mMaxTimeDist_s, 0x150);
    }
};
BOTW_CHECK_SIZE(MultiVacuumRotScaleTimeByDist, 0x154);

} // namespace uking::action
