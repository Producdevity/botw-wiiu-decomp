// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AddCarriedBase : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool updateForPreDelete();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool hasUpdateForPreDeleteCb();

  protected:
    gptr<const be<f32>> mFailDistance_s{};
    gptr<const be<bool>> mIsRecoverCharCtrlAxis_s{};
    gptr<const be<bool>> mIsUseConstraint_s{};
    sead::SafeString mHoldOnXLinkKey_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AddCarriedBase, mFailDistance_s, 0x20);
        BOTW_CHECK_OFFSET(AddCarriedBase, mIsRecoverCharCtrlAxis_s, 0x24);
        BOTW_CHECK_OFFSET(AddCarriedBase, mIsUseConstraint_s, 0x28);
        BOTW_CHECK_OFFSET(AddCarriedBase, mHoldOnXLinkKey_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(AddCarriedBase, 0x34);

} // namespace uking::ai
