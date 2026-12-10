// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossChemicalPlus : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<bool>> mIsDeleteAllChildDevice_s{};
    gptr<const be<bool>> mIsSetCanGuardArrowFlag_s{};
    sead::SafeString mChemicalLoopASName_s{};
    sead::SafeString mChmicalPlusASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossChemicalPlus, mIsDeleteAllChildDevice_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossChemicalPlus, mIsSetCanGuardArrowFlag_s, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossChemicalPlus, mChemicalLoopASName_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossChemicalPlus, mChmicalPlusASName_s, 0x28);
    }
};
BOTW_CHECK_SIZE(SiteBossChemicalPlus, 0x30);

} // namespace uking::action
