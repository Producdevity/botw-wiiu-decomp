// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SimpleKokkoRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mAliveTime_s{};
    gptr<void> mAttackTargetActorLink_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SimpleKokkoRoot, mAliveTime_s, 0x20);
        BOTW_CHECK_OFFSET(SimpleKokkoRoot, mAttackTargetActorLink_a, 0x24);
    }
};
BOTW_CHECK_SIZE(SimpleKokkoRoot, 0x28);

} // namespace uking::ai
