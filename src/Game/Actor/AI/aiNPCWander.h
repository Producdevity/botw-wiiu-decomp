// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCWander : public ksys::act::ai::Ai {
  public:
    static NPCWander* construct(NPCWander* self, const InitArg* arg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<f32>> mRainWaitTime_s{};
    gptr<const be<f32>> mGoalDistance_s{};
    gptr<const be<f32>> mRailUpdateDistRate_s{};
    sead::SafeString mRainDestination_s{};
    sead::SafeString mNormalASKeyName_s{};
    sead::SafeString mRainASKeyName_s{};
    sead::SafeString mRailUniqueName_s{};
    gptr<be<bool>> mIsPathRest_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCWander, mRainWaitTime_s, 0x4c);
        BOTW_CHECK_OFFSET(NPCWander, mGoalDistance_s, 0x50);
        BOTW_CHECK_OFFSET(NPCWander, mRailUpdateDistRate_s, 0x54);
        BOTW_CHECK_OFFSET(NPCWander, mRainDestination_s, 0x58);
        BOTW_CHECK_OFFSET(NPCWander, mNormalASKeyName_s, 0x60);
        BOTW_CHECK_OFFSET(NPCWander, mRainASKeyName_s, 0x68);
        BOTW_CHECK_OFFSET(NPCWander, mRailUniqueName_s, 0x70);
        BOTW_CHECK_OFFSET(NPCWander, mIsPathRest_d, 0x78);
    }
};
BOTW_CHECK_SIZE(NPCWander, 0x7c);

} // namespace uking::ai
