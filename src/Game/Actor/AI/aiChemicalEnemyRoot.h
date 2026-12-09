// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ChemicalEnemyRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x110]{};
    gptr<const be<bool>> mIsElementNoHit_s{};
    gptr<const be<bool>> mIsElectricWater_s{};
    sead::SafeString mColorASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChemicalEnemyRoot, mIsElementNoHit_s, 0x130);
        BOTW_CHECK_OFFSET(ChemicalEnemyRoot, mIsElectricWater_s, 0x134);
        BOTW_CHECK_OFFSET(ChemicalEnemyRoot, mColorASName_s, 0x138);
    }
};
BOTW_CHECK_SIZE(ChemicalEnemyRoot, 0x140);

} // namespace uking::ai
