// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCTravel : public ksys::act::ai::Ai {
  public:
    static NPCTravel* construct(NPCTravel* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    void calc_();

    bool hasPreDeleteCb();

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<f32>> mWaitHorseReturnDist_s{};
    gptr<const be<f32>> mGiveUpWaitHorseTime_s{};
    gptr<void> mNpcActor{};
    BOTW_PAD(0x58, 0x144);
    u8 mTravelObj[0x614]{};
    be<u8> mIsTravelInit{};
    BOTW_PAD(0x7b1, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCTravel, mWaitHorseReturnDist_s, 0x4c);
        BOTW_CHECK_OFFSET(NPCTravel, mGiveUpWaitHorseTime_s, 0x50);
        BOTW_CHECK_OFFSET(NPCTravel, mNpcActor, 0x54);
        BOTW_CHECK_OFFSET(NPCTravel, mTravelObj, 0x19c);
        BOTW_CHECK_OFFSET(NPCTravel, mIsTravelInit, 0x7b0);
    }
};
BOTW_CHECK_SIZE(NPCTravel, 0x7b4);

} // namespace uking::ai
