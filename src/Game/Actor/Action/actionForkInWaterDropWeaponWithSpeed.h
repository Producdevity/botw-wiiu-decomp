// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkInWaterDropWeaponWithSpeed : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x14);
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mOutWaterDepth_s{};
    be<bool> mIsDropped{};
    BOTW_PAD(0x2d, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkInWaterDropWeaponWithSpeed, mInWaterDepth_s, 0x24);
        BOTW_CHECK_OFFSET(ForkInWaterDropWeaponWithSpeed, mOutWaterDepth_s, 0x28);
        BOTW_CHECK_OFFSET(ForkInWaterDropWeaponWithSpeed, mIsDropped, 0x2c);
    }
};
BOTW_CHECK_SIZE(ForkInWaterDropWeaponWithSpeed, 0x30);

} // namespace uking::action
