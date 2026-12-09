// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GiveCookResultForNpc : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mCount_d{};
    sead::SafeString mPorchItemName_d{};
    sead::SafeString mCookEffectType_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GiveCookResultForNpc, mCount_d, 0x10);
        BOTW_CHECK_OFFSET(GiveCookResultForNpc, mPorchItemName_d, 0x14);
        BOTW_CHECK_OFFSET(GiveCookResultForNpc, mCookEffectType_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(GiveCookResultForNpc, 0x24);

} // namespace uking::action
