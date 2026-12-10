// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SetImpulseDamageMin : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mReactionLevel_s{};
    gptr<const be<bool>> mIsGuardable_s{};
    gptr<const be<bool>> mIsGuarantee_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetImpulseDamageMin, mReactionLevel_s, 0x10);
        BOTW_CHECK_OFFSET(SetImpulseDamageMin, mIsGuardable_s, 0x14);
        BOTW_CHECK_OFFSET(SetImpulseDamageMin, mIsGuarantee_s, 0x18);
    }
};
BOTW_CHECK_SIZE(SetImpulseDamageMin, 0x1c);

} // namespace uking::action
