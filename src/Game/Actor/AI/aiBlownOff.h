// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class BlownOff : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mDrownDepth_s{};
    gptr<const be<bool>> mIsForceGetUp_s{};
    gptr<const be<bool>> mIsIceBreak_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BlownOff, mDrownDepth_s, 0x20);
        BOTW_CHECK_OFFSET(BlownOff, mIsForceGetUp_s, 0x24);
        BOTW_CHECK_OFFSET(BlownOff, mIsIceBreak_s, 0x28);
    }
};
BOTW_CHECK_SIZE(BlownOff, 0x2c);

} // namespace uking::ai
