#include "Game/Actor/AI/aiPreyReaction.h"

#include "Game/Actor/AI/aiGuest.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

void PreyReaction::calc_() {
#if BOTW_GUEST_LAYOUT
    auto isChild = [this](const char* name) -> u32 {
        botw::GuestLocal<sead::SafeString> key(name);
        return botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr());
    };

    if (isChild(rodataStr<0x10139510u>("")) != 0u || isChild(rodataStr<0x101394e0u>("")) != 0u ||
        isChild(rodataStr<0x101394e8u>("")) != 0u || isChild(rodataStr<0x101394f0u>("")) != 0u) {
        setRootAiFlag(0u);
    }

    if (mStatePad[0] != 0u) {
        mStatePad[0] = 0u;
        return;
    }

    void* const actor = rawPtr(mActor);
    if (botw::global_at<be<u32>, 0x104867bcu>() == 0u) {
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x101394c0u;
    }

    void* enemy_actor = nullptr;
    if (actor != nullptr &&
        virtualCall<u32>(actor, 0xe8u, 0u, botw::guest_to_host<void>(0x104867b8u)) != 0u) {
        enemy_actor = actor;
    }
    void* const reaction_mgr = botw::abi::call<void*>(0x02b62bc8u, actor);
    if (reaction_mgr == nullptr || enemy_actor == nullptr)
        return;

    const s32 state_id = virtualCall<s32>(reaction_mgr, 0x1cu, 7u);
    if (state_id == 0x22 && isChild(rodataStr<0x101394f8u>("")) == 0u) {
        botw::abi::call<void>(0x027f9a70u, this);
        return;
    }

    if (state_id == 0x21 || virtualCall<u32>(enemy_actor, 0xe8u, 150u, 10u) != 0u) {
        if (isChild(rodataStr<0x10139500u>("")) == 1u)
            return;
        aiChangeChildRaw(this, rodataStr<0x10139500u>(""), nullptr);
        return;
    }

    if (virtualCall<u32>(enemy_actor, 0xe8u, 150u, 11u) != 0u) {
        if (isChild(rodataStr<0x10139508u>("")) == 1u)
            return;
        aiChangeChildRaw(this, rodataStr<0x10139508u>(""), nullptr);
        return;
    }

    if ((static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) & (1u << 26)) != 0u)
        return;

    if (botw::abi::call<u32>(0x027f9ad0u, this, state_id) != 0u) {
        botw::abi::call<void>(0x027f9b40u, this);
        return;
    }

    if (isChild(rodataStr<0x101394e8u>("")) != 0u) {
        if (state_id == 0x17)
            aiChangeChildRaw(this, rodataStr<0x10139510u>(""), nullptr);
        return;
    }

    if (isChild(rodataStr<0x101394f0u>("")) != 0u) {
        if (virtualCall<u32>(enemy_actor, 0xe8u, 150u, 3u) == 0u)
            return;
        botw::GuestLocal<LocalStorage<0x684u>> pack_storage;
        botw::abi::call<void>(0x0420cbd8u, pack_storage.ptr(), 0x20u, 0x34u, 0x027fa81cu);
        auto* const pack = reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack_storage.ptr());
        fieldAt<be<u32>>(pack, 0x680u) = 0u;
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10139520u>(""));
        botw::abi::call<void>(0x030ec860u, pack, 0u, key.ptr(), -1);
        aiChangeChildRaw(this, rodataStr<0x101394e8u>(""), pack);
        botw::abi::call<void>(0x0420cd64u, pack, 0x20u, 0x34u, 0x027fa8b8u, 0u, 0u);
        return;
    }

    if (virtualCall<u32>(this, 0x0cu, 34u) == 0u)
        mStatePad[0] = 0u;
#endif
}

bool PreyReaction::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d0c8u, 0x1048d0ccu, 0x10139418u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10139408u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101393f8u>>(type);
}

BOTW_EXPORT(0x027f99d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027f9ba0, &PreyReaction::calc_);
BOTW_EXPORT(0x027fa968, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027fa9a4, &aiPostLeave);
BOTW_EXPORT(0x027fab80, &PreyReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
