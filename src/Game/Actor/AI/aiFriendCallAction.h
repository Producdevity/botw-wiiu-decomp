// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class FriendCallAction : public ksys::act::ai::Ai {
  public:
    static FriendCallAction* construct(FriendCallAction* self, const InitArg* arg);
    bool handleAck_(const ksys::MessageAck& ack);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mNearDistH_s{};
    gptr<const be<f32>> mNearDistVMax_s{};
    gptr<const be<f32>> mNearDistVMin_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    BOTW_PAD(0x34, 0x58);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FriendCallAction, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(FriendCallAction, mNearDistH_s, 0x24);
        BOTW_CHECK_OFFSET(FriendCallAction, mNearDistVMax_s, 0x28);
        BOTW_CHECK_OFFSET(FriendCallAction, mNearDistVMin_s, 0x2c);
        BOTW_CHECK_OFFSET(FriendCallAction, mTargetActor_d, 0x30);
    }
};
BOTW_CHECK_SIZE(FriendCallAction, 0x8c);

} // namespace uking::ai
