// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class CreateActor : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mCreatePriorityState_s{};
    gptr<const be<f32>> mScale_s{};
    sead::SafeString mActorName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CreateActor, mCreatePriorityState_s, 0x20);
        BOTW_CHECK_OFFSET(CreateActor, mScale_s, 0x24);
        BOTW_CHECK_OFFSET(CreateActor, mActorName_s, 0x28);
    }
};
BOTW_CHECK_SIZE(CreateActor, 0x30);

} // namespace uking::ai
