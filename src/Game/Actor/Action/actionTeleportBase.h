// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TeleportBase : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mWaitTime_s{};
    gptr<const be<s32>> mTimeRand_s{};
    gptr<const be<bool>> mIsUseChangePos_s{};
    gptr<const be<bool>> mIsLifeGageKeep_s{};
    sead::SafeString mEffectName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TeleportBase, mWaitTime_s, 0x10);
        BOTW_CHECK_OFFSET(TeleportBase, mTimeRand_s, 0x14);
        BOTW_CHECK_OFFSET(TeleportBase, mIsUseChangePos_s, 0x18);
        BOTW_CHECK_OFFSET(TeleportBase, mIsLifeGageKeep_s, 0x1c);
        BOTW_CHECK_OFFSET(TeleportBase, mEffectName_s, 0x20);
        BOTW_CHECK_OFFSET(TeleportBase, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(TeleportBase, 0x2c);

} // namespace uking::action
