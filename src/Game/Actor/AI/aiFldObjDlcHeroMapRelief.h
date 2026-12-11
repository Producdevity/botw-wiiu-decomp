// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class FldObjDlcHeroMapRelief : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    sead::SafeString mOpenFlag_m{};
    sead::SafeString mClearFlag_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FldObjDlcHeroMapRelief, mOpenFlag_m, 0x20);
        BOTW_CHECK_OFFSET(FldObjDlcHeroMapRelief, mClearFlag_m, 0x28);
    }
};
BOTW_CHECK_SIZE(FldObjDlcHeroMapRelief, 0x30);

} // namespace uking::ai
