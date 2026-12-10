// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OpenPickup : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<bool>> mIsAddPorch_d{};
    sead::SafeString mPorchItemName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OpenPickup, mIsAddPorch_d, 0x10);
        BOTW_CHECK_OFFSET(OpenPickup, mPorchItemName_d, 0x14);
    }
};
BOTW_CHECK_SIZE(OpenPickup, 0x1c);

} // namespace uking::action
