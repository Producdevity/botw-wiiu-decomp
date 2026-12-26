// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossPhaseSecond.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct PoolNode {
    gptr<PoolNode> next;
    be<f32> weight;
    be<f32> score;
    be<u32> flags;
};
BOTW_CHECK_SIZE(PoolNode, 0x10);

struct PoolEntry {
    be<s32> id;
    be<f32> weight;
    be<f32> score;
    be<u32> flags;
};
BOTW_CHECK_SIZE(PoolEntry, 0x10);

struct ActorRefBuf {
    be<u8> flag0{};
    u8 pad1[3]{};
    gptr<void> ptr4{};
    be<u8> flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(ActorRefBuf, 0x0c);

} // namespace

PriestBossPhaseSecond* PriestBossPhaseSecond::construct(PriestBossPhaseSecond* self,
                                                        const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PriestBossPhaseSecond*>(kOperatorNew, 0x8b0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0283417cu, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x101424d8u);

    auto* base = reinterpret_cast<u8*>(self);
    for (u32 off = 0x50u; off <= 0xa4u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0xa8u) = static_cast<u32>(botw::global_at<be<u32>, 0x10142304u>());
    fieldAt<be<u32>>(self, 0xacu) = 0u;

    botw::abi::call<void>(0x02b4eb0cu, base + 0xd4u);
    botw::abi::call<void>(0x02b4d8c8u, base + 0x370u);

    for (u32 off = 0x4d0u; off <= 0x4e8u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    botw::abi::call<void>(0x02b4624cu, base + 0x4ecu);
    botw::abi::call<void>(0x02b46f74u, base + 0x6fcu);

    botw::abi::call<void>(0x0378dca0u, base + 0x874u);
    fieldAt<be<u32>>(self, 0x880u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x884u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x888u) = 0u;
    fieldAt<be<u32>>(self, 0x88cu) = 0u;
    fieldAt<u8>(self, 0x890u) = 0u;
    fieldAt<be<u32>>(self, 0x894u) = 0x101ad518u;

    fieldAt<be<u32>>(self, 0x898u) = 0u;
    botw::abi::call<void>(0x0378dca0u, base + 0x89cu);
    fieldAt<be<u32>>(self, 0x8a8u) = 0u;
    fieldAt<be<u32>>(self, 0x8acu) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void PriestBossPhaseSecond::destroy(PriestBossPhaseSecond* self, u32 flags) {
    if (!self)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x101424d8u);
#endif

    if (rawPtr(self->mPoolArray) != nullptr) {
        const s32 count = static_cast<s32>(self->mPoolCount);
        for (s32 i = 0; i < count; ++i) {
            auto* node = reinterpret_cast<PoolNode*>(rawPtr(rawPtr(self->mPoolArray)[i]));
            node->next = reinterpret_cast<PoolNode*>(rawPtr(self->mPoolFreeHead));
            self->mPoolFreeHead = node;
        }
        self->mPoolCount = 0;
        botw::abi::call<void>(0x0308e6d4u, rawPtr(self->mPoolBuf));
        self->mPoolArray = nullptr;
        self->mPoolBuf = nullptr;
        self->mPoolCapacity = 0;
        self->mPoolFreeHead = nullptr;
    }

    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x89cu);
    fieldAt<be<u32>>(self, 0x888u) = 0u;
    fieldAt<be<u32>>(self, 0x88cu) = 0u;
    fieldAt<be<u32>>(self, 0x884u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x880u) = 0xffffffffu;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x874u);

    botw::abi::call<void>(0x02b47010u, self->mSub6fc, 2u);
    botw::abi::call<void>(0x02b462c8u, self->mSub4ec, 2u);
    botw::abi::call<void>(0x02b4db88u, reinterpret_cast<u8*>(self) + 0x370u, 2u);
    botw::abi::call<void>(0x02b4ec78u, reinterpret_cast<u8*>(self) + 0xd4u, 2u);
    botw::abi::call<void>(0x02834298u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

bool PriestBossPhaseSecond::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x02834c04u, this, heap) == 0u)
        return false;

    auto* buf = botw::abi::call<PoolNode*>(0x0308e60cu, 80u, heap, 4u, 0x10142280u);
    if (buf != nullptr) {
        mPoolFreeHead = buf;
        for (u32 i = 0; i < 3u; ++i)
            buf[i].next = &buf[i + 1];
        buf[3].next = nullptr;
        mPoolBuf = buf;
        botw::abi::call<void>(0x0308ea24u, &mPoolCount, 4u, &buf[4]);
    }

    for (s32 id = 1; id < 5; ++id) {
        if (static_cast<s32>(mPoolCount) >= static_cast<s32>(mPoolCapacity))
            continue;
        auto* node = reinterpret_cast<PoolNode*>(rawPtr(mPoolFreeHead));
        if (node != nullptr)
            mPoolFreeHead = rawPtr(node->next);
        if (static_cast<s32>(mPoolCount) < static_cast<s32>(mPoolCapacity)) {
            rawPtr(mPoolArray)[static_cast<s32>(mPoolCount)] = node;
            mPoolCount = static_cast<s32>(mPoolCount) + 1;
        }
        if (node != nullptr) {
            auto* entry = reinterpret_cast<PoolEntry*>(node);
            entry->weight = 0.25f;
            entry->score = 0.0f;
            entry->id = id;
            entry->flags = 0u;
        }
    }

    void* sub1 = botw::abi::call<void*>(0x0282feb4u, this);
    botw::abi::call<void>(0x02b4cf14u, mSub4ec, sub1);
    void* sub2 = botw::abi::call<void*>(0x0282feb4u, this);
    botw::abi::call<void>(0x02b4cf14u, mSub6fc, sub2);
    return true;
}

void PriestBossPhaseSecond::loadParams_() {
    botw::abi::call<void>(0x028354c8u, this); // uking::ai::PriestBossPhase::loadParams_
    getStaticParam(&mModeChangeLife_s, "ModeChangeLife");
    getStaticParam(&mSimAtkMax_s, "SimAtkMax");
    getStaticParam(&mBowEquipMax_s, "BowEquipMax");
    getStaticParam(&mSyncAtkMax_s, "SyncAtkMax");
    getStaticParam(&mModeChangeBlockTime_s, "ModeChangeBlockTime");
    getStaticParam(&mRespawnSpan_s, "RespawnSpan");
    getStaticParam(&mRespawnBaseSpace_s, "RespawnBaseSpace");
    getStaticParam(&mRespawnBaseMoveTime_s, "RespawnBaseMoveTime");
    getStaticParam(&mRespawnBaseInterval_s, "RespawnBaseInterval");
    getStaticParam(&mCircleFormRange_s, "CircleFormRange");
    getStaticParam(&mCircleFormRushWait_s, "CircleFormRushWait");
    getStaticParam(&mCircleFormRushInterval_s, "CircleFormRushInterval");
    getStaticParam(&mCircleFormShootWait_s, "CircleFormShootWait");
    getStaticParam(&mCircleFormShootInterval_s, "CircleFormShootInterval");
    getStaticParam(&mLineFormDistFromPlayer_s, "LineFormDistFromPlayer");
    getStaticParam(&mLineFormSpace_s, "LineFormSpace");
    getStaticParam(&mLineFormRushWait_s, "LineFormRushWait");
    getStaticParam(&mLineFormRushInterval_s, "LineFormRushInterval");
    getStaticParam(&mLineFormFallWait_s, "LineFormFallWait");
    getStaticParam(&mLineFormFallInterval_s, "LineFormFallInterval");
    getMapUnitParam(&mPriestBossStartPhase_m, "PriestBossStartPhase");
}

void PriestBossPhaseSecond::leave_() {
    constexpr u32 kPriestBossPhaseLeave = 0x02835490u;
    constexpr u32 kGetClone = 0x0282ff38u;
    constexpr u32 kDeleteActor = 0x030e0bd0u;
    constexpr u32 kSetFormation = 0x028392e0u;
    constexpr u32 kGetMetaAIUnit = 0x0282feb4u;
    constexpr u32 kResetUnit = 0x02b48db4u;
    constexpr s32 kFirstClone = 2;
    constexpr s32 kCloneEnd = 11;
    constexpr u32 kFormation_None = 2;
    constexpr s32 kUnitFlags = 0x64;
    constexpr s32 kUnitField78 = 0x78;
    constexpr s32 kUnitField124 = 0x124;
    botw::abi::call<void>(kPriestBossPhaseLeave, this);
    for (s32 i = kFirstClone; i < kCloneEnd; ++i) {
        uking::actor::ActorAccess clone;
        if (botw::abi::call<u32>(kGetClone, this, i, clone.ptr()) != 0u)
            botw::abi::call<void>(kDeleteActor, clone.ptr(), 0);
    }
    botw::GuestLocal<be<u32>> formation(kFormation_None);
    botw::abi::call<void>(kSetFormation, this, formation.ptr());
    auto* unit = botw::abi::call<void*>(kGetMetaAIUnit, this);
    detail::writeField<u32>(unit, kUnitField124, 0);
    detail::writeField<u32>(unit, kUnitField78, 0);
    botw::abi::call<void>(kResetUnit, botw::abi::call<void*>(kGetMetaAIUnit, this));
    for (const u32 flag : {0x8u, 0x10000u}) {
        auto* flags =
            detail::fieldPtr<be<u32>>(botw::abi::call<void*>(kGetMetaAIUnit, this), kUnitFlags);
        *flags = *flags & ~flag;
    }
}

bool PriestBossPhaseSecond::handleMessage_(const ksys::Message* message) {
    constexpr u32 kReceiveDamageMessage = 0x02b4e794u;
    constexpr u32 kReceiveUnitMessage = 0x02b369bcu;
    constexpr u32 kGetMetaAIUnit = 0x0282feb4u;
    constexpr s32 kFormationUnitVtable = 0x150;
    constexpr s32 kFormationUnitHandleMessage = 0x4c;
    constexpr s32 kModeTimer = 0xac;
    constexpr s32 kDamageReceiver = 0x370;
    constexpr s32 kUnitReceiver = 0x874;
    constexpr s32 kRequest = 0x898;
    constexpr s32 kRequestFlags = 0x8ac;
    constexpr s32 kUnitFlags = 0x64;
    constexpr u32 kRequest_Join = 1;
    constexpr u32 kRequest_Leave = 2;
    constexpr u32 kRequestFlags_Waiting = 0x4;
    constexpr u32 kUnitFlags_Joined = 0x1;
    constexpr u32 kUnitFlags_Moving = 0x10000;
    auto* unit = detail::ptrOf(mFormationUnit);
    if (unit != nullptr && detail::vcallAt<u32>(unit, kFormationUnitVtable,
                                                kFormationUnitHandleMessage, message) != 0u) {
        return true;
    }
    if (botw::abi::call<u32>(kReceiveDamageMessage, detail::fieldPtr(this, kDamageReceiver),
                             message) != 0u) {
        return true;
    }
    if (botw::abi::call<u32>(kReceiveUnitMessage, detail::fieldPtr(this, kUnitReceiver), message) ==
        0u) {
        return false;
    }
    const auto is_joined = [this] {
        const auto* meta_unit = botw::abi::call<const void*>(kGetMetaAIUnit, this);
        return (detail::readField<u32>(meta_unit, kUnitFlags) & kUnitFlags_Joined) != 0u;
    };
    auto* flags = detail::fieldPtr<be<u32>>(this, kRequestFlags);
    if ((*flags & kRequestFlags_Waiting) == 0u)
        return true;
    if ((detail::readField<u32>(this, kRequest) == kRequest_Join && !is_joined()) ||
        (detail::readField<u32>(this, kRequest) == kRequest_Leave && is_joined())) {
        detail::writeField<u32>(this, kModeTimer, 0);
        *flags = *flags & ~kRequestFlags_Waiting;
        auto* unit_flags =
            detail::fieldPtr<be<u32>>(botw::abi::call<void*>(kGetMetaAIUnit, this), kUnitFlags);
        *unit_flags = *unit_flags & ~kUnitFlags_Moving;
    }
    return true;
}

BOTW_EXPORT(0x02838b54, &PriestBossPhaseSecond::construct);
BOTW_EXPORT(0x02838dd8, &PriestBossPhaseSecond::destroy);
BOTW_EXPORT(0x02839168, &PriestBossPhaseSecond::init_);
BOTW_EXPORT(0x0283a558, &PriestBossPhaseSecond::loadParams_);

BOTW_EXPORT(0x0283ab18, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0283a444, &PriestBossPhaseSecond::leave_);
BOTW_EXPORT(0x0283a834, &PriestBossPhaseSecond::handleMessage_);

} // namespace uking::ai
