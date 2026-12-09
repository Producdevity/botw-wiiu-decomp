// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DeletePorchItemIncludeEquip : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mDeleteNum_d{};
    sead::SafeString mPorchItemName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DeletePorchItemIncludeEquip, mDeleteNum_d, 0x10);
        BOTW_CHECK_OFFSET(DeletePorchItemIncludeEquip, mPorchItemName_d, 0x14);
    }
};
BOTW_CHECK_SIZE(DeletePorchItemIncludeEquip, 0x1c);

} // namespace uking::action
