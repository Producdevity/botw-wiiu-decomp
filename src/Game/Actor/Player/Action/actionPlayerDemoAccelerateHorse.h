// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerDemoAccelerateHorse : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mInputAccelerateFrame_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerDemoAccelerateHorse, mInputAccelerateFrame_s, 0x10);
        BOTW_CHECK_OFFSET(PlayerDemoAccelerateHorse, mASName_s, 0x14);
    }
};
BOTW_CHECK_SIZE(PlayerDemoAccelerateHorse, 0x1c);

} // namespace uking::action
