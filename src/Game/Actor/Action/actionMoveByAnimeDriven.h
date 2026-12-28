// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MoveByAnimeDriven : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<bool>> mIsChangeable_s{};
    gptr<const be<bool>> mIsIgnoreSameAS_s{};
    sead::SafeString mASKeyName_s{};
    sead::SafeString mTargetBoneName_s{};
    be<u8> mHasRegisteredBone{};
    BOTW_PAD(0x29, 0x3);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MoveByAnimeDriven, mIsChangeable_s, 0x10);
        BOTW_CHECK_OFFSET(MoveByAnimeDriven, mIsIgnoreSameAS_s, 0x14);
        BOTW_CHECK_OFFSET(MoveByAnimeDriven, mASKeyName_s, 0x18);
        BOTW_CHECK_OFFSET(MoveByAnimeDriven, mTargetBoneName_s, 0x20);
        BOTW_CHECK_OFFSET(MoveByAnimeDriven, mHasRegisteredBone, 0x28);
    }
};
BOTW_CHECK_SIZE(MoveByAnimeDriven, 0x2c);

} // namespace uking::action
