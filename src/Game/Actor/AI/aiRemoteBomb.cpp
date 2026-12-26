// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemoteBomb.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using BombHolderTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1014a87cu>;

struct ActorSub390 {
    BOTW_PAD(0x0, 0xac);
    be<s32> stateAc;
};
BOTW_CHECK_OFFSET(ActorSub390, stateAc, 0xac);

struct BombActorView {
    BOTW_PAD(0x0, 0xf4);
    gptr<void> bodyF4;
    BOTW_PAD(0xf8, 0x26c);
    be<u32> flags364;
    BOTW_PAD(0x368, 0x28);
    gptr<ActorSub390> sub390;
};
BOTW_CHECK_OFFSET(BombActorView, bodyF4, 0xf4);
BOTW_CHECK_OFFSET(BombActorView, flags364, 0x364);
BOTW_CHECK_OFFSET(BombActorView, sub390, 0x390);

struct WindParamView {
    BOTW_PAD(0x0, 0x114);
    be<f32> ratio;
};
BOTW_CHECK_OFFSET(WindParamView, ratio, 0x114);

#if BOTW_GUEST_LAYOUT
void initLinkSlot(void* base, u32 offset, u32 derived_vtable) {
    u8* slot = static_cast<u8*>(base) + offset;
    fieldAt<be<u32>>(slot, 0x20u) = 0x1014a88cu;
    botw::abi::call<void>(0x0378dca0u, slot);
    fieldAt<be<u32>>(slot, 0x0cu) = 0xffffffffu;
    fieldAt<be<u32>>(slot, 0x10u) = 0xffffffffu;
    fieldAt<be<u32>>(slot, 0x14u) = 0u;
    fieldAt<be<u32>>(slot, 0x18u) = 0u;
    fieldAt<u8>(slot, 0x1cu) = 0u;
    fieldAt<be<u32>>(slot, 0x20u) = derived_vtable;
}
#endif

} // namespace

RemoteBomb* RemoteBomb::construct(RemoteBomb* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<RemoteBomb*>(kOperatorNew, 0x108u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1014a97cu);

    fieldAt<be<u32>>(self, 0x20u) = 0u;
    fieldAt<be<u32>>(self, 0x24u) = 0x10263a00u;
    fieldAt<be<u32>>(self, 0x28u) = 0x10263910u;
    fieldAt<be<u32>>(self, 0x2cu) = 0u;

    initLinkSlot(self, 0x30u, 0x101ad3d8u);
    fieldAt<be<u32>>(self, 0x54u) = 0x01800004u;
    fieldAt<u8>(self, 0x58u) = 0u;

    initLinkSlot(self, 0x5cu, 0x101ad0b8u);
    initLinkSlot(self, 0x80u, 0x101ad3a8u);

    initLinkSlot(self, 0xa4u, 0x101ad798u);
    fieldAt<be<u32>>(self, 0xc8u) = 0u;

    initLinkSlot(self, 0xccu, 0x1014a8acu);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xf0u);
    fieldAt<be<u32>>(self, 0xfcu) = 0u;

    fieldAt<be<u32>>(self, 0x100u) = 0u;
    fieldAt<u8>(self, 0x104u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void RemoteBomb::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (mXLinkKey_s.cstr()[0] != '\0') {
        auto* actor = reinterpret_cast<BombActorView*>(rawPtr(mActor));
        if (static_cast<s32>(rawPtr(actor->sub390)->stateAc) != 7) {
            virtualCall<void>(&mXLinkKey_s, 0x4u, 2);
            botw::abi::call<void>(0x0383e968u, rawPtr(mActor), mXLinkKey_s.cstr(), 2u, 0u);
        }
    }

    mLinkA4.mFlag = 0u;
    botw::abi::call<void>(0x0378da14u, &mLinkA4);
    virtualCall<void>(&mLinkA4, 0x20u, 2);

    mLinkCc.mFlag = 0u;
    botw::abi::call<void>(0x0378da14u, &mLinkCc);
    virtualCall<void>(&mLinkCc, 0x20u, 2);

    auto* actor = reinterpret_cast<BombActorView*>(rawPtr(mActor));
    if (static_cast<s32>(rawPtr(actor->sub390)->stateAc) == 7) {
        if (const u32 handle = botw::abi::call<u32>(0x02871cfcu, this); handle != 0u) {
            botw::abi::call<void>(0x03197c64u, handle);
        }
        botw::abi::call<void>(0x0339bd70u, rawPtr(mActor));
        auto* cur = reinterpret_cast<BombActorView*>(rawPtr(mActor));
        cur->flags364 = static_cast<u32>(cur->flags364) | 0x20u;
        botw::abi::call<void>(0x0379a7a8u, rawPtr(mActor));
        botw::abi::call<void>(0x02871d5cu, this);
    } else {
        void* raw_holder = botw::abi::call<void*>(0x0378af6cu, actor);
        void* holder = dynamicCast<BombHolderTypeNode>(raw_holder, 0xe8u);
        bool carried = false;
        if (holder != nullptr) {
            if (((static_cast<u32>(actor->flags364) >> 30) & 1u) != 0u ||
                botw::abi::call<u32>(0x02951ac0u, actor) != 0u) {
                carried = true;
            }
        }
        if (carried) {
            if (void* mgr = rawPtr(mBombMgr))
                botw::abi::call<void>(0x02a3a324u, mgr, actor);
            actor->flags364 = static_cast<u32>(actor->flags364) | 0x40000000u;
            botw::abi::call<void>(0x02871e14u, this);
        } else if (static_cast<s32>(rawPtr(actor->sub390)->stateAc) == 2) {
            if (void* mgr = rawPtr(mBombMgr))
                botw::abi::call<void>(0x02a3a324u, mgr, actor);
            botw::abi::call<void>(0x02871eb4u, this);
        } else {
            if (void* mgr = rawPtr(mBombMgr))
                botw::abi::call<void>(0x02a3a324u, mgr, actor);
            auto* cur = reinterpret_cast<BombActorView*>(rawPtr(mActor));
            if (void* body = rawPtr(cur->bodyF4))
                botw::abi::call<void>(0x03489294u, body, 0u);
            botw::abi::call<void>(0x02871ef8u, this);
        }
    }

    if (auto* wind = virtualCall<WindParamView*>(actor, 0xe8u, 96)) {
        wind->ratio = static_cast<f32>(*rawPtr(mWindRatio_s));
    }
}

bool RemoteBomb::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d7b0u, 0x1048d7b4u, 0x1014a86cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014a85cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014a84cu>>(type);
}

bool RemoteBomb::init_(sead::Heap* heap) {
    (void)heap;
    fieldAt<gptr<void>>(this, 0x100) = nullptr;
    return true;
}

void RemoteBomb::leave_() {
    if (void* obj = fieldAt<gptr<void>>(this, 0x100)) {
        void* actor = mActor;
        if (fieldAt<u8>(actor, 0x54) == 3u ||
            (static_cast<u32>(fieldAt<be<u32>>(actor, 0x64)) & 1u) != 0u) {
            botw::abi::call<void>(0x02a3a3e4u, obj, static_cast<void*>(mActor), 0u, 0u);
        }
    }
    if (auto* wind = virtualCall<void*>(static_cast<void*>(mActor), 0xE8u, 96))
        fieldAt<be<f32>>(wind, 0x114) = 1.0f;
}

void RemoteBomb::loadParams_() {
    getStaticParam(&mWindRatio_s, "WindRatio");
    getStaticParam(&mXLinkKey_s, "XLinkKey");
    getAITreeVariable(&mIsIgniteCarriedBomb_a, "IsIgniteCarriedBomb");
}

BOTW_EXPORT(0x02871800, &RemoteBomb::construct);
BOTW_EXPORT(0x02872b70, &RemoteBomb::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02871cec, &RemoteBomb::init_);
BOTW_EXPORT(0x02871f08, &RemoteBomb::enter_);
BOTW_EXPORT(0x02872564, &RemoteBomb::leave_);
BOTW_EXPORT(0x028725f0, &RemoteBomb::loadParams_);
} // namespace uking::ai
