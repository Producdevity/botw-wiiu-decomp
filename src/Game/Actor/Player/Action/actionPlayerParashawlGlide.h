// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerParashawlGlide : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool isChangeable() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    be<u8> mChangeable{};
    BOTW_PAD(0x11, 0x3b);
    gptr<const be<f32>> mEnergyGlide_s{};
    gptr<const be<f32>> mNoEnergyTime_s{};
    BOTW_PAD(0x54, 0x08);
    be<u8> mNoEnergyFinished{};
    BOTW_PAD(0x5d, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerParashawlGlide, mChangeable, 0x10);
        BOTW_CHECK_OFFSET(PlayerParashawlGlide, mEnergyGlide_s, 0x4c);
        BOTW_CHECK_OFFSET(PlayerParashawlGlide, mNoEnergyTime_s, 0x50);
        BOTW_CHECK_OFFSET(PlayerParashawlGlide, mNoEnergyFinished, 0x5c);
    }
};
BOTW_CHECK_SIZE(PlayerParashawlGlide, 0x60);

} // namespace uking::action
