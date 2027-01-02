// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KorokGoalTimerRootAI : public ksys::act::ai::Ai {
  public:
    struct TimerSegment {
        be<f32> scale{};
        be<f32> fade{};
        be<f32> angle{};
        u8 xlink[0x10]{};
    };
    BOTW_CHECK_SIZE(TimerSegment, 0x1c);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mGoalCountLimit_m{};
    TimerSegment mSegments[10]{};
    u8 mFlag13C{};
    u8 mFlag13D{};
    u8 mFlag13E{};
    u8 mFlag13F{};
    u8 mFlag140{};
    u8 mFlag141{};
    u8 mFlag142{};
    u8 mPad143{};
    be<f32> mGoalTimer{};
    be<f32> mElapsed{};
    sead::Vector3f mActorPos{};
    be<u32> mState158{};
    sead::Vector3f mStartPos{};
    sead::Vector3f mGoalPos{};
    sead::Vector3f mKorokPos{};
    be<f32> mDist{};
    be<f32> mSpeed{};
    u8 mFlag188{};
    u8 mPad189[3]{};
    u8 mXLink18C[0x10]{};
    u8 mXLink19C[0x10]{};
    u8 mXLink1AC[0x10]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mGoalCountLimit_m, 0x20);
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mSegments, 0x24);
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mFlag13C, 0x13c);
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mGoalTimer, 0x144);
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mElapsed, 0x148);
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mActorPos, 0x14c);
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mState158, 0x158);
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mStartPos, 0x15c);
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mGoalPos, 0x168);
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mKorokPos, 0x174);
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mDist, 0x180);
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mSpeed, 0x184);
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mFlag188, 0x188);
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mXLink18C, 0x18c);
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mXLink19C, 0x19c);
        BOTW_CHECK_OFFSET(KorokGoalTimerRootAI, mXLink1AC, 0x1ac);
    }
};
BOTW_CHECK_SIZE(KorokGoalTimerRootAI, 0x1bc);

} // namespace uking::ai
