// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SetCookItemInDemo : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mSetNum_d{};
    sead::SafeString mPorchItemName01_d{};
    sead::SafeString mPorchItemName02_d{};
    sead::SafeString mPorchItemName03_d{};
    sead::SafeString mPorchItemName04_d{};
    sead::SafeString mPorchItemName05_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetCookItemInDemo, mSetNum_d, 0x10);
        BOTW_CHECK_OFFSET(SetCookItemInDemo, mPorchItemName01_d, 0x14);
        BOTW_CHECK_OFFSET(SetCookItemInDemo, mPorchItemName02_d, 0x1c);
        BOTW_CHECK_OFFSET(SetCookItemInDemo, mPorchItemName03_d, 0x24);
        BOTW_CHECK_OFFSET(SetCookItemInDemo, mPorchItemName04_d, 0x2c);
        BOTW_CHECK_OFFSET(SetCookItemInDemo, mPorchItemName05_d, 0x34);
    }
};
BOTW_CHECK_SIZE(SetCookItemInDemo, 0x3c);

} // namespace uking::action
