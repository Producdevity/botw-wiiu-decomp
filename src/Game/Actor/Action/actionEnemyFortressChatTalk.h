// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EnemyFortressChatTalk : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mTryNum_s{};
    gptr<const be<s32>> mTimeOut_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    gptr<void> mRegistedActorUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyFortressChatTalk, mTryNum_s, 0x10);
        BOTW_CHECK_OFFSET(EnemyFortressChatTalk, mTimeOut_s, 0x14);
        BOTW_CHECK_OFFSET(EnemyFortressChatTalk, mTargetActor_d, 0x18);
        BOTW_CHECK_OFFSET(EnemyFortressChatTalk, mRegistedActorUnit_a, 0x1c);
    }
};
BOTW_CHECK_SIZE(EnemyFortressChatTalk, 0x20);

} // namespace uking::action
