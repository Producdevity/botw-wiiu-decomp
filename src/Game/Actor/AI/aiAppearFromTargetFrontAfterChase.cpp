#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiAppearFromTargetFrontAfterChase.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void AppearFromTargetFrontAfterChase::calc_() {
    ActionBase* child = vcallGetCurrentChild();
    bool trigger_appear = false;
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x100cbd48u>(""));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 0u)
            trigger_appear = true;
    }
    if (trigger_appear) {
        botw::abi::call<void>(0x024e1e10u, this);
        return;
    }

    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x100cbd5cu>(""));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 0u) {
            botw::abi::call<void>(0x02953114u, rawPtr(mActor), 0u);
            botw::abi::call<void>(0x024e0bfcu, this);
            return;
        }
    }

    ActionBase* child_next = vcallGetCurrentChild();
    bool update_chase = false;
    if (aiIsChildChangeable(child_next)) {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x100cbd48u>(""));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 0u)
            update_chase = true;
    }
    if (update_chase) {
        void* actor = rawPtr(mActor);
        botw::abi::call<void>(0x02953114u, actor, 0u);
        const void* target_pos = botw::abi::call<const void*>(0x0294e940u, actor);
        botw::GuestLocal<sead::Vector3f> pos;
        for (u32 i = 0; i < 3u; ++i)
            fieldAt<be<u32>>(pos.ptr(), i * 4u) = fieldAt<be<u32>>(target_pos, i * 4u);

        ActionBase* cur = vcallGetCurrentChild();
        botw::GuestLocal<sead::SafeString> var_name(rodataStr<0x100cbd50u>("TargetPos"));
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter{};
        setter->delta = 0;
        setter->index = -1;
        setter->fn_or_vptr_off = 0x024e263cu;
        cur->setDynamicParamImpl<0x024e27f0u>(pos.ptr(), var_name.ptr(), setter.ptr());

        if (botw::abi::call<u32>(0x024e1edcu, this, pos.ptr()) != 0u)
            botw::abi::call<void>(0x024e1e10u, this);
        return;
    }

    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x100cbd6cu>(""));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) == 0u) {
            botw::abi::call<void>(0x024e0bfcu, this);
            return;
        }
    }

    const f32 threshold = static_cast<f32>(botw::global_at<be<f32>, 0x100cbd44u>());
    if (static_cast<f32>(fieldAt<be<f32>>(this, 0x54u)) > threshold) {
        botw::abi::call<void>(0x037924b4u, reinterpret_cast<u8*>(this) + 0x54u);
        if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x54u)) > threshold)) {
            void* actor = rawPtr(mActor);
            botw::abi::call<void>(0x0339bd58u, actor);
            botw::abi::call<void>(0x02c1a75cu, actor);
            auto* flags = &actorView(rawPtr(mActor))->mActorFlags2;
            *flags = static_cast<u32>(*flags) & ~0x20u;
            auto* xlink = rawPtr(actorState(rawPtr(mActor))->mXLink);
            xlink->mFlags = static_cast<u32>(xlink->mFlags) | 0x80000u;
            botw::abi::call<void>(0x02953114u, rawPtr(mActor), 1u);
        }
    }

    ActionBase* cur = vcallGetCurrentChild();
    void* target_pos = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
    botw::GuestLocal<sead::SafeString> var_name(rodataStr<0x100cbd50u>("TargetPos"));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter{};
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x024e263cu;
    cur->setDynamicParamImpl<0x024e27f0u>(target_pos, var_name.ptr(), setter.ptr());

    ActionBase* cur_after = vcallGetCurrentChild();
    if (aiIsChildFinished(cur_after) || aiIsChildFailed(cur_after))
        aiSetFinished(this);
}

void AppearFromTargetFrontAfterChase::leave_() {
    botw::abi::call<void>(0x0339bd58u, rawPtr(mActor));
    botw::abi::call<void>(0x02c1a75cu, rawPtr(mActor));
    auto* flags = &actorView(rawPtr(mActor))->mActorFlags2;
    *flags = static_cast<u32>(*flags) & ~0x20u;
    auto* xlink = rawPtr(actorState(rawPtr(mActor))->mXLink);
    xlink->mFlags = static_cast<u32>(xlink->mFlags) | 0x80000u;
    botw::abi::call<void>(0x02953114u, rawPtr(mActor), 1u);
    botw::abi::call<void>(0x024e1094u, this);
}

bool AppearFromTargetFrontAfterChase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b37cu, 0x1048b378u, 0x100cbd08u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b36cu, 0x1048b368u, 0x100cbcf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cbce8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cbcd8u>>(type);
}

BOTW_EXPORT(0x024e1db8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024df7dcu>);
BOTW_EXPORT(0x024e1f8c, &AppearFromTargetFrontAfterChase::calc_);
BOTW_EXPORT(0x024e24a4, &AppearFromTargetFrontAfterChase::leave_);
BOTW_EXPORT(0x024e293c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024e2978, &aiPostLeave);
BOTW_EXPORT(0x024e2994, &AppearFromTargetFrontAfterChase::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
