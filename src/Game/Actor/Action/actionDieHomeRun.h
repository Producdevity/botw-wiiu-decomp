// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DieHomeRun : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xc4]{};
    gptr<const be<f32>> mToStarHeight_s{};
    gptr<const be<f32>> mFallHeight_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DieHomeRun, mToStarHeight_s, 0xd4);
        BOTW_CHECK_OFFSET(DieHomeRun, mFallHeight_s, 0xd8);
    }
};
BOTW_CHECK_SIZE(DieHomeRun, 0xdc);

} // namespace uking::action
