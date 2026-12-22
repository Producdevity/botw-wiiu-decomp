#include "Game/Actor/AI/aiZoraHeroRelicBattleRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool ZoraHeroRelicBattleRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e3d0u, 0x1048e3d4u, 0x1017811cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1017810cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101780fcu>>(type);
}

bool ZoraHeroRelicBattleRoot::init_(sead::Heap*) {
    botw::abi::call<void>(0x02b84fd4u, reinterpret_cast<u8*>(this) + 0x30u,
                          static_cast<ksys::act::Actor*>(mActor));
    return true;
}

void ZoraHeroRelicBattleRoot::enter_(ksys::act::ai::InlineParamPack*) {
    fieldAt<u8>(this, 0x24u) = 0;
    fieldAt<u8>(this, 0x26u) = botw::abi::call<u8>(0x02e1aeacu, 0u);
    fieldAt<u8>(this, 0x27u) = botw::abi::call<u8>(0x02e1aebcu, 0u);
    fieldAt<u8>(this, 0x28u) = botw::abi::call<u8>(0x02e1aeccu, 0u);
    u32 f29_raw = botw::abi::call<u32>(0x02e1aedcu, 0u);
    fieldAt<u8>(this, 0x29u) = static_cast<u8>(f29_raw);

    if (auto* slot = rawPtr(fieldAt<gptr<gptr<void>>>(this, 0x20u))) {
        if (*slot == nullptr) {
            *slot = reinterpret_cast<u8*>(this) + 0x2Cu;
            f29_raw = fieldAt<u8>(this, 0x29u);
        }
    }

    s32 count = 0;
    if (fieldAt<u8>(this, 0x26u) != 0)
        ++count;
    if (fieldAt<u8>(this, 0x27u) != 0)
        ++count;
    if (fieldAt<u8>(this, 0x28u) != 0)
        ++count;
    if (f29_raw != 0u)
        ++count;
    fieldAt<be<s32>>(this, 0x14Cu) = count;

    ksys::act::Actor* actor = mActor;
    if (void* p38c = fieldAt<gptr<void>>(actor, 0x38Cu))
        botw::abi::call<void>(0x0317f638u, p38c);

    fieldAt<u8>(this, 0x25u) = 0;
    if (botw::abi::call<void*>(0x0378af4cu, actor))
        botw::abi::call<void>(0x029ab3f0u, this);
    else
        botw::abi::call<void>(0x029ab5a8u, this);
}

void ZoraHeroRelicBattleRoot::calc_() {
    botw::abi::call<void>(0x029ab7d4u, this);

    ksys::act::Actor* actor = mActor;
    if (fieldAt<gptr<void>>(actor, 0xFCu) == nullptr) {
        void* p4fc = fieldAt<gptr<void>>(actor, 0x4FCu);
        if (!p4fc || (fieldAt<be<u32>>(p4fc, 0x00u) & 0x00020000u) == 0u) {
            botw::abi::call<void>(0x02b8542cu, reinterpret_cast<u8*>(this) + 0x30u);
            actor = mActor;
        }
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x101781c4u>("騎乗中"))) {
        void* rider = botw::abi::call<void*>(0x0378af4cu, actor);
        using RiderType = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1017812cu>;
        if (void* casted = dynamicCast<RiderType>(rider, 0xE8u)) {
            if (fieldAt<u8>(this, 0x25u) != 0) {
                fieldAt<u8>(this, 0x25u) = 0;
                botw::abi::call<void>(0x029ab3f0u, this);
                return;
            }
            if (botw::abi::call<bool>(0x03396334u, casted)) {
                botw::abi::call<void>(0x029ab3f0u, this);
                return;
            }
        }
    } else {
        (void)aiIsCurrentChildRaw(this, rodataStr<0x101781b8u>("騎乗中"));
    }

    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        botw::abi::call<void>(0x029ab5a8u, this);
        return;
    }
    (void)aiIsChildChangeable(child);
}

bool ZoraHeroRelicBattleRoot::handleMessage_(const ksys::Message& msg) {
    bool should_reset = false;
    if (msgType(msg) == 0x0180001au) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101781f4u));
        if (botw::abi::call<s32>(0x037b82e8u, this, key.ptr()) != 0)
            should_reset = true;
    }
    if (should_reset) {
        fieldAt<u8>(this, 0x25u) = 1u;
        botw::abi::call<void>(0x02b855c8u, reinterpret_cast<u8*>(this) + 0x30u, 3u, 0u);
        return true;
    }
    return false;
}

BOTW_EXPORT(0x029ab2b0, &ZoraHeroRelicBattleRoot::init_);
BOTW_EXPORT(0x029ab6ac, &ZoraHeroRelicBattleRoot::enter_);
BOTW_EXPORT(0x029ab9d4, &ZoraHeroRelicBattleRoot::calc_);
BOTW_EXPORT(0x029abcbc, &ZoraHeroRelicBattleRoot::handleMessage_);
BOTW_EXPORT(0x029abffc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029ac038, &aiPostLeave);
BOTW_EXPORT(0x029ac058, &ZoraHeroRelicBattleRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
