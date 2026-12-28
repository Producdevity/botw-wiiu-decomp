// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

class KokkoRoot : public ksys::act::ai::Ai {
  public:
    static KokkoRoot* construct(KokkoRoot* self, const InitArg* arg);
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x12c]{};
    gptr<const be<s32>> mStartSpecialAttackCount_s{};
    sead::SafeString mAvoidCountActorName_s{};
    be<u32> mAttackedCount{};
    uking::actor::ProcLink mAttackerLink{};
    be<f32> mAttackedTimer{};
    be<f32> mAttackedTimerStep{};
    be<f32> mField170{};
    sead::Vector3f mHomePos{};
    u8 mPad180[0x8]{};
    sead::FixedSafeString<64> mAvoidActorName{};
    u8 mField1d4{};
    u8 mPad1d5[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KokkoRoot, mStartSpecialAttackCount_s, 0x14c);
        BOTW_CHECK_OFFSET(KokkoRoot, mAvoidCountActorName_s, 0x150);
        BOTW_CHECK_OFFSET(KokkoRoot, mAttackedCount, 0x158);
        BOTW_CHECK_OFFSET(KokkoRoot, mAttackerLink, 0x15c);
        BOTW_CHECK_OFFSET(KokkoRoot, mAttackedTimer, 0x168);
        BOTW_CHECK_OFFSET(KokkoRoot, mAttackedTimerStep, 0x16c);
        BOTW_CHECK_OFFSET(KokkoRoot, mField170, 0x170);
        BOTW_CHECK_OFFSET(KokkoRoot, mHomePos, 0x174);
        BOTW_CHECK_OFFSET(KokkoRoot, mAvoidActorName, 0x188);
        BOTW_CHECK_OFFSET(KokkoRoot, mField1d4, 0x1d4);
    }
};
BOTW_CHECK_SIZE(KokkoRoot, 0x1d8);

} // namespace uking::ai
