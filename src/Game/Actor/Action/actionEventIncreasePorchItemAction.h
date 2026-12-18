// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventIncreasePorchItemAction : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mValue_d{};
    sead::SafeString mPorchItemName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventIncreasePorchItemAction, mValue_d, 0x10);
        BOTW_CHECK_OFFSET(EventIncreasePorchItemAction, mPorchItemName_d, 0x14);
    }
};
BOTW_CHECK_SIZE(EventIncreasePorchItemAction, 0x1c);

} // namespace uking::action
