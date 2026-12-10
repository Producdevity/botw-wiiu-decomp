// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerParashawlGlide : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x3c);
    gptr<const be<f32>> mEnergyGlide_s{};
    gptr<const be<f32>> mNoEnergyTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerParashawlGlide, mEnergyGlide_s, 0x4c);
        BOTW_CHECK_OFFSET(PlayerParashawlGlide, mNoEnergyTime_s, 0x50);
    }
};
BOTW_CHECK_SIZE(PlayerParashawlGlide, 0x54);

} // namespace uking::action
