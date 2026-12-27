// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Carried : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool hasUpdateForPreDeleteCb();
    void loadParams_();

  protected:
    gptr<const be<s32>> mBindType_s{};
    gptr<const be<f32>> mFailDistance_s{};
    gptr<const be<bool>> mIsCreateItem_s{};
    gptr<const be<bool>> mIsRecoverCharCtrlAxis_s{};
    gptr<const be<bool>> mIsUseConstraint_s{};
    gptr<const be<bool>> mIsOnBaseLink_s{};
    gptr<const be<bool>> mIsChangeable_s{};
    sead::SafeString mHoldOnXLinkKey_s{};
    BOTW_PAD(0x34, 0x74);
    u8 mConstraint[0x10]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Carried, mBindType_s, 0x10);
        BOTW_CHECK_OFFSET(Carried, mFailDistance_s, 0x14);
        BOTW_CHECK_OFFSET(Carried, mIsCreateItem_s, 0x18);
        BOTW_CHECK_OFFSET(Carried, mIsRecoverCharCtrlAxis_s, 0x1c);
        BOTW_CHECK_OFFSET(Carried, mIsUseConstraint_s, 0x20);
        BOTW_CHECK_OFFSET(Carried, mIsOnBaseLink_s, 0x24);
        BOTW_CHECK_OFFSET(Carried, mIsChangeable_s, 0x28);
        BOTW_CHECK_OFFSET(Carried, mHoldOnXLinkKey_s, 0x2c);
        BOTW_CHECK_OFFSET(Carried, mConstraint, 0xa8);
    }
};
BOTW_CHECK_SIZE(Carried, 0xb8);

} // namespace uking::action
