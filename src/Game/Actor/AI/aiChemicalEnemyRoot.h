// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ChemicalEnemyRoot : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x110]{};
    gptr<const be<bool>> mIsElementNoHit_s{};
    gptr<const be<bool>> mIsElectricWater_s{};
    sead::SafeString mColorASName_s{};
    be<u8> mHasColorAS{};
    be<u8> mField141{};
    BOTW_PAD(0x142, 0x02);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChemicalEnemyRoot, mIsElementNoHit_s, 0x130);
        BOTW_CHECK_OFFSET(ChemicalEnemyRoot, mIsElectricWater_s, 0x134);
        BOTW_CHECK_OFFSET(ChemicalEnemyRoot, mColorASName_s, 0x138);
        BOTW_CHECK_OFFSET(ChemicalEnemyRoot, mHasColorAS, 0x140);
        BOTW_CHECK_OFFSET(ChemicalEnemyRoot, mField141, 0x141);
    }
};
BOTW_CHECK_SIZE(ChemicalEnemyRoot, 0x144);

} // namespace uking::ai
