// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiInDemoSelect.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool InDemoSelect::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c6b4u, 0x1048c6b8u, 0x10113320u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10113310u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10113300u>>(type);
}

bool InDemoSelect::init_(sead::Heap* heap) { return true; }

void InDemoSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (botw::abi::call<u32>(0x026d0de0u, this) == 0u) {
        aiChangeChildRaw(this, rodataStr<0x1011335cu>(""), params);
        return;
    }

    const s32 delay_max = *rawPtr(mDemoRetDelayMax_s);
    const s32 min_delay = delay_max > 0 ? 0 : delay_max;
    const s32 max_delay = delay_max < 0 ? 0 : delay_max;
    mDelayMin = min_delay;
    mDelayMax = max_delay;

    s32 chosen = min_delay;
    if (min_delay != max_delay) {
        const u32 span = static_cast<u32>(max_delay) - static_cast<u32>(min_delay);
        chosen = static_cast<s32>(globalRandom()->getU32(span) + static_cast<u32>(min_delay));
    }
    mDelay = static_cast<f32>(chosen);
    mFlag48 = 0u;

    const auto* actor = rawPtr(mActor);
    const u32 state_fc = fieldAt<be<u32>>(actor, 0xfcu);
    const auto* flags_4fc = rawPtr(fieldAt<gptr<const be<u32>>>(actor, 0x4fcu));
    if (state_fc != 0u ||
        (flags_4fc != nullptr && ((static_cast<u32>(*flags_4fc) >> 17u) & 1u) != 0u)) {
        aiChangeChildRaw(this, rodataStr<0x10113350u>(""), params);
        return;
    }

    if (*rawPtr(mOtherDemoNoRun_s)) {
        aiChangeChildRaw(this, rodataStr<0x10113340u>(""), params);
        return;
    }

    aiChangeChildRaw(this, rodataStr<0x1011335cu>(""), params);
}

void InDemoSelect::leave_() {}

void InDemoSelect::loadParams_() {
    getStaticParam(&mDemoRetDelayMax_s, "DemoRetDelayMax");
    getStaticParam(&mOtherDemoNoRun_s, "OtherDemoNoRun");
    getStaticParam(&mForceChangeDemo_s, "ForceChangeDemo");
    getStaticParam(&mDemoFile_s, "DemoFile");
    getStaticParam(&mDemoEntryPoint_s, "DemoEntryPoint");
}

BOTW_EXPORT(0x026d15b0, &InDemoSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026d0d84, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026d0dd8, &InDemoSelect::init_);
BOTW_EXPORT(0x026d0dec, &InDemoSelect::enter_);
BOTW_EXPORT(0x026d1404, &InDemoSelect::leave_);
BOTW_EXPORT(0x026d1408, &InDemoSelect::loadParams_);

} // namespace uking::ai
