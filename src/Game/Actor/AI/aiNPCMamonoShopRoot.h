// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCMamonoShopRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool hasPreDeleteCb();

  protected:
    u8 mStatePad[0x180]{};
    sead::SafeString mMamonoShopPlacement_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCMamonoShopRoot, mMamonoShopPlacement_m, 0x1a0);
    }
};
BOTW_CHECK_SIZE(NPCMamonoShopRoot, 0x1a8);

} // namespace uking::ai
