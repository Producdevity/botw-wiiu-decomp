// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys::map {

struct MubinIter {
    static constexpr u32 kTryGetParamFloatByKey = 0x03420d1cu;
    static constexpr u32 kTryGetParamBoolByKey = 0x03420e1cu;
    static constexpr u32 kTryGetParamStringByKey = 0x03420f1cu;
    static constexpr u32 kTryGetParamUIntByKey = 0x03420c1cu;

    gptr<const u8> mData;
    gptr<const u8> mRootNode;
};
BOTW_CHECK_SIZE(MubinIter, 0x08);

/// Per-actor data that is shared by all placement objects with the same actor.
struct ActorData {
    /// Returns the priority with which the actor must be created, or -1.
    s32 getCreationState() const;

    be<u32> mFlags0;
    be<u32> mFlags4;
    BOTW_PAD(0x08, 0x01);
    u8 mUnloadDelay;
    u8 mLastFrame;
    BOTW_PAD(0x0b, 0x01);
    be<u32> mActor;
    BOTW_PAD(0x10, 0x3c);
    u8 mResourceHandle[0x44];
    gptr<const u8> mResources;
    be<u32> mCheckResources;
    BOTW_PAD(0x98, 0x40);
    sead::SafeString mName;
    BOTW_PAD(0xe0, 0x44);
};
BOTW_CHECK_SIZE(ActorData, 0x124);
BOTW_CHECK_OFFSET(ActorData, mResourceHandle, 0x4c);
BOTW_CHECK_OFFSET(ActorData, mResources, 0x90);
BOTW_CHECK_OFFSET(ActorData, mName, 0xd8);

class PlacementActors {
  public:
    static constexpr u32 cNumActors = 6000;

    /// Returns the first actor for invalid indices.
    const ActorData* getActor(u32 index) const { return &mActors[index < cNumActors ? index : 0]; }
    /// Each bit of an actor's leading words is a flag.
    bool isFlagOn(u32 actor_index, s32 flag) const;

    BOTW_PAD(0x00, 0x2d0);
    ActorData mActors[cNumActors];
    BOTW_PAD(0x1abe90, 0x29054);
    be<s32> mNumActors;
};
BOTW_CHECK_OFFSET(PlacementActors, mActors, 0x2d0);
BOTW_CHECK_OFFSET(PlacementActors, mNumActors, 0x1d4ee4);

struct ObjectLinks;

class Object {
  public:
    f32 getTraverseDist(const be<u32>* actor_flags, bool double_extra, u32 unused,
                        bool skip_extra) const;

    bool isActorFlagOn(const PlacementActors* actors, s32 flag) const;
    bool isActorFlagOn(s32 flag) const;
    /// Like isActorFlagOn, but false for all flags except 17, 18 and 19.
    bool isRevivalActorFlagOn(s32 flag) const;
    u8 getRevivalFlag() const;
    u8 isRevivalFlagSet(s32 flag) const;
    /// Whether the object must not be created at the moment.
    bool isCreationBlocked(bool check_actor_flag) const;
    bool isBlockedByLinks() const;
    bool hasSkipFlag() const;
    /// Whether the actor of the object cannot be created at the moment.
    bool isActorBlocked(bool ignore_conditions) const;

    bool isBlockedByGlobalFlagA() const;
    /// Bits 6 and 7 of mFlags6 select which value of the flag blocks the object.
    bool isBlockedByGlobalFlagB() const;
    bool isBlockedByGlobalFlagBOn() const;
    u8 isOutsideArea() const;

    const char* getActorName() const;
    const char* getUnitConfigName() const;

    be<u32> mFlags0;
    be<u16> mActorIndex;
    be<u16> mFlags6;
    BOTW_PAD(0x08, 0x14);
    MubinIter mMubinIter;
    be<u32> mActor;
    gptr<const ObjectLinks> mLinks;
    be<u32> mRevivalFlagHandle;
    BOTW_PAD(0x30, 0x08);
    be<u32> mTranslate[3];
    be<f32> mTraverseDist;
};
BOTW_CHECK_OFFSET(Object, mFlags6, 0x06);
BOTW_CHECK_OFFSET(Object, mMubinIter, 0x1c);
BOTW_CHECK_OFFSET(Object, mLinks, 0x28);
BOTW_CHECK_OFFSET(Object, mRevivalFlagHandle, 0x2c);
BOTW_CHECK_OFFSET(Object, mTranslate, 0x38);
BOTW_CHECK_OFFSET(Object, mTraverseDist, 0x44);

} // namespace ksys::map
