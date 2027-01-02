// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWillBallOperated.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct WillBallActorView {
    BOTW_PAD(0x0, 0x364);
    be<u32> flags364;
};
BOTW_CHECK_OFFSET(WillBallActorView, flags364, 0x364);

struct WillBallActorHandleSlot {
    be<u32> mgr_id;
    be<s32> id;
    u8 flag8;
    u8 pad9[3];
};
BOTW_CHECK_SIZE(WillBallActorHandleSlot, 0x0c);

struct WillBallActorLink {
    u8 flag0{};
    u8 pad1[3]{};
    gptr<void> actor{};
    u8 flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(WillBallActorLink, 0x0c);

struct WillBallMtxView {
    BOTW_PAD(0x0, 0x0c);
    be<f32> pos_x;
    BOTW_PAD(0x10, 0x1c);
    be<f32> pos_z;
};
BOTW_CHECK_OFFSET(WillBallMtxView, pos_x, 0x0c);
BOTW_CHECK_OFFSET(WillBallMtxView, pos_z, 0x2c);

void resetWillBallReceiver(WillBallOperated* self, u8* receiver) {
    botw::abi::call<void>(0x0378da14u, receiver);
    detail::vcallWithThis<void>(self, 0x60, 0x1c, receiver);
}

bool queryStaticTypeFlag(void* actor, u32 guard_addr, u32 node_addr, u32 empty_str_addr) {
#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(guard_addr);
    auto* node = botw::guest_to_host<be<u32>>(node_addr);
    if (*guard == 0u) {
        *guard = 1u;
        *node = empty_str_addr;
    }
    if (actor == nullptr)
        return false;
    return virtualCall<u32>(actor, 0xe8u, 0u, node) != 0u;
#else
    (void)actor;
    (void)guard_addr;
    (void)node_addr;
    (void)empty_str_addr;
    return false;
#endif
}

void checkAttackedOutOfRange(WillBallOperated* self, void* actor,
                             const gptr<const be<f32>>& change_dist) {
    if (static_cast<f32>(*rawPtr(change_dist)) < 0.0f) {
        botw::abi::call<void>(0x029776d4u, self);
        return;
    }

    botw::GuestLocal<WillBallActorLink> link;
    link->flag0 = 0u;
    link->actor = nullptr;
    link->flag8 = 0u;

    const auto* slot =
        reinterpret_cast<const WillBallActorHandleSlot*>(static_cast<const u8*>(actor) + 0x7d8u);
    const WillBallMtxView* mtx = nullptr;
    if (slot->id != -1) {
        void* lock = botw::abi::call<void*>(0x0378d87cu, static_cast<u32>(slot->mgr_id));
        void* target = botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(slot->mgr_id),
                                              static_cast<u32>(static_cast<s32>(slot->id)),
                                              static_cast<u32>(slot->flag8));
        if (target != nullptr) {
            if (!queryStaticTypeFlag(target, 0x10485cd8u, 0x10485cdcu, 0x101727b0u))
                target = nullptr;
            botw::abi::call<void>(0x031f9dc0u, link.ptr(), target);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
        mtx = botw::abi::call<const WillBallMtxView*>(0x030e3a9cu, link.ptr());
    } else {
        botw::abi::call<void>(0x031f9dc0u, link.ptr(), nullptr);
        mtx = botw::abi::call<const WillBallMtxView*>(0x030e3a9cu, link.ptr());
    }

    const f32 target_x = mtx->pos_x;
    const f32 target_z = mtx->pos_z;
    const f32 actor_x = detail::readField<f32>(actor, 0x204);
    const f32 actor_z = detail::readField<f32>(actor, 0x224);
    const f32 dx = target_x - actor_x;
    const f32 dz = target_z - actor_z;
    const f32 sq_dist = std::fma(dx, dx, dz * dz);
    f32 inv = 0.0f;
    if (sq_dist > 0.0f)
        inv = invSqrt(sq_dist);
    const f32 dist = inv * sq_dist;
    if (dist < static_cast<f32>(*rawPtr(change_dist)))
        botw::abi::call<void>(0x029776d4u, self);
    botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
}

void updateWillBallTargetPos(WillBallOperated* self, ksys::act::ai::ActionBase* child) {
    botw::GuestLocal<sead::Vector3f> target_pos;
    botw::abi::call<void>(0x029771fcu, self, target_pos.ptr());

    botw::GuestLocal<sead::SafeString> key(rodataStr<0x1017293cu>("TargetPos"));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf;
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = 0x02979208u;

    ksys::act::ai::ActionBase* action = child;
    while (action != nullptr) {
        if ((detail::readField<u8>(action, 0x0b) & 0x80u) != 0u) {
            const s32 count = action->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                ksys::act::ai::ActionBase* sub = action->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(*pmf);
                botw::abi::call<bool>(0x02979870u, sub, target_pos.ptr(), key.ptr(),
                                      pmf_copy.ptr());
            }
            break;
        }
        botw::abi::call<bool>(0x02979208u, reinterpret_cast<u8*>(action) + 0x04u, target_pos.ptr(),
                              key.ptr());
        if ((detail::readField<u8>(action, 0x0b) & 0x10u) == 0u)
            break;
        action = action->vcallGetCurrentChild();
    }
}

// Names of the child actions.
const char* waitName() { return rodataStr<0x1017290cu>("\xe5\xbe\x85\xe6\xa9\x9f"); }
const char* omenName() { return rodataStr<0x10172914u>("\xe4\xba\x88\xe5\x85\x86"); }
const char* attackName() { return rodataStr<0x1017291cu>("\xe6\x94\xbb\xe6\x92\x83"); }
const char* warpName() { return rodataStr<0x10172924u>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97"); }
const char* liftName() {
    return rodataStr<0x10172948u>("\xe6\x8c\x81\xe3\x81\xa1\xe4\xb8\x8a\xe3\x81\x92");
}
const char* throwAttackName() {
    return rodataStr<0x10172958u>("\xe6\x94\xbe\xe7\x89\xa9\xe6\x94\xbb\xe6\x92\x83");
}

bool isWillBallCurrentChild(WillBallOperated* self, const char* name) {
    botw::GuestLocal<sead::SafeString> key(name);
    return botw::abi::call<bool>(0x037b82e8u, self, key.ptr());
}

void emitWillBallDisappear(void* actor) {
    botw::abi::call<void>(0x0383e968u, actor, rodataStr<0x10172930u>("DisAppear"), 2u, 0u);
}

} // namespace

bool WillBallOperated::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e2b8u, 0x1048e2b4u, 0x101727a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10172790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10172780u>>(type);
}

bool WillBallOperated::init_(sead::Heap* heap) { return true; }

void WillBallOperated::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mTimer3c = static_cast<f32>(static_cast<s32>(*rawPtr(mWaitTime_d)));
    mFlag5c = 0u;
    botw::abi::call<void>(0x0378da14u, mReceiver40);
    detail::vcallWithThis<void>(this, 0x60, 0x1c, mReceiver40);

    const u32 cmd = static_cast<u32>(static_cast<s32>(*rawPtr(mCommand_d)));
    switch (cmd) {
    case 0:
        botw::abi::call<void>(0x02977348u, this);
        break;
    case 2:
        botw::abi::call<void>(0x0297740cu, this);
        break;
    case 3:
        botw::abi::call<void>(0x029774fcu, this);
        break;
    case 5:
        botw::abi::call<void>(0x02977610u, this);
        break;
    case 6:
        botw::abi::call<void>(0x029776d4u, this);
        break;
    case 7:
        botw::abi::call<void>(0x02977798u, this);
        break;
    case 8:
        botw::abi::call<void>(0x029777b8u, this);
        break;
    default: {
        void* actor = rawPtr(mActor);
        botw::GuestLocal<std::array<be<u32>, 3>> pos{};
        (*pos)[0] = detail::readField<u32>(actor, 0x204);
        (*pos)[1] = detail::readField<u32>(actor, 0x214);
        (*pos)[2] = detail::readField<u32>(actor, 0x224);
        const f32 dist = botw::abi::call<f32>(0x03c6fd44u, rawPtr(mBasePos_d), pos.ptr()->data());
        if (dist > static_cast<f32>(*rawPtr(mWarpDist_s))) {
            botw::abi::call<void>(0x029778a8u, this);
        } else {
            botw::abi::call<void>(0x02977960u, this);
        }
        break;
    }
    }

    auto* actor = reinterpret_cast<WillBallActorView*>(rawPtr(mActor));
    actor->flags364 = static_cast<u32>(actor->flags364) | 0x02000000u;
}

void WillBallOperated::calc_() {
    if (mFlag5c != 0u && mStateA4 == 7) {
        botw::abi::call<void>(0x02977798u, this);
        return;
    }

    auto* child = vcallGetCurrentChild();
    if (virtualCall<bool>(child, 0x0cu, 4u) || virtualCall<bool>(child, 0x0cu, 3u)) {
        if (isWillBallCurrentChild(this, liftName())) {
            if (virtualCall<bool>(child, 0x0cu, 3u))
                botw::abi::call<void>(0x029778a8u, this);
            else
                botw::abi::call<void>(0x02977348u, this);
            return;
        }
        if (isWillBallCurrentChild(this, warpName())) {
            botw::abi::call<void>(0x02977348u, this);
            return;
        }
        (void)isWillBallCurrentChild(this, waitName());
        botw::abi::call<void>(0x030ea2ccu, this);
        return;
    }

    if (virtualCall<bool>(child, 0x0cu, 5u)) {
        const bool is_wait_or_omen =
            isWillBallCurrentChild(this, waitName()) || isWillBallCurrentChild(this, omenName());
        if (is_wait_or_omen && mFlag5c != 0u) {
            botw::abi::call<void>(0x0379241cu, &mTimer3c, -1.0f);
            if (!(static_cast<f32>(mTimer3c) > 0.0f)) {
                const u32 state = static_cast<u32>(static_cast<s32>(mStateA4));
                switch (state) {
                case 0:
                    if (!isWillBallCurrentChild(this, waitName()))
                        botw::abi::call<void>(0x02977960u, this);
                    break;
                case 2:
                    botw::abi::call<void>(0x0297740cu, this);
                    break;
                case 3:
                    botw::abi::call<void>(0x029774fcu, this);
                    break;
                case 5:
                    botw::abi::call<void>(0x02977610u, this);
                    break;
                case 6:
                    botw::abi::call<void>(0x029776d4u, this);
                    break;
                case 7:
                    botw::abi::call<void>(0x02977798u, this);
                    break;
                case 8:
                    if (!isWillBallCurrentChild(this, omenName()))
                        botw::abi::call<void>(0x029777b8u, this);
                    break;
                default:
                    botw::abi::call<void>(0x02977960u, this);
                    break;
                }
                mFlag5c = 0u;
                resetWillBallReceiver(this, mReceiver40);
                return;
            }
        }
    }

    const bool is_throw_or_attack = isWillBallCurrentChild(this, throwAttackName()) ||
                                    isWillBallCurrentChild(this, attackName());
    if (is_throw_or_attack) {
        if (mFlag5c != 0u) {
            const u32 state = static_cast<u32>(static_cast<s32>(mStateA4));
            bool reset_receiver = true;
            if (state == 0u) {
                botw::abi::call<void>(0x02977348u, this);
            } else if (state == 1u) {
                emitWillBallDisappear(rawPtr(mActor));
                botw::abi::call<void>(0x02977960u, this);
            } else if (state == 2u || state == 3u) {
                // Keep current child and clear the pending command flag below.
            } else if (state == 4u) {
                emitWillBallDisappear(rawPtr(mActor));
                botw::abi::call<void>(0x02977960u, this);
            } else if (state == 5u || state == 6u) {
                const bool can_check =
                    state == 6u || isWillBallCurrentChild(this, throwAttackName());
                if (can_check) {
                    bool waiting = false;
                    if (*rawPtr(mIsAttackedTimeAffect_s)) {
                        botw::abi::call<void>(0x0379241cu, &mTimer3c, -1.0f);
                        waiting = static_cast<f32>(mTimer3c) > 0.0f;
                    }
                    if (waiting) {
                        reset_receiver = false;
                    } else {
                        void* actor = rawPtr(mActor);
                        if (queryStaticTypeFlag(actor, 0x104864c8u, 0x104864ccu, 0x101727f0u))
                            checkAttackedOutOfRange(this, actor, mAttakedChangeDist_s);
                    }
                }
            } else if (state == 7u) {
                botw::abi::call<void>(0x02977798u, this);
            } else {
                emitWillBallDisappear(rawPtr(mActor));
                botw::abi::call<void>(0x02977960u, this);
            }
            if (reset_receiver) {
                mFlag5c = 0u;
                resetWillBallReceiver(this, mReceiver40);
            }
        }
        updateWillBallTargetPos(this, child);
        return;
    }

    const bool is_wait_or_omen =
        isWillBallCurrentChild(this, waitName()) || isWillBallCurrentChild(this, omenName());
    if (is_wait_or_omen)
        updateWillBallTargetPos(this, child);
}

void WillBallOperated::loadParams_() {
#if BOTW_GUEST_LAYOUT
    auto loadDyn = [this]<u32 SelfAddr, u32 GetterAddr, u32 DefaultAddr, typename T>(
                       gptr<T>* out, const char* key_str) {
        botw::GuestLocal<sead::SafeString> key(key_str);
        botw::GuestLocal<gptr<T>> def(botw::abi::call<T*>(DefaultAddr));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf;
        pmf->delta = 0;
        pmf->index = -1;
        pmf->fn_or_vptr_off = GetterAddr;
        getDynamicParamImpl<SelfAddr, false>(out, key.ptr(), pmf.ptr(), def.ptr());
    };
    loadDyn.template operator()<0x029793c0u, 0x0297913cu, 0x030eb5f0u>(
        &mWaitTime_d, rodataStr<0x10172998u>("WaitTime"));
    loadDyn.template operator()<0x029793c0u, 0x0297913cu, 0x030eb5f0u>(
        &mCommand_d, rodataStr<0x10172968u>("Command"));
    loadDyn.template operator()<0x02979550u, 0x02979180u, 0x030eb608u>(
        &mBasePos_d, rodataStr<0x10172970u>("BasePos"));
    loadDyn.template operator()<0x029796e0u, 0x029791c4u, 0x030eb620u>(
        &mTargetActor_d, rodataStr<0x10172978u>("TargetActor"));
#else
    getDynamicParam(&mWaitTime_d, "WaitTime");
    getDynamicParam(&mCommand_d, "Command");
    getDynamicParam(&mBasePos_d, "BasePos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
#endif
    getStaticParam(&mWarpDist_s, "WarpDist");
    getStaticParam(&mAttakedChangeDist_s, "AttakedChangeDist");
    getStaticParam(&mIsAttackedTimeAffect_s, "IsAttackedTimeAffect");
}

bool WillBallOperated::handleMessage_(const ksys::Message& message) {
    if (mFlag5c != 0u)
        return false;
    if (!botw::abi::call<bool>(0x02b38338u, mReceiver40, &message))
        return false;
    auto* actor = reinterpret_cast<WillBallActorView*>(rawPtr(mActor));
    actor->flags364 = static_cast<u32>(actor->flags364) & ~0x01000000u;
    mTimer3c = static_cast<f32>(static_cast<s32>(mIntA0));
    return true;
}

WillBallOperated* WillBallOperated::construct(WillBallOperated* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<WillBallOperated*>(detail::allocObject(0xb0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x101729d0u);

    for (s32 off = 0x20; off <= 0x38; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeField<u32>(self, 0x3c, detail::readGlobal<u32>(0x10172800u));

    detail::writeGuestPtr(self, 0x60, 0x101727c0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x40));
    detail::writeField<u32>(self, 0x4c, 0xffffffffu);
    detail::writeField<u32>(self, 0x50, 0xffffffffu);
    detail::writeField<u32>(self, 0x54, 0u);
    detail::writeField<u32>(self, 0x58, 0u);
    detail::writeField<u8>(self, 0x5c, 0u);
    detail::writeGuestPtr(self, 0x60, 0x101ad830u);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x64));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x70));
    for (u32 i = 0; i < 3u; ++i) {
        detail::writeField<u32>(self, 0x7c + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549dd0u + i * 4u));
    }
    for (s32 off = 0xa0; off <= 0xac; off += 4)
        detail::writeField<u32>(self, off, 0u);
    return self;
}

BOTW_EXPORT(0x02976f50, &WillBallOperated::construct);
BOTW_EXPORT(0x02979a08, &WillBallOperated::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029771f4, &WillBallOperated::init_);
BOTW_EXPORT(0x02977a18, &WillBallOperated::enter_);
BOTW_EXPORT(0x02977bc4, &WillBallOperated::calc_);
BOTW_EXPORT(0x02978b64, &WillBallOperated::loadParams_);
BOTW_EXPORT(0x02979060, &WillBallOperated::handleMessage_);

} // namespace uking::ai
