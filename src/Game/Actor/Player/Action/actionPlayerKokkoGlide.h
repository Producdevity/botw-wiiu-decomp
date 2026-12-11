// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerKokkoGlide : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x3c);
    gptr<const be<f32>> mEnergyGlide_s{};
    gptr<const be<f32>> mNoEnergyTime_s{};
    be<u8> mNoEnergyFlag{};
    BOTW_PAD(0x55, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerKokkoGlide, mEnergyGlide_s, 0x4c);
        BOTW_CHECK_OFFSET(PlayerKokkoGlide, mNoEnergyTime_s, 0x50);
        BOTW_CHECK_OFFSET(PlayerKokkoGlide, mNoEnergyFlag, 0x54);
    }
};
BOTW_CHECK_SIZE(PlayerKokkoGlide, 0x58);

} // namespace uking::action
