// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <array>

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "math/seadVector.h"

namespace uking::ai {

class WolfLinkNormalRoot : public ksys::act::ai::Ai {
  public:
    struct LinkSlot {
        BOTW_PAD(0x00, 0x0c);
        std::array<be<u32>, 4> mSender{};
        u8 mHasMessage{};
        BOTW_PAD(0x1d, 0x03);
        gptr<const void> mVtable{};
    };
    BOTW_CHECK_SIZE(LinkSlot, 0x24);
    BOTW_CHECK_OFFSET(LinkSlot, mSender, 0x0c);
    BOTW_CHECK_OFFSET(LinkSlot, mHasMessage, 0x1c);
    BOTW_CHECK_OFFSET(LinkSlot, mVtable, 0x20);

    static WolfLinkNormalRoot* construct(WolfLinkNormalRoot* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    bool handleMessage_(const ksys::Message& message);
    void loadParams_();

  protected:
    gptr<const be<f32>> mShiekSensorLeadDistance_s{};
    gptr<const be<f32>> mShiekSensorGoalTolerance_s{};
    gptr<const be<f32>> mShiekSensorTargetFowardOffset_s{};
    gptr<const be<f32>> mBattleAggressionRange_s{};
    gptr<const be<f32>> mHowlAtEnemyRange_s{};
    gptr<const be<f32>> mUtilityWantsToHunt_s{};
    gptr<const be<f32>> mWarpToPlayerDistance_s{};
    gptr<ksys::act::Actor> mWolfActor{};
    gptr<void> mWolfParamObj{};
    gptr<void> mAwareness{};
    LinkSlot mSlot0{};
    be<u32> mField6c{};
    u8 mField70{};
    BOTW_PAD(0x71, 0x03);
    LinkSlot mSlot1{};
    be<u32> mField98{};
    u8 mField9c{};
    BOTW_PAD(0x9d, 0x03);
    LinkSlot mSlot2{};
    be<u32> mFieldc4{};
    LinkSlot mSlot3{};
    BOTW_PAD(0xec, 0x18);
    sead::Vector3f mWolfPos{};
    sead::Vector3f mTargetPos{};
    be<u32> mState{};
    BOTW_PAD(0x120, 0x0c);
    u8 mField12c{};
    u8 mField12d{};
    BOTW_PAD(0x12e, 0x12);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mShiekSensorLeadDistance_s, 0x20);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mShiekSensorGoalTolerance_s, 0x24);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mShiekSensorTargetFowardOffset_s, 0x28);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mBattleAggressionRange_s, 0x2c);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mHowlAtEnemyRange_s, 0x30);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mUtilityWantsToHunt_s, 0x34);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mWarpToPlayerDistance_s, 0x38);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mWolfActor, 0x3c);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mWolfParamObj, 0x40);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mAwareness, 0x44);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mSlot0, 0x48);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mSlot1, 0x74);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mSlot2, 0xa0);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mSlot3, 0xc8);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mWolfPos, 0x104);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mTargetPos, 0x110);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mState, 0x11c);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mField12c, 0x12c);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mField12d, 0x12d);
    }
};
BOTW_CHECK_SIZE(WolfLinkNormalRoot, 0x140);

} // namespace uking::ai
