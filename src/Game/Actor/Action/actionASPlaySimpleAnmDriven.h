// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ASPlaySimpleAnmDriven : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<bool>> mIsIgnoreSame_s{};
    gptr<const be<bool>> mIsChangeable_s{};
    gptr<const be<bool>> mResetTransBoneOnLeave_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ASPlaySimpleAnmDriven, mIsIgnoreSame_s, 0x10);
        BOTW_CHECK_OFFSET(ASPlaySimpleAnmDriven, mIsChangeable_s, 0x14);
        BOTW_CHECK_OFFSET(ASPlaySimpleAnmDriven, mResetTransBoneOnLeave_s, 0x18);
        BOTW_CHECK_OFFSET(ASPlaySimpleAnmDriven, mASName_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(ASPlaySimpleAnmDriven, 0x24);

} // namespace uking::action
