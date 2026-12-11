#include "Game/Actor/AI/aiNPCSurprised.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using BaseActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10131f0cu>;

struct ActorLinkView {
    gptr<void> mgr;
    be<s32> handle;
    be<u8> flag;
    u8 pad[3];
};
BOTW_CHECK_SIZE(ActorLinkView, 0xc);

struct ActorLockIterStorage {
    be<u8> valid{};
    u8 pad[3]{};
    be<u32> idx{};
    be<u8> flag{};
    u8 pad2[3]{};
};

bool safeStringEquals(sead::SafeString* lhs, const char* rhs_str) {
    botw::GuestLocal<sead::SafeString> rhs(rhs_str);
    virtualCall<void>(lhs, 0x4u, 2);
    virtualCall<void>(lhs, 0x4u, 2);
    virtualCall<void>(rhs.ptr(), 0x4u, 2);
    const char* a = lhs->cstr();
    const char* b = rhs->cstr();
    if (a == b)
        return true;
    for (u32 i = 0; i <= 0x80000u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == 0u)
            return true;
    }
    return false;
}

} // namespace

void NPCSurprised::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<ActorLockIterStorage> iter;
    iter->valid = 0u;
    iter->idx = 0u;
    iter->flag = 0u;

    auto* link = reinterpret_cast<ActorLinkView*>(rawPtr(mTerrorEmitter_d));
    void* resolved = nullptr;
    if (static_cast<s32>(link->handle) != -1) {
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
        void* raw =
            botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr), static_cast<u32>(link->handle),
                                   static_cast<u32>(link->flag));
        if (raw != nullptr) {
            void* cast_actor = dynamicCast<BaseActorTypeNode>(raw, 0xe8u);
            resolved = botw::abi::call<void*>(0x031f9dc0u, iter.ptr(), cast_actor);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    } else {
        botw::abi::call<void*>(0x031f9dc0u, iter.ptr(), nullptr);
    }

    if (resolved != nullptr) {
        if (botw::abi::call<u32>(0x030e0790u, iter.ptr(), 0xffb4932fu) != 0u) {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131f30u>("TerrorExplosion"));
            botw::abi::call<void>(0x02b3ff34u, rawPtr(mActor), iter.ptr(), key.ptr());
        } else {
            auto* name = botw::abi::call<sead::SafeString*>(0x030e0578u, iter.ptr());
            if (safeStringEquals(name, rodataStr<0x10131f20u>("Explode"))) {
                botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131f40u>("TerrorLightning"));
                botw::abi::call<void>(0x02b3ff34u, rawPtr(mActor), iter.ptr(), key.ptr());
            } else if ((static_cast<u32>(static_cast<s32>(*rawPtr(mTerrorLayer_d))) & 0x10u) !=
                       0u) {
                botw::GuestLocal<sead::SafeString> key(rodataStr<0x10131f50u>("TerrorImpulse"));
                botw::abi::call<void>(0x02b3ff34u, rawPtr(mActor), iter.ptr(), key.ptr());
            }
        }
    }

    botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 0u);
    botw::abi::call<void>(0x0339c020u, rawPtr(mActor), 0u);
    aiChangeChildRaw(this, rodataStr<0x10131f28u>("驚く"), nullptr);
    botw::abi::call<void>(0x031f9d70u, iter.ptr(), 2u);
}

void NPCSurprised::loadParams_() {
    getDynamicParam(&mTerrorLayer_d, "TerrorLayer");
    getDynamicParam(&mIsNeedUnEquipWeapon_d, "IsNeedUnEquipWeapon");
    getDynamicParam(&mTerrorEmitter_d, "TerrorEmitter");
}

bool NPCSurprised::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cec0u, 0x1048cec4u, 0x10131efcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10131eecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10131edcu>>(type);
}

BOTW_EXPORT(0x027c77e4, (&constructAiZero<NPCSurprised, kAiCtor, 0x10131fa8u>));
BOTW_EXPORT(0x027c787c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027c78d8, &NPCSurprised::enter_);
BOTW_EXPORT(0x027c7d7c, &NPCSurprised::loadParams_);
BOTW_EXPORT(0x027c8720, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027c875c, &aiPostLeave);
BOTW_EXPORT(0x027c8768, &NPCSurprised::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
