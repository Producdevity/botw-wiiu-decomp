// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ChemicalStayObjectRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<bool>> mIsCheckDelete_s{};
    u8 mChemFlags{};
    BOTW_PAD(0x25, 0x3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChemicalStayObjectRoot, mIsCheckDelete_s, 0x20);
        BOTW_CHECK_OFFSET(ChemicalStayObjectRoot, mChemFlags, 0x24);
    }
};
BOTW_CHECK_SIZE(ChemicalStayObjectRoot, 0x28);

} // namespace uking::ai
