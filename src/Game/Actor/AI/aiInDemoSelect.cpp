// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiInDemoSelect.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

void rollInDemoDelay(be<f32>& delay, be<u8>& flag, s32 min_delay, s32 max_delay) {
    s32 chosen = min_delay;
    if (min_delay != max_delay) {
        const u32 span = static_cast<u32>(max_delay) - static_cast<u32>(min_delay);
        chosen = static_cast<s32>(globalRandom()->getU32(span) + static_cast<u32>(min_delay));
    }
    delay = static_cast<f32>(chosen);
    flag = 0u;
}

void tickInDemoDelay(InDemoSelect* self, be<f32>& delay, be<u8>& flag) {
    const f32 threshold = static_cast<f32>(botw::global_at<const be<f32>, 0x10113330u>());
    if (static_cast<u8>(flag) == 0u) {
        flag = 1u;
    } else {
        const f32 step = static_cast<f32>(botw::global_at<const be<f32>, 0x1011336cu>());
        botw::abi::call<void>(0x0379241cu, &delay, step);
    }
    if (static_cast<f32>(delay) < threshold) {
        aiChangeChildRaw(self, rodataStr<0x1011338cu>(""), nullptr);
    }
}

bool isActorInDemoOrFlag17(const void* actor) {
    const u32 state_fc = fieldAt<be<u32>>(actor, 0xfcu);
    if (state_fc != 0u)
        return true;
    const auto* flags_4fc = rawPtr(fieldAt<gptr<const be<u32>>>(actor, 0x4fcu));
    return flags_4fc != nullptr && ((static_cast<u32>(*flags_4fc) >> 17u) & 1u) != 0u;
}

} // namespace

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

void InDemoSelect::calc_() {
    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsChildFinished(child))
            setFinished();
        else
            setFailed();
        return;
    }

    if (!*rawPtr(mForceChangeDemo_s) && !aiIsChildChangeable(child))
        return;

    if (aiIsCurrentChildRaw(this, rodataStr<0x10113380u>(""))) {
        if (botw::abi::call<u32>(0x026d0de0u, this) == 0u) {
            tickInDemoDelay(this, mDelay, mFlag48);
            return;
        }
        rollInDemoDelay(mDelay, mFlag48, static_cast<s32>(mDelayMin), static_cast<s32>(mDelayMax));
        if (isActorInDemoOrFlag17(rawPtr(mActor)))
            return;
        if (*rawPtr(mOtherDemoNoRun_s))
            aiChangeChildRaw(this, rodataStr<0x10113370u>(""), nullptr);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x10113370u>(""))) {
        if (botw::abi::call<u32>(0x026d0de0u, this) == 0u) {
            tickInDemoDelay(this, mDelay, mFlag48);
            return;
        }
        rollInDemoDelay(mDelay, mFlag48, static_cast<s32>(mDelayMin), static_cast<s32>(mDelayMax));
        if (isActorInDemoOrFlag17(rawPtr(mActor)))
            aiChangeChildRaw(this, rodataStr<0x10113380u>(""), nullptr);
        return;
    }

    if (botw::abi::call<u32>(0x026d0de0u, this) == 0u)
        return;

    rollInDemoDelay(mDelay, mFlag48, static_cast<s32>(mDelayMin), static_cast<s32>(mDelayMax));
    if (!isActorInDemoOrFlag17(rawPtr(mActor)) && *rawPtr(mOtherDemoNoRun_s))
        aiChangeChildRaw(this, rodataStr<0x10113370u>(""), nullptr);
    else
        aiChangeChildRaw(this, rodataStr<0x10113380u>(""), nullptr);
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
BOTW_EXPORT(0x026d0f78, &InDemoSelect::calc_);
BOTW_EXPORT(0x026d1404, &InDemoSelect::leave_);
BOTW_EXPORT(0x026d1408, &InDemoSelect::loadParams_);

} // namespace uking::ai
