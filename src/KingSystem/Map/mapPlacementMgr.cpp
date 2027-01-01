// Names are inferred from how the members are used.
#include <limits>

#include "KingSystem/Map/mapObject.h"
#include "botw/abi.h"

namespace ksys::map {

/// The map that is loaded around the player.
struct PlacementMapView {
    BOTW_PAD(0x00, 0x70);
    gptr<void> mLoader;
    be<s32> mNumLoading;
    be<s32> mNumPending;
};
BOTW_CHECK_OFFSET(PlacementMapView, mNumLoading, 0x74);

struct FrameCounter {
    BOTW_PAD(0x00, 0x68);
    be<u32> mFrame;
};
BOTW_CHECK_OFFSET(FrameCounter, mFrame, 0x68);

class PlacementMgr {
  public:
    /// One pass of the placement thread. Loads the map around the player, unloads actors that are
    /// not needed anymore, and requests the ones that are missing.
    /// @param wait_for_actors  Repeat the last phase until no actors are missing.
    /// @param only_load_map  Wait until the map has been loaded, and do nothing else.
    void update(bool wait_for_actors, bool only_load_map);

    enum Flag : u32 {
        cFlag_Abort = 0x2,
        cFlag_Bit8 = 0x100,
        cFlag_Suspend = 0x10000,
        cFlag_ActorAdded = 0x400000,
        cFlag_OnlyHighPriority = 0x1000000,
        cFlag_UseOwnFrame = 0x8000000,
    };

    bool isInterrupted() const {
        return (mFlags & cFlag_Abort) != 0 || (mFlags & cFlag_Suspend) != 0;
    }

    void loadMap(bool wait, s64* interval);
    bool unloadActors();
    bool requestActors();
    bool updateRequests(bool repeat, s64 interval);

    void checkResources(ActorData* actor);
    void updateStuckActor(ActorData* actor);
    bool unloadActorIfUnused(ActorData* actor, u8 own_frame, u8 global_frame);

    ActorData* getActor(s32 index) const {
        return const_cast<ActorData*>(mActors->getActor(index));
    }

    BOTW_PAD(0x000, 0x18);
    be<u32> mUnloadState;
    be<u32> mLoadState;
    BOTW_PAD(0x020, 0xa0);
    be<f32> mPosX;
    be<f32> mPosY;
    be<f32> mPosZ;
    BOTW_PAD(0x0cc, 0x34);
    be<u32> mFrame;
    BOTW_PAD(0x104, 0x18);
    gptr<const PlacementActors> mActors;
    BOTW_PAD(0x120, 0x04);
    gptr<PlacementMapView> mMap;
    BOTW_PAD(0x128, 0x64);
    be<u32> mNumCreatedActors;
    be<u32> mNumWantedActors;
    BOTW_PAD(0x194, 0x3ac);
    be<s64> mLastCheckTime;
    BOTW_PAD(0x548, 0x14);
    be<u32> mFlags;
    BOTW_PAD(0x560, 0x10);
    be<u32> mPhase;
    BOTW_PAD(0x574, 0xc0);
    be<u32> mMapParam;
    BOTW_PAD(0x638, 0x04);
    gptr<const FrameCounter> mFrameCounter;
};

BOTW_CHECK_OFFSET(PlacementMgr, mPosX, 0xc0);
BOTW_CHECK_OFFSET(PlacementMgr, mFrame, 0x100);
BOTW_CHECK_OFFSET(PlacementMgr, mActors, 0x11c);
BOTW_CHECK_OFFSET(PlacementMgr, mMap, 0x124);
BOTW_CHECK_OFFSET(PlacementMgr, mNumCreatedActors, 0x18c);
BOTW_CHECK_OFFSET(PlacementMgr, mLastCheckTime, 0x540);
BOTW_CHECK_OFFSET(PlacementMgr, mFlags, 0x55c);
BOTW_CHECK_OFFSET(PlacementMgr, mPhase, 0x570);
BOTW_CHECK_OFFSET(PlacementMgr, mMapParam, 0x634);
BOTW_CHECK_OFFSET(PlacementMgr, mFrameCounter, 0x63c);

namespace {

constexpr u32 cFlag_ActorValid = 0x1;
constexpr u32 cFlag_ActorWantedMask = 0x2 | 0x4 | 0x20;
constexpr u32 cFlag_ActorRequested = 0x8;
constexpr u32 cFlag_ActorCreated = 0x10;
constexpr u32 cFlag_ActorResourceFailed = 0x40;
constexpr u32 cFlag_ActorBlocked = 0x80;

constexpr u32 cFlag_ActorIsPlaced = 0x4000;
constexpr u32 cFlag_ActorStuckOnce = 0x4000000;
constexpr u32 cFlag_ActorStuckTwice = 0x8000000;

constexpr u8 cInvalidFrame = 0xff;

/// Rounds towards zero. Values that do not fit are clamped, and NaN gives the smallest integer.
s32 toInt(f32 value) {
    constexpr f32 cLimit = 2147483648.0f;
    if (value >= cLimit)
        return std::numeric_limits<s32>::max();
    if (!(value >= -cLimit))
        return std::numeric_limits<s32>::min();
    return static_cast<s32>(value);
}

s64 getSystemTime() {
    constexpr u32 cOSGetSystemTimeAddr = 0x040050a8u;
    return botw::abi::call<s64>(cOSGetSystemTimeAddr);
}

s64 divide(s64 a, s64 b) {
    constexpr u32 cDivide64Addr = 0x04211df0u;
    return botw::abi::call<s64>(cDivide64Addr, a, b);
}

s64 getTicksPerSecond() {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<s64>>(0x1054ab18u);
#else
    return 1;
#endif
}

void sleep(s64 ticks) {
    constexpr u32 cThreadSleepAddr = 0x030bc01cu;
    botw::GuestLocal<be<s64>> span(ticks);
    botw::abi::call<void>(cThreadSleepAddr, span.ptr());
}

void yield() {
    constexpr u32 cThreadYieldAddr = 0x030bc028u;
    botw::abi::call<void>(cThreadYieldAddr);
}

/// Checks whether more than 5 seconds have passed.
bool isCheckDue(s64 last_time) {
    constexpr s64 cInterval = 5;
    const u64 elapsed = static_cast<u64>(getSystemTime()) - static_cast<u64>(last_time);
    return divide(static_cast<s64>(elapsed), getTicksPerSecond()) > cInterval;
}

s64 getPollInterval() {
    constexpr u64 cMilliseconds = 10;
    return divide(static_cast<s64>(static_cast<u64>(getTicksPerSecond()) * cMilliseconds), 1000);
}

} // namespace

void PlacementMgr::loadMap(bool wait, s64* interval) {
    constexpr u32 cSetCurrentTileAddr = 0x031329e8u;
    constexpr u32 cUpdateLoaderAddr = 0x0384c1d4u;
    constexpr u32 cSetPositionAddr = 0x03133ab0u;
    constexpr u32 cLoadTilesAddr = 0x03132c58u;
    constexpr s32 cTileSize = 1000;

    // The map extends from -5000 to 5000 and from -4000 to 4000.
    const s32 column = static_cast<s32>(static_cast<u32>(toInt(mPosX)) + 5000u) / cTileSize;
    const s32 row = static_cast<s32>(static_cast<u32>(toInt(mPosZ)) + 4000u) / cTileSize;
    const auto setPosition = [this] {
        botw::abi::call<void>(cSetPositionAddr, static_cast<PlacementMapView*>(mMap), toInt(mPosX),
                              toInt(mPosZ));
    };

    mPhase = 4;
    botw::abi::call<void>(cSetCurrentTileAddr, static_cast<PlacementMapView*>(mMap), column, row);
    botw::abi::call<void>(cUpdateLoaderAddr, static_cast<void*>(mMap->mLoader));
    setPosition();
    if (mMap->mNumLoading > 0)
        mLoadState = 1;

    *interval = getPollInterval();
    while (true) {
        botw::abi::call<void>(cLoadTilesAddr, static_cast<PlacementMapView*>(mMap), column, row,
                              static_cast<u32>(mMapParam), static_cast<f32>(mPosX),
                              static_cast<f32>(mPosZ));
        setPosition();
        if (!wait || (mMap->mNumLoading == 0 && mMap->mNumPending == 0))
            break;
        sleep(*interval);
    }
    if (mMap->mNumLoading == 0 && mLoadState == 1)
        mLoadState = 2;
}

void PlacementMgr::checkResources(ActorData* actor) {
    constexpr u32 cGetResourceAddr = 0x037ddb18u;
    constexpr u32 cIsResourceValidAddr = 0x037e093cu;
    if ((actor->mFlags0 & cFlag_ActorCreated) == 0 ||
        (actor->mFlags0 & cFlag_ActorResourceFailed) != 0)
        return;
    void* resource = botw::abi::call<void*>(cGetResourceAddr, &actor->mResourceHandle[0]);
    if (resource && botw::abi::call<u32>(cIsResourceValidAddr, resource) == 0)
        actor->mFlags0 |= cFlag_ActorResourceFailed;
}

/// Returns false if it is too early to decide.
bool PlacementMgr::unloadActorIfUnused(ActorData* actor, u8 own_frame, u8 global_frame) {
    constexpr u32 cIsResourceReadyAddr = 0x0382b384u;
    constexpr u32 cCanKeepActorsAddr = 0x0341aac0u;
    constexpr u32 cUnloadActorAddr = 0x037c2fd4u;
    constexpr u32 cMinDelay = 3;

    const bool use_own_frame = actor->mActor == 0 || (mFlags & cFlag_UseOwnFrame) != 0;
    const u8 frame = use_own_frame ? own_frame : global_frame;
    if (actor->mLastFrame == frame)
        return false;
    actor->mLastFrame = frame;

    bool is_loading = false;
    bool is_referenced = false;
    if (actor->mResources) {
        const auto read = [actor](u32 offset) {
            const u8* resources = actor->mResources;
            return static_cast<u32>(*reinterpret_cast<const be<u32>*>(resources + offset));
        };
        const u32 resource = read(0x08);
        if (resource != 0) {
            is_loading = actor->mCheckResources != 0 &&
                         botw::abi::call<u32>(cIsResourceReadyAddr, resource) == 0;
            is_referenced = static_cast<s32>(read(0x48)) > 0;
        }
    }

    const u32 delay = actor->mUnloadDelay;
    actor->mUnloadDelay = static_cast<u8>(delay + 1);
    if (delay <= cMinDelay || is_loading)
        return false;
    if (is_referenced)
        return botw::abi::call<u32>(cCanKeepActorsAddr) != 0;

    botw::abi::call<void>(cUnloadActorAddr, this, actor, 0u);
    actor->mUnloadDelay = 0;
    actor->mLastFrame = cInvalidFrame;
    return true;
}

/// Returns false if the thread has been interrupted.
bool PlacementMgr::unloadActors() {
    constexpr u32 cFrameMask = 0x7f;
    const u8 global_frame = mFrameCounter->mFrame & cFrameMask;
    const u8 own_frame = mFrame & cFrameMask;
    mPhase = 5;

    u32 num_wanted = 0;
    u32 num_created = 0;
    bool is_done = true;
    for (s32 i = 0; i < mActors->mNumActors; ++i) {
        if (isInterrupted())
            return false;
        ActorData* actor = getActor(i);
        if ((actor->mFlags0 & cFlag_ActorValid) == 0)
            continue;
        checkResources(actor);
        if ((actor->mFlags4 & cFlag_ActorIsPlaced) == 0)
            continue;

        const bool is_wanted = (actor->mFlags0 & cFlag_ActorWantedMask) != 0;
        const bool is_created = (actor->mFlags0 & cFlag_ActorCreated) != 0;
        if (is_wanted && (actor->mFlags0 & cFlag_ActorBlocked) == 0) {
            ++num_wanted;
            if (is_created)
                ++num_created;
        }
        if (is_created && !is_wanted) {
            if (!unloadActorIfUnused(actor, own_frame, global_frame))
                is_done = false;
        } else {
            actor->mUnloadDelay = 0;
            actor->mLastFrame = cInvalidFrame;
        }
        yield();
    }

    const u32 state = mUnloadState;
    mNumWantedActors = num_wanted;
    mNumCreatedActors = num_created;
    if (state == 4 && is_done)
        mUnloadState = 5;
    return true;
}

/// Actors that stay blocked for three checks in a row are unblocked.
void PlacementMgr::updateStuckActor(ActorData* actor) {
    if ((actor->mFlags0 & cFlag_ActorBlocked) == 0)
        return;
    if ((actor->mFlags4 & cFlag_ActorStuckOnce) == 0) {
        actor->mFlags4 |= cFlag_ActorStuckOnce;
    } else if ((actor->mFlags4 & cFlag_ActorStuckTwice) == 0) {
        actor->mFlags4 |= cFlag_ActorStuckTwice;
    } else {
        actor->mFlags0 &= ~cFlag_ActorBlocked;
        // The original clears this flag twice, and leaves the other one set.
        actor->mFlags4 &= ~cFlag_ActorStuckOnce;
    }
}

/// Requests missing actors, starting with the most important ones.
bool PlacementMgr::requestActors() {
    constexpr u32 cRequestActorAddr = 0x037c418cu;
    constexpr s32 cNumPriorities = 3;
    constexpr u32 cDisableStuckCheck = 0x80;

#if BOTW_GUEST_LAYOUT
    const u32 system_flags = *botw::guest_to_host<be<u16>>(0x10580378u);
#else
    const u32 system_flags = 0;
#endif
    bool check_stuck = false;
    if ((system_flags & cDisableStuckCheck) == 0 && isCheckDue(mLastCheckTime)) {
        mLastCheckTime = getSystemTime();
        check_stuck = true;
    }

    mPhase = 6;
    for (s32 priority = 0; priority < cNumPriorities; ++priority) {
        for (s32 i = 0; i < mActors->mNumActors; ++i) {
            if (isInterrupted())
                return false;
            ActorData* actor = getActor(i);
            if ((actor->mFlags0 & cFlag_ActorValid) == 0 ||
                (actor->mFlags4 & cFlag_ActorIsPlaced) == 0 ||
                (actor->mFlags0 & cFlag_ActorRequested) != 0)
                continue;
            if (check_stuck)
                updateStuckActor(actor);
            if (actor->getCreationState() != priority)
                continue;
            actor->mUnloadDelay = 0;
            actor->mLastFrame = cInvalidFrame;
            botw::abi::call<void>(cRequestActorAddr, this, actor);
            yield();
        }
        if ((mFlags & cFlag_OnlyHighPriority) != 0)
            break;
    }
    return true;
}

/// Waits for the actors that have been requested.
bool PlacementMgr::updateRequests(bool repeat, s64 interval) {
    constexpr u32 cUpdateRequestAddr = 0x037c3ec0u;

    mPhase = 7;
    s64 check_time = getSystemTime();
    while (true) {
        bool check_stuck = false;
        if (isCheckDue(check_time)) {
            check_time = getSystemTime();
            check_stuck = true;
        }

        bool is_any_missing = false;
        bool is_high_priority_missing = false;
        for (s32 i = 0; i < mActors->mNumActors; ++i) {
            if (isInterrupted())
                return false;
            ActorData* actor = getActor(i);
            if ((actor->mFlags0 & cFlag_ActorRequested) == 0)
                continue;
            const u32 bit8 = (mFlags & cFlag_Bit8) != 0 ? 1 : 0;
            if (botw::abi::call<u32>(cUpdateRequestAddr, this, actor, static_cast<u32>(check_stuck),
                                     bit8) != 0) {
                ++mNumCreatedActors;
                mFlags |= cFlag_ActorAdded;
            } else {
                if (actor->getCreationState() == 0)
                    is_high_priority_missing = true;
                is_any_missing = true;
            }
            yield();
        }

        if (!is_high_priority_missing)
            mFlags &= ~cFlag_OnlyHighPriority;
        if (!is_any_missing && mLoadState == 4)
            mLoadState = 0;
        if (!repeat || !is_any_missing)
            return true;
        sleep(interval);
    }
}

void PlacementMgr::update(bool wait_for_actors, bool only_load_map) {
    s64 interval = 0;
    loadMap(only_load_map, &interval);
    if (only_load_map)
        return;
    if (unloadActors() && requestActors() && updateRequests(wait_for_actors, interval))
        mPhase = 0;
}

BOTW_EXPORT(0x037c8758, &PlacementMgr::update);

} // namespace ksys::map
