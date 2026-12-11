// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DeletePorchItemIncludeEquip : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mDeleteNum_d{};
    sead::SafeString mPorchItemName_d{};
    be<u8> mFinishedFlag{};
    be<u8> mRemovedFlag{};
    BOTW_PAD(0x1e, 0x2);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DeletePorchItemIncludeEquip, mDeleteNum_d, 0x10);
        BOTW_CHECK_OFFSET(DeletePorchItemIncludeEquip, mPorchItemName_d, 0x14);
        BOTW_CHECK_OFFSET(DeletePorchItemIncludeEquip, mFinishedFlag, 0x1c);
        BOTW_CHECK_OFFSET(DeletePorchItemIncludeEquip, mRemovedFlag, 0x1d);
    }
};
BOTW_CHECK_SIZE(DeletePorchItemIncludeEquip, 0x20);

} // namespace uking::action
