// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TurnToActor : public ksys::act::ai::Action {
  public:
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<be<s32>> mASSlot_d{};
    gptr<be<s32>> mSequenceBank_d{};
    gptr<be<bool>> mIsIgnoreSame_d{};
    gptr<be<bool>> mIsChangeable_d{};
    sead::SafeString mASName_d{};
    sead::SafeString mDemoASName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TurnToActor, mASSlot_d, 0x14);
        BOTW_CHECK_OFFSET(TurnToActor, mSequenceBank_d, 0x18);
        BOTW_CHECK_OFFSET(TurnToActor, mIsIgnoreSame_d, 0x1c);
        BOTW_CHECK_OFFSET(TurnToActor, mIsChangeable_d, 0x20);
        BOTW_CHECK_OFFSET(TurnToActor, mASName_d, 0x24);
        BOTW_CHECK_OFFSET(TurnToActor, mDemoASName_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(TurnToActor, 0x34);

} // namespace uking::action
