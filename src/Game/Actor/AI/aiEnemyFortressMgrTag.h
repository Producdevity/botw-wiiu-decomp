// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyFortressMgrTag : public ksys::act::ai::Ai {
  public:
    bool handleMessage_(const ksys::Message& msg);
    bool handleAck_(const ksys::MessageAck& ack);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mCheckInterval_s{};
    gptr<const be<f32>> mChangePer_s{};
    gptr<void> mRegistedActorUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyFortressMgrTag, mCheckInterval_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyFortressMgrTag, mChangePer_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyFortressMgrTag, mRegistedActorUnit_a, 0x28);
    }
};
BOTW_CHECK_SIZE(EnemyFortressMgrTag, 0x2c);

} // namespace uking::ai
