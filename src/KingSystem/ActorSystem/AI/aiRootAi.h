// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "container/seadBuffer.h"
#include "math/seadVector.h"
#include "prim/seadBitFlag.h"

namespace ksys {
struct AIDef;
}

namespace ksys::act::ai {

class RootAi : public Ai {
  public:
    static constexpr u32 kNumCalcTimings = 3;
    static constexpr u32 kGetBehaviorList = 0x0315bea4u;
    static constexpr u32 kGetMapUnitParamString = 0x0315b818u;

    bool isDemoRootAIActive() const { return mChildIdx == 0; }
    bool isActorDeletedOrDeleting() const;

    const ParamPack& getMapUnitParams() const { return mMapUnitParams; }
    const ParamPack& getAiTreeParams() const { return mAiTreeParams; }
    u32 getI() const { return mI; }
    const sead::Buffer<gptr<Behavior>>& getBehaviors() const { return mBehaviors; }

    bool loadMapUnitParams(const AIDef& def, sead::Heap* heap);
    bool loadAITreeParams(const AIDef& def, sead::Heap* heap);

    bool getMapUnitParam(sead::SafeString* value, const sead::SafeString& key) const {
        return botw::abi::call<bool>(kGetMapUnitParamString, this, value, &key);
    }
    bool getMapUnitParam(gptr<const be<s32>>* value, const sead::SafeString& key) const;
    bool getMapUnitParam(gptr<const sead::Vector3f>* value, const sead::SafeString& key) const;
    bool getMapUnitParam(gptr<const be<bool>>* value, const sead::SafeString& key) const;

    bool getAITreeVariable(gptr<sead::SafeString>* value, const sead::SafeString& key) const;
    bool getAITreeVariable(gptr<be<s32>>* value, const sead::SafeString& key) const;
    bool getAITreeVariable(gptr<be<f32>>* value, const sead::SafeString& key) const;
    bool getAITreeVariable(gptr<sead::Vector3f>* value, const sead::SafeString& key) const;
    bool getAITreeVariable(gptr<be<bool>>* value, const sead::SafeString& key) const;
    bool getAITreeVariable(gptr<gptr<void>>* value, const sead::SafeString& key) const;
    bool getAITreeVariable(gptr<be<u32>>* value, const sead::SafeString& key) const;

    // Head of the list of active behaviors that share the "no stop" flag and calc timing.
    gptr<Behavior>* getBehaviorList(const Behavior* behavior) {
        return botw::abi::call<gptr<Behavior>*>(kGetBehaviorList, this, behavior);
    }
    void setBehavior(Behavior* behavior);
    void resetBehavior(Behavior* behavior);
    void calcBehaviorList(Behavior* first);

    void setExternalVelocity(const sead::Vector3f& velocity, const sead::Vector3f& vec, f32 value);

    BOTW_PAD(0x20, 0x3c);
    sead::Buffer<gptr<Behavior>> mBehaviors;
    BOTW_PAD(0x64, 0x28);
    gptr<Behavior> mBehaviorsByStopAndCalcTiming[2][kNumCalcTimings];
    gptr<Behavior> mPendingBehaviors;
    BOTW_PAD(0xa8, 0x04);
    be<u32> mI;
    BOTW_PAD(0xb0, 0x04);
    sead::Vector3f mExternalVelocity;
    sead::Vector3f _c0;
    be<f32> _cc;
    // Indexed by RootAiFlag.
    sead::BitFlag16 mFlags1;
    // Indexed by RootAiFlag2.
    sead::BitFlag16 mFlags2;
    ParamPack mMapUnitParams;
    ParamPack mAiTreeParams;
};
BOTW_CHECK_SIZE(RootAi, 0xdc);
BOTW_CHECK_OFFSET(RootAi, mBehaviors, 0x5c);
BOTW_CHECK_OFFSET(RootAi, mBehaviorsByStopAndCalcTiming, 0x8c);
BOTW_CHECK_OFFSET(RootAi, mPendingBehaviors, 0xa4);
BOTW_CHECK_OFFSET(RootAi, mI, 0xac);
BOTW_CHECK_OFFSET(RootAi, mExternalVelocity, 0xb4);
BOTW_CHECK_OFFSET(RootAi, mFlags1, 0xd0);
BOTW_CHECK_OFFSET(RootAi, mFlags2, 0xd2);
BOTW_CHECK_OFFSET(RootAi, mMapUnitParams, 0xd4);
BOTW_CHECK_OFFSET(RootAi, mAiTreeParams, 0xd8);

const char* getDefaultAiName(s32 root_idx);

} // namespace ksys::act::ai
