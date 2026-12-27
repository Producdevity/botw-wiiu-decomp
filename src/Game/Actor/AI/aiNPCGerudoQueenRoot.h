// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCGerudoQueenRoot : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x180]{};
    gptr<const be<bool>> mIsOnHelmet_m{};
    be<u32> mField1a4{};
    be<u8> mIsSoundSet{};
    BOTW_PAD(0x1a9, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCGerudoQueenRoot, mIsOnHelmet_m, 0x1a0);
        BOTW_CHECK_OFFSET(NPCGerudoQueenRoot, mField1a4, 0x1a4);
        BOTW_CHECK_OFFSET(NPCGerudoQueenRoot, mIsSoundSet, 0x1a8);
    }
};
BOTW_CHECK_SIZE(NPCGerudoQueenRoot, 0x1ac);

} // namespace uking::ai
