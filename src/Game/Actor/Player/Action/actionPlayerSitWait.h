// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerSitWait : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mAutoRecoverRate_s{};
    gptr<const be<f32>> mEnergyAutoRecover_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerSitWait, mAutoRecoverRate_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerSitWait, mEnergyAutoRecover_s, 0x18);
    }
};
BOTW_CHECK_SIZE(PlayerSitWait, 0x1c);

} // namespace uking::action
