// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWeakPointRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x101709dcu>;
using EnemyCalcTypeNode = sead::RuntimeTypeInfo::TypeNode<0x1048624cu, 0x104864acu, 0x1017099cu>;

u32 readMessageType(const ksys::Message* message) {
    return static_cast<u32>(*detail::vcallAt<const be<u32>*>(message, 0x00, 0x24));
}

void clearWeakPointSlot(void* self, u32 slot_off) {
    void* slot = detail::fieldPtr(self, static_cast<s32>(slot_off));
    botw::abi::call<void>(0x0378da14u, slot);
    detail::vcallAt<void>(slot, 0x20, 0x1c);
}

void copyMessagePayload(void* self, u32 dst_off, const ksys::Message* message) {
    const auto* payload = detail::vcallAt<const be<u32>*>(message, 0x00, 0x14);
    for (u32 i = 0; i < 4u; ++i)
        detail::writeField<u32>(self, static_cast<s32>(dst_off + i * 4u),
                                static_cast<u32>(payload[i]));
}

#if BOTW_GUEST_LAYOUT
void initWeakPointSlot(void* base, u32 offset, u32 vtbl) {
    u8* slot = static_cast<u8*>(base) + offset;
    fieldAt<be<u32>>(slot, 0x20u) = 0x1017096cu;
    botw::abi::call<void>(0x0378dca0u, slot);
    fieldAt<be<u32>>(slot, 0x0cu) = 0xffffffffu;
    fieldAt<be<u32>>(slot, 0x10u) = 0xffffffffu;
    fieldAt<be<u32>>(slot, 0x14u) = 0u;
    fieldAt<be<u32>>(slot, 0x18u) = 0u;
    fieldAt<u8>(slot, 0x1cu) = 0u;
    fieldAt<be<u32>>(slot, 0x20u) = vtbl;
}
#endif

} // namespace

WeakPointRoot* WeakPointRoot::construct(WeakPointRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<WeakPointRoot*>(kOperatorNew, 0xecu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10170b30u);

    for (u32 off = 0x20u; off <= 0x30u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x34u);

    for (u32 off = 0x40u; off <= 0x4cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0x50u) = 0x10170b08u;
    fieldAt<u8>(self, 0x54u) = 0u;
    fieldAt<u8>(self, 0x55u) = 0u;
    fieldAt<u8>(self, 0x58u) = 0u;
    fieldAt<u8>(self, 0x59u) = 0u;

    initWeakPointSlot(self, 0x5cu, 0x101709ecu);
    initWeakPointSlot(self, 0x80u, 0x10170a0cu);
    initWeakPointSlot(self, 0xa4u, 0x10170a2cu);
    initWeakPointSlot(self, 0xc8u, 0x10170a4cu);
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool WeakPointRoot::init_(sead::Heap* heap) {
    (void)heap;
    auto* self_bytes = static_cast<u8*>(static_cast<void*>(this));
    auto* actor_bytes = static_cast<u8*>(static_cast<void*>(rawPtr(mActor)));
    botw::abi::call<void>(0x0378dc60u, self_bytes + 0x34u, actor_bytes + 0x4B4u);
    botw::abi::call<bool>(0x0378da88u, self_bytes + 0x34u);
    fieldAt<be<u32>>(rawPtr(mActor), 0x364u) = fieldAt<be<u32>>(rawPtr(mActor), 0x364u) | 0x2000u;
    return true;
}

void WeakPointRoot::leave_() {
    if (void* ctrl = virtualCall<void*>(rawPtr(mActor), 0xE8u, 126)) {
        virtualCall<void>(ctrl, 0x1Cu, 11, static_cast<u8*>(static_cast<void*>(this)) + 0x40u);
    }
}

void WeakPointRoot::loadParams_() {
    getStaticParam(&mOwnerDamage_s, "OwnerDamage");
    getStaticParam(&mIsBreakable_s, "IsBreakable");
    getStaticParam(&mIsSyncDamage_s, "IsSyncDamage");
    getStaticParam(&mIsShowCriticalEffect_s, "IsShowCriticalEffect");
    getStaticParam(&mIsNoReaction_s, "IsNoReaction");
}

void WeakPointRoot::calc_() {
    void* actor = detail::ptrOf(mActor);
    const u8 f78 = detail::readField<u8>(this, 0x78);
    const u8 f9c = detail::readField<u8>(this, 0x9c);
    if (f78 == 0u) {
        if (f9c != 0u) {
            botw::abi::call<void>(0x0339bd58u, actor);
            detail::writeField<u8>(this, 0x9c, 0u);
            clearWeakPointSlot(this, 0x80u);
        }
    } else if (f9c == 0u) {
        botw::abi::call<void>(0x0339bd70u, actor);
        detail::writeField<u8>(this, 0x78, 0u);
        clearWeakPointSlot(this, 0x5cu);
    } else {
        detail::writeField<u8>(this, 0x78, 0u);
        clearWeakPointSlot(this, 0x5cu);
        detail::writeField<u8>(this, 0x9c, 0u);
        clearWeakPointSlot(this, 0x80u);
    }

    if (detail::readField<u8>(this, 0x59) != 0u) {
        botw::GuestLocal<sead::SafeString> key(detail::globalPtr<const char>(0x10170a90u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 1u) {
            detail::writeField<u32>(detail::ptrOf(mActor), 0x364,
                                    detail::readField<u32>(detail::ptrOf(mActor), 0x364) |
                                        0x04000000u);
            botw::abi::call<void>(0x0296e0c0u, this);
        }
        return;
    }

    if (detail::readField<u8>(this, 0x58) != 0u) {
        detail::writeField<u8>(this, 0x58, 0u);
        if (botw::abi::call<u32>(0x0296e0e0u, this) != 0u) {
            detail::writeField<u32>(detail::ptrOf(mActor), 0x364,
                                    detail::readField<u32>(detail::ptrOf(mActor), 0x364) |
                                        0x04000000u);
            detail::writeField<u8>(this, 0x59, 1u);
            *detail::vcallAt<be<u32>*>(actor, 0xe8, 0x2bc) = 0u;
            botw::abi::call<void>(0x0296e0c0u, this);
            return;
        }
    }

    if (botw::abi::call<u32>(0x0296e1bcu, this) != 0u)
        botw::abi::call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);

    if (detail::readField<u8>(rawPtr(mIsBreakable_s), 0) == 0u) {
        auto* life_val = detail::vcallAt<be<u32>*>(actor, 0xe8, 0x2bc);
        *life_val = detail::vcallAt<u32>(actor, 0xe8, 0xf4);
    }

    ActionBase* child = vcallGetCurrentChild();
    const bool active = aiIsCurrentChildRaw(this, detail::globalPtr<const char>(0x10170a88u)) ||
                        aiIsChildFinished(child) || aiIsChildFailed(child);
    if (active && detail::readField<u8>(rawPtr(mIsSyncDamage_s), 0) != 0u) {
        if (void* life_calc = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc)) {
            s32 dmg = detail::vcallAt<s32>(life_calc, 0x1c, 0x24);
            u32 atk_type = detail::vcallAt<u32>(life_calc, 0x1c, 0x3c);
            u32 dmg_attr = vcallSelf<u32, 0x114u>(this, life_calc);
            const auto* life_ptr =
                detail::vcallAt<const be<s32>*>(detail::ptrOf(mActor), 0xe8, 0x2bc);
            const s32 cur_life = life_ptr != nullptr ? static_cast<s32>(*life_ptr) : 1;
            const u32 dmg_source = vcallSelf<u32, 0x11cu>(this, life_calc);

            bool send_dmg = dmg > 0;
            if (cur_life <= 0) {
                const s32 owner_dmg = static_cast<s32>(*rawPtr(mOwnerDamage_s));
                if (owner_dmg > 0) {
                    dmg_attr = 0x16u;
                    detail::writeField<u32>(detail::ptrOf(mActor), 0x364,
                                            detail::readField<u32>(detail::ptrOf(mActor), 0x364) |
                                                0x04000000u);
                    atk_type = 6u;
                    dmg = owner_dmg;
                    send_dmg = true;
                }
            }
            if (send_dmg) {
                if (void* attacker = dynamicCast<EnemyCalcTypeNode>(life_calc, 0x1cu)) {
                    void* sub_obj = detail::vcallAt<void*>(attacker, 0x1c, 0x124);
                    if (botw::abi::call<u32>(0x0378da88u, sub_obj) != 0u) {
                        botw::abi::call<void>(0x0296e284u, this, sub_obj, dmg, atk_type, dmg_attr,
                                              dmg_source);
                        botw::abi::call<void>(0x0296e0c0u, this);
                        return;
                    }
                }
                botw::abi::call<void>(0x0296e57cu, this, dmg, atk_type, dmg_attr, dmg_source);
                botw::abi::call<void>(0x0296e0c0u, this);
                return;
            }
        }
    }

    if (aiIsChildFinished(child) || aiIsChildFailed(child))
        botw::abi::call<void>(0x0296df60u, this);
}

bool WeakPointRoot::handleMessage_(const ksys::Message* message) {
    if (readMessageType(message) == 0x0800002du) {
        detail::writeField<u8>(this, 0x78, 1u);
        copyMessagePayload(this, 0x68u, message);
        detail::writeField<u8>(this, 0x9c, 0u);
        clearWeakPointSlot(this, 0x80u);
        return true;
    }
    if (readMessageType(message) == 0x0800002eu) {
        detail::writeField<u8>(this, 0x9c, 1u);
        copyMessagePayload(this, 0x8cu, message);
        detail::writeField<u8>(this, 0x78, 0u);
        clearWeakPointSlot(this, 0x5cu);
        return true;
    }
    if (readMessageType(message) == 0x0800002fu) {
        detail::writeField<u8>(this, 0xc0, 1u);
        copyMessagePayload(this, 0xb0u, message);
        botw::abi::call<void>(0x02c1a5fcu, detail::ptrOf(mActor));
        detail::writeField<u8>(this, 0xc0, 0u);
        clearWeakPointSlot(this, 0xa4u);
        return true;
    }
    if (readMessageType(message) == 0x08000030u) {
        detail::writeField<u8>(this, 0xe4, 1u);
        copyMessagePayload(this, 0xd4u, message);
        botw::abi::call<void>(0x02c1a484u, detail::ptrOf(mActor));
        detail::writeField<u8>(this, 0xe4, 0u);
        clearWeakPointSlot(this, 0xc8u);
        return true;
    }
    return false;
}

bool WeakPointRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c2bcu, 0x1048c2c0u, 0x1017094cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1017093cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10170904u>>(type);
}

BOTW_EXPORT(0x0296da68, &WeakPointRoot::construct);
BOTW_EXPORT(0x0296df0c, &WeakPointRoot::init_);
BOTW_EXPORT(0x0296e874, &WeakPointRoot::calc_);
BOTW_EXPORT(0x0296ed68, &WeakPointRoot::leave_);
BOTW_EXPORT(0x0296edc0, &WeakPointRoot::loadParams_);
BOTW_EXPORT(0x0296ee94, &WeakPointRoot::handleMessage_);
BOTW_EXPORT(0x0296f494, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0296f4e0, &WeakPointRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
