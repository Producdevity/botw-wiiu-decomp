// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GanonShockRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsDoRecoverAction_s{};
    gptr<const be<bool>> mIsGuardJust_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonShockRoot, mIsDoRecoverAction_s, 0x20);
        BOTW_CHECK_OFFSET(GanonShockRoot, mIsGuardJust_s, 0x24);
    }
};
BOTW_CHECK_SIZE(GanonShockRoot, 0x28);

} // namespace uking::ai
