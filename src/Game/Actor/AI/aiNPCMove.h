// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCMove : public ksys::act::ai::Ai {
  public:
    static NPCMove* construct(NPCMove* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& msg);

  protected:
    void copyScheduleConfig_(const void* schedule);
    void resetScheduleTimers_();
    void initScheduleStrings_(const void* schedule);
    bool checkRainAnchor_(const void* schedule);
    void enterSleeping_(const void* schedule);
    void enterAwake_(const void* schedule);

    void resetMoveAnimIfNeeded_();
    void updateRainTransition_();
    void changeToDecelOrMove_(f32 dist);
    void handleApproachTarget_();
    void handleMoving_();
    void handleDecelerating_();
    void handleWaitAtDestination_(const void* schedule);
    void handleOpenDoor_();
    void handleArrived_();
    void handleWakeFromBed_();
    void handleStandUp_(const void* schedule);
    void handleGetUp_();
    void handleRainMove_(const void* schedule);

    gptr<const be<f32>> mTerritoryRange_s{};
    sead::SafeString mDestination_s{};
    sead::SafeString mMoveEndASName_s{};
    u8 mHasRainAnchor{};
    u8 mFlag35{};
    u8 mFlag36{};
    u8 mFlag37{};
    u8 mFlag38{};
    u8 mFlag39{};
    u8 mFlag3A{};
    be<u8> mIsSpecialNpc{};
    be<f32> mFloat3C{};
    be<f32> mFloat40{};
    be<f32> mFloat44{};
    be<f32> mFloat48{};
    be<f32> mFloat4C{};
    be<f32> mFloat50{};
    be<f32> mFloat54{};
    sead::SafeString mScheduleStringsA[6]{};
    be<u32> mScheduleWords[14]{};
    sead::SafeString mScheduleStringsB[17]{};
    sead::SafeString mActiveStr148{};
    sead::SafeString mActiveStr150{};
    sead::SafeString mActiveStr158{};
    sead::SafeString mActiveStr160{};
    sead::SafeString mActiveStr168{};
    BOTW_PAD(0x170, 0x0c);
    u8 mState17C[0x0c]{};
    u8 mState188[0x0c]{};
    gptr<void> mNpc{};
    BOTW_PAD(0x198, 0x58);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCMove, mTerritoryRange_s, 0x20);
        BOTW_CHECK_OFFSET(NPCMove, mDestination_s, 0x24);
        BOTW_CHECK_OFFSET(NPCMove, mMoveEndASName_s, 0x2c);
        BOTW_CHECK_OFFSET(NPCMove, mHasRainAnchor, 0x34);
        BOTW_CHECK_OFFSET(NPCMove, mFlag35, 0x35);
        BOTW_CHECK_OFFSET(NPCMove, mFlag36, 0x36);
        BOTW_CHECK_OFFSET(NPCMove, mFlag37, 0x37);
        BOTW_CHECK_OFFSET(NPCMove, mFlag38, 0x38);
        BOTW_CHECK_OFFSET(NPCMove, mFlag39, 0x39);
        BOTW_CHECK_OFFSET(NPCMove, mFlag3A, 0x3a);
        BOTW_CHECK_OFFSET(NPCMove, mIsSpecialNpc, 0x3b);
        BOTW_CHECK_OFFSET(NPCMove, mFloat3C, 0x3c);
        BOTW_CHECK_OFFSET(NPCMove, mFloat40, 0x40);
        BOTW_CHECK_OFFSET(NPCMove, mFloat4C, 0x4c);
        BOTW_CHECK_OFFSET(NPCMove, mScheduleStringsA, 0x58);
        BOTW_CHECK_OFFSET(NPCMove, mScheduleWords, 0x88);
        BOTW_CHECK_OFFSET(NPCMove, mScheduleStringsB, 0xc0);
        BOTW_CHECK_OFFSET(NPCMove, mActiveStr148, 0x148);
        BOTW_CHECK_OFFSET(NPCMove, mActiveStr158, 0x158);
        BOTW_CHECK_OFFSET(NPCMove, mState17C, 0x17c);
        BOTW_CHECK_OFFSET(NPCMove, mState188, 0x188);
        BOTW_CHECK_OFFSET(NPCMove, mNpc, 0x194);
    }
};
BOTW_CHECK_SIZE(NPCMove, 0x1f0);

} // namespace uking::ai
