// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

class OnEnterSwapActorBase : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<bool>> mOnGroundPos_s{};
    actor::ProcLink mSwapActor{};
    u8 mPad28[0x30]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OnEnterSwapActorBase, mOnGroundPos_s, 0x18);
        BOTW_CHECK_OFFSET(OnEnterSwapActorBase, mSwapActor, 0x1c);
    }
};
BOTW_CHECK_SIZE(OnEnterSwapActorBase, 0x58);

} // namespace uking::action
