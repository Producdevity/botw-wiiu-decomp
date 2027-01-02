// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "prim/seadBitFlag.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys {
class OcclusionQueryCylinder;
} // namespace ksys

namespace ksys::act {

class Actor;

// Decides how often and from which distance an actor is updated.
class LodState {
  public:
    enum class ActorType : u32 {
        Enemy = 0,
        GiantOrGuardian = 1,
        NPC = 2,
        Animal = 3,
        Insect = 4,
        Fish = 5,
        Weapon = 6,
        Horse = 7,
        Other = 8,
        Invalid = 9,
    };

    // Allocates the object if `self` is null.
    static LodState* construct(LodState* self, sead::Heap* heap, const sead::BitFlag32& flags,
                               Actor* actor, s32 disable_calc_skip_frame, f32 x);

  protected:
    // How often an actor is checked, and the distance from which that applies.
    struct Interval {
        u32 frames;
        f32 distance;
    };

    void init(sead::Heap* heap, u32 flags, Actor* actor, s32 disable_calc_skip_frame, f32 x);
    void initFlags();
    void createOcclusionQueryCylinder(sead::Heap* heap);
    ActorType determineActorType() const;
    void applyDefaultInterval(const Actor& actor, bool is_air_octa_platform, Interval* interval);
    static void applyFinalTrialInterval(const Actor& actor, Interval* interval);
    static void applyOneHitChallengeInterval(const Actor& actor, Interval* interval);

    gptr<const void> mVtable;
    BOTW_PAD(0x04, 0x04);
    sead::BitFlag64 mFlags8;
    sead::BitFlag32 mFlags10;
    sead::BitFlag32 mFlags14;
    sead::BitFlag32 mFlags18;
    be<u32> _1c;
    be<ActorType> mActorType;
    u8 _24;
    u8 _25;
    sead::BitFlag16 mFlags26;
    be<f32> _28;
    gptr<Actor> mActor;
    gptr<OcclusionQueryCylinder> mOcclusionQueryCylinder;
    be<f32> _34;
    be<f32> _38;
    be<f32> _3c;
    be<f32> mDistanceScale;
    be<f32> _44;
    be<f32> mDispDistance;
    be<f32> _4c;
    be<s32> mDisableCalcSkipFrame;
    be<u32> _54;
    be<s32> _58;
    be<f32> _5c;
    be<f32> mCheckDistanceSq;
    be<u32> mCheckInterval;
    be<f32> _68;
    be<f32> _6c;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LodState, mFlags8, 0x08);
        BOTW_CHECK_OFFSET(LodState, mFlags14, 0x14);
        BOTW_CHECK_OFFSET(LodState, mActorType, 0x20);
        BOTW_CHECK_OFFSET(LodState, mFlags26, 0x26);
        BOTW_CHECK_OFFSET(LodState, mActor, 0x2c);
        BOTW_CHECK_OFFSET(LodState, mOcclusionQueryCylinder, 0x30);
        BOTW_CHECK_OFFSET(LodState, mDistanceScale, 0x40);
        BOTW_CHECK_OFFSET(LodState, mDispDistance, 0x48);
        BOTW_CHECK_OFFSET(LodState, mDisableCalcSkipFrame, 0x50);
        BOTW_CHECK_OFFSET(LodState, _58, 0x58);
        BOTW_CHECK_OFFSET(LodState, mCheckDistanceSq, 0x60);
        BOTW_CHECK_OFFSET(LodState, mCheckInterval, 0x64);
        BOTW_CHECK_OFFSET(LodState, _6c, 0x6c);
    }
};
BOTW_CHECK_SIZE(LodState, 0x70);

} // namespace ksys::act
