// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseLoopTarget.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void HorseLoopTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
#if BOTW_GUEST_LAYOUT
    if (static_cast<s32>(fieldAt<be<s32>>(this, 0x2cu)) > 0) {
        u32 free_head = static_cast<u32>(fieldAt<be<u32>>(this, 0x38u));
        const u32 arr = static_cast<u32>(fieldAt<be<u32>>(this, 0x34u));
        s32 idx = 0;
        do {
            const u32 node_ea = static_cast<u32>(
                *botw::guest_to_host<const be<u32>>(arr + static_cast<u32>(idx) * 4u));
            *botw::guest_to_host<be<u32>>(node_ea) = free_head;
            free_head = node_ea;
            fieldAt<be<u32>>(this, 0x38u) = free_head;
            ++idx;
        } while (idx < static_cast<s32>(fieldAt<be<s32>>(this, 0x2cu)));
    }
    fieldAt<be<s32>>(this, 0x2cu) = 0;
    fieldAt<be<u32>>(this, 0xe0u) = 0u;
    fieldAt<be<u32>>(this, 0xe4u) = 1u;
#endif
    botw::abi::call<void>(0x03894804u, this);
    if (void* sub = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u)) {
#if BOTW_GUEST_LAYOUT
        const f32 val = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x1032e148u));
#else
        const f32 val = 0.0f;
#endif
        botw::abi::call<void>(0x03467794u, sub, val);
        const f32 prod = static_cast<f32>(fieldAt<be<f32>>(sub, 0x25cu)) *
                         static_cast<f32>(fieldAt<be<f32>>(sub, 0x260u));
        botw::abi::call<void>(0x03467784u, sub, prod);
    }
    aiChangeChildRaw(this, rodataStr<0x1032e14cu>(""), nullptr);
}

void HorseLoopTarget::loadParams_() {
    getStaticParam(&mTargetName_s, "TargetName");
    getStaticParam(&mIsFlip_s, "IsFlip");
}

bool HorseLoopTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901c0u, 0x10492d28u, 0x1032e134u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1032e124u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1032e114u>>(type);
}

BOTW_EXPORT(0x03894970, &HorseLoopTarget::enter_);
BOTW_EXPORT(0x03894df4, &HorseLoopTarget::loadParams_);

BOTW_EXPORT(0x038950d0, &HorseLoopTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0389518c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
