// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossPhaseSecond.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiPriestBossPhase.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/actorHelpers.h"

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

struct RespawnSetupArg {
    gptr<void> meta_unit{};
    be<u32> val4{};
    be<u32> val8{};
    be<u32> valc{};
    u8 flag10{};
    u8 pad11[3]{};
};
BOTW_CHECK_SIZE(RespawnSetupArg, 0x14);

struct DamageSetupArg {
    gptr<void> meta_unit{};
    be<u32> span{};
    be<u16> val8{};
    u8 flag_a{};
    u8 pad_b{};
};
BOTW_CHECK_SIZE(DamageSetupArg, 0x0c);

void clearMetaFlags100And200(void* meta_unit) {
    u32 flags = detail::readField<u32>(meta_unit, 0x64) & ~0x100u;
    if ((flags & 0x200u) != 0u)
        flags &= ~0x200u;
    detail::writeField<u32>(meta_unit, 0x64, flags);
}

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

void PriestBossPhaseSecond::enter_(ksys::act::ai::InlineParamPack* params) {
    reinterpret_cast<PriestBossPhase*>(this)->enter_(params);

    void* meta_unit = botw::abi::call<void*>(0x0282feb4u, this);
    detail::writeField<u32>(meta_unit, 0x30,
                            detail::readField<u32>(rawPtr(mRespawnBaseSpace_s), 0));
    detail::writeField<u32>(meta_unit, 0x34,
                            detail::readField<u32>(rawPtr(mRespawnBaseMoveTime_s), 0));
    detail::writeField<u32>(meta_unit, 0x38,
                            detail::readField<u32>(rawPtr(mRespawnBaseInterval_s), 0));

    for (u32 i = 0; i < 9u; ++i)
        detail::writeField<u32>(this, 0xb0 + static_cast<s32>(i * 4u), 0u);

    botw::GuestLocal<RespawnSetupArg> respawn_arg;
    respawn_arg->meta_unit = botw::abi::call<void*>(0x0282feb4u, this);
    respawn_arg->val4 = detail::readGlobal<u32>(0x10142314u);
    respawn_arg->val8 = detail::readGlobal<u32>(0x10142318u);
    respawn_arg->valc = detail::readGlobal<u32>(0x1014231cu);
    respawn_arg->flag10 = 0u;
    botw::abi::call<void>(0x02b4ec8cu, detail::fieldPtr(this, 0xd4), respawn_arg.ptr());

    for (s32 i = 0; i < 9; ++i)
        botw::abi::call<void>(0x02b4edf8u, detail::fieldPtr(this, 0xd4), i + 2);

    botw::GuestLocal<DamageSetupArg> dmg_arg;
    dmg_arg->meta_unit = botw::abi::call<void*>(0x0282feb4u, this);
    dmg_arg->span = detail::readField<u32>(rawPtr(mRespawnSpan_s), 0);
    dmg_arg->val8 = 1u;

    botw::GuestLocal<gptr<const be<s32>>> param_out;
    botw::GuestLocal<sead::SafeString> key(detail::globalPtr<const char>(0x10142324u));
    u8 flag_a = 1u;
    if (botw::abi::call<u32>(kGetMapUnitParamInt, this, param_out.ptr(), key.ptr()) != 0u)
        flag_a = static_cast<s32>(**param_out) != 0 ? 1u : 0u;
    dmg_arg->flag_a = flag_a;
    botw::abi::call<void>(0x02b4e528u, detail::fieldPtr(this, 0x370), dmg_arg.ptr());

    detail::writeField<u32>(this, 0x640, detail::readField<u32>(rawPtr(mCircleFormRange_s), 0));
    detail::writeField<u32>(this, 0x854,
                            detail::readField<u32>(rawPtr(mLineFormDistFromPlayer_s), 0));
    detail::writeField<u32>(this, 0x850, detail::readField<u32>(rawPtr(mLineFormSpace_s), 0));

    {
        uking::actor::ActorAccess clone;
        if (botw::abi::call<u32>(0x0282ff38u, this, 2, clone.ptr()) != 0u) {
            if (botw::abi::call<u32>(0x030e0f04u, clone.ptr()) != 0u) {
                botw::GuestLocal<LocalStorage<12>> pos_out;
                botw::abi::call<void>(0x02b4631cu, detail::fieldPtr(this, 0x4ec), pos_out.ptr(), 2);
                void* sub_a = botw::abi::call<void*>(0x030e3a9cu, clone.ptr());
                botw::GuestLocal<uking::actor::Mtx34> mtx;
                botw::abi::call<void>(0x03c6fe5cu, sub_a, mtx.ptr());
                botw::abi::call<void>(0x030e0e24u, clone.ptr(), mtx.ptr(), 0u, 0u, 0u, 0u, 0u,
                                      0xffffffffu);
            }
            detail::writeField<u32>(this, 0xb0, botw::abi::call<u32>(0x030e7914u, clone.ptr()));
        }
    }

    void* meta_unit2 = botw::abi::call<void*>(0x0282feb4u, this);
    detail::writeField<u32>(meta_unit2, 0x78, detail::readField<u32>(rawPtr(mSimAtkMax_s), 0));
    detail::writeField<u32>(meta_unit2, 0x124, detail::readField<u32>(rawPtr(mBowEquipMax_s), 0));

    botw::GuestLocal<be<u32>> formation(0u);
    botw::abi::call<void>(0x028392e0u, this, formation.ptr());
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

void PriestBossPhaseSecond::calc_() {
    botw::abi::call<void>(0x028351a8u, this);

    void* meta_unit = botw::abi::call<void*>(0x0282feb4u, this);
    const u32 phase_idx = vcallSelf<u32, 0x134u>(this);
    const u32 entry_off = 0x1a8u + (phase_idx < 5u ? phase_idx * 3u : 0u);
    if (detail::readField<u8>(meta_unit, static_cast<s32>(entry_off)) != 0u)
        return;

    meta_unit = botw::abi::call<void*>(0x0282feb4u, this);
    if (botw::abi::call<u32>(0x02834890u, this) == 0u) {
        if ((detail::readField<u32>(meta_unit, 0x64) & 0x200u) == 0u)
            clearMetaFlags100And200(meta_unit);
        detail::writeField<u32>(meta_unit, 0x64, detail::readField<u32>(meta_unit, 0x64) & ~0x80u);
    } else {
        detail::writeField<u32>(meta_unit, 0x64, detail::readField<u32>(meta_unit, 0x64) | 0x80u);
    }

    meta_unit = botw::abi::call<void*>(0x0282feb4u, this);
    if ((detail::readField<u32>(meta_unit, 0x64) & 0x400u) == 0u) {
        for (u32 i = 1; i < 9u; ++i) {
            uking::actor::ActorAccess clone;
            if (botw::abi::call<u32>(0x0282ff38u, this, i + 2u, clone.ptr()) != 0u) {
                const s32 val = botw::abi::call<s32>(0x030e7854u, clone.ptr());
                void* mu = botw::abi::call<void*>(0x0282feb4u, this);
                const s32 slot_off = 0xb0 + (i < 9u ? static_cast<s32>(i * 4u) : 0);
                if ((detail::readField<u32>(mu, 0x64) & 0x100u) != 0u &&
                    val < detail::readField<s32>(this, slot_off)) {
                    clearMetaFlags100And200(botw::abi::call<void*>(0x0282feb4u, this));
                }
                detail::writeField<s32>(this, slot_off, val);
            }
        }
    }

    const u32 req_flags = detail::readField<u32>(this, 0x8ac);
    if ((req_flags & 1u) == 0u) {
        detail::writeField<u32>(this, 0x8ac, req_flags | 1u);
        meta_unit = botw::abi::call<void*>(0x0282feb4u, this);
    } else {
        uking::actor::ActorAccess main_clone;
        if (botw::abi::call<u32>(0x0282ff38u, this, 2, main_clone.ptr()) != 0u) {
            if ((detail::readField<u32>(this, 0x8ac) & 4u) == 0u &&
                detail::readField<f32>(this, 0xa8) <
                    detail::readField<f32>(rawPtr(mModeChangeBlockTime_s), 0)) {
                auto* vfr = detail::readGlobalPtr<u8>(0x1047c258u);
                const u32 core_id = botw::abi::call<u32>(0x04005070u);
                const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
                const auto* dt_ptr =
                    detail::readPtr<const be<f32>>(vfr, 0xd8 + (slot < 3u ? slot * 4 : 0));
                detail::writeField<f32>(this, 0xa8,
                                        detail::readField<f32>(this, 0xa8) +
                                            detail::readField<f32>(dt_ptr, 0));
            }
            const u32 link_val = botw::abi::call<u32>(0x028396d8u, this, main_clone.ptr());
            if ((detail::readField<u32>(this, 0x8ac) & 4u) == 0u &&
                static_cast<s32>(*rawPtr(mModeChangeLife_s)) <=
                    detail::readField<s32>(this, 0xac)) {
                void* mu_a = botw::abi::call<void*>(0x0282feb4u, this);
                if ((detail::readField<u32>(mu_a, 0x64) & 0x10u) == 0u) {
                    void* mu_b = botw::abi::call<void*>(0x0282feb4u, this);
                    if ((detail::readField<u32>(mu_b, 0x64) & 1u) == 0u) {
                        botw::abi::call<void>(0x02839840u, this);
                    } else {
                        botw::GuestLocal<be<u32>> formation(1u);
                        botw::abi::call<void>(0x028392e0u, this, formation.ptr());
                    }
                    detail::writeField<u32>(this, 0xb0,
                                            botw::abi::call<u32>(0x030e7854u, main_clone.ptr()));
                }
            }
            void* mu_c = botw::abi::call<void*>(0x0282feb4u, this);
            if ((detail::readField<u32>(mu_c, 0x64) & 0x100u) != 0u && link_val != 0u) {
                clearMetaFlags100And200(botw::abi::call<void*>(0x0282feb4u, this));
            }
        }
        meta_unit = botw::abi::call<void*>(0x0282feb4u, this);
    }

    if ((detail::readField<u32>(meta_unit, 0x64) & 1u) != 0u)
        botw::abi::call<void>(0x02839e38u, this);
    else
        vcallSelf<void, 0x14cu>(this);
}

BOTW_EXPORT(0x02838b54, &PriestBossPhaseSecond::construct);
BOTW_EXPORT(0x02838dd8, &PriestBossPhaseSecond::destroy);
BOTW_EXPORT(0x02839168, &PriestBossPhaseSecond::init_);
BOTW_EXPORT(0x02839f00, &PriestBossPhaseSecond::calc_);
BOTW_EXPORT(0x0283a558, &PriestBossPhaseSecond::loadParams_);

BOTW_EXPORT(0x0283ab18, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0283a444, &PriestBossPhaseSecond::leave_);
BOTW_EXPORT(0x0283a834, &PriestBossPhaseSecond::handleMessage_);

} // namespace uking::ai
