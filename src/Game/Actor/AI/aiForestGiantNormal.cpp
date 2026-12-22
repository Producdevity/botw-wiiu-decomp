// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiForestGiantNormal.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ForestGiantNormal::loadParams_() {
    botw::abi::call<void>(0x025c6c6cu, this); // uking::ai::EnemyNormal::loadParams_
    getStaticParam(&mSleepingHearAwnRatio_s, "SleepingHearAwnRatio");
}

bool ForestGiantNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025c2384u, this, heap);
}

void ForestGiantNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<s32>>(this, 0x2B4u) = 120;
    fieldAt<be<s32>>(this, 0x2B0u) = 120;
    fieldAt<be<f32>>(this, 0x2ACu) = 0.0f;
    botw::abi::call<void>(0x025c2408u, this, params);
    fieldAt<u8>(this, 0x2A8u) = 0;
}

void ForestGiantNormal::leave_() { botw::abi::call<void>(0x025c6c00u, this); }

bool ForestGiantNormal::handleMessage_(const ksys::Message& msg) {
    if (msgType(msg) == 0x03000015u) {
#if BOTW_GUEST_LAYOUT
        fieldAt<u8>(this, 0x2A8u) = 0u;
#endif
        return false;
    }
    if (msgType(msg) == 0x03000016u) {
#if BOTW_GUEST_LAYOUT
        fieldAt<u8>(this, 0x2A8u) = 1u;
#endif
        return false;
    }
    return botw::abi::call<bool>(0x025c6f80u, this, &msg);
}

bool ForestGiantNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c01cu, 0x1048c020u, 0x100f9020u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x100f9000u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f8ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f8fe0u>>(type);
}

BOTW_EXPORT(0x02620d90, &ForestGiantNormal::loadParams_);

BOTW_EXPORT(0x0262071c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025c21d0u>);
BOTW_EXPORT(0x02620770, &ForestGiantNormal::init_);
BOTW_EXPORT(0x02620774, &ForestGiantNormal::enter_);
BOTW_EXPORT(0x02620d8c, &ForestGiantNormal::leave_);
BOTW_EXPORT(0x02620f48, &ForestGiantNormal::handleMessage_);
BOTW_EXPORT(0x0262161c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02621680, &ForestGiantNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
