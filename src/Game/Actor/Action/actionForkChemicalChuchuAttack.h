// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkChemicalChuchuAttack : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x50]{};
    gptr<const be<s32>> mLandAtkTime_s{};
    gptr<const be<f32>> mLandAtkRadius_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkChemicalChuchuAttack, mLandAtkTime_s, 0x60);
        BOTW_CHECK_OFFSET(ForkChemicalChuchuAttack, mLandAtkRadius_s, 0x64);
    }
};
BOTW_CHECK_SIZE(ForkChemicalChuchuAttack, 0x68);

} // namespace uking::action
