// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCHorseRide : public ksys::act::ai::Ai {
  public:
    static NPCHorseRide* construct(NPCHorseRide* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message* message);
    void onPreDelete();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool hasPreDeleteCb();

  protected:
    u8 mStatePad[0x74]{};
    gptr<const be<s32>> mGearLevel_s{};
    gptr<const be<s32>> mGearResetPathNum_s{};
    gptr<const be<f32>> mPlayerNearDistance_s{};
    u8 mPad_1[0x144]{};
    gptr<void> mEventBindUnit_a{};
    BOTW_PAD(0x1e8, 0x8);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCHorseRide, mGearLevel_s, 0x94);
        BOTW_CHECK_OFFSET(NPCHorseRide, mGearResetPathNum_s, 0x98);
        BOTW_CHECK_OFFSET(NPCHorseRide, mPlayerNearDistance_s, 0x9c);
        BOTW_CHECK_OFFSET(NPCHorseRide, mEventBindUnit_a, 0x1e4);
    }
};
BOTW_CHECK_SIZE(NPCHorseRide, 0x1f0);

} // namespace uking::ai
