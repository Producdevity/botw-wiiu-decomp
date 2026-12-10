// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TurnAndChargeAndShoot : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x64);
    gptr<const be<f32>> mRotSpeed_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(TurnAndChargeAndShoot, mRotSpeed_s, 0x74); }
};
BOTW_CHECK_SIZE(TurnAndChargeAndShoot, 0x78);

} // namespace uking::action
