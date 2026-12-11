// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossPreNormalWarp.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct LastBossWarpActorView {
    BOTW_PAD(0x00, 0x364);
    be<u32> mFlags364{};
    BOTW_PAD(0x368, 0xb24);
    be<u32> mEffectHandleHi{};
    be<u32> mEffectHandleLo{};
};
BOTW_CHECK_OFFSET(LastBossWarpActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(LastBossWarpActorView, mEffectHandleHi, 0xe8c);
BOTW_CHECK_OFFSET(LastBossWarpActorView, mEffectHandleLo, 0xe90);

} // namespace

void LastBossPreNormalWarp::loadParams_() {
    getStaticParam(&mPreWarpWaitTime_s, "PreWarpWaitTime");
    getStaticParam(&mPosReduce_s, "PosReduce");
    getStaticParam(&mIsDeleteEffect_s, "IsDeleteEffect");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mIsPartsWarpEffectSync_d, "IsPartsWarpEffectSync");
}

bool LastBossPreNormalWarp::init_(sead::Heap* heap) { return true; }

void LastBossPreNormalWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 wait_time = static_cast<f32>(*detail::ptrOf(mPreWarpWaitTime_s));
    const f32 f31 = detail::readGlobal<f32>(0x100780c8u);
    mWaitTimer = wait_time;
    mField30 = f31;
    mWaitTimerInit = wait_time;

    auto* model = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (model == nullptr) {
        detail::setFailed(this);
        return;
    }

    const s32 mode = botw::abi::call<s32>(0x0344a464u, model);
    if (mode != 3) {
        botw::GuestLocal<be<s32>> new_mode(3);
        botw::abi::call<void>(0x0344a898u, model, new_mode.ptr());
    }

    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr<const char>(0x100780ccu), 1, 0, 0,
                          f31);

    auto* actor = reinterpret_cast<LastBossWarpActorView*>(detail::ptrOf(mActor));
    const f32 f0 = detail::readGlobal<f32>(0x100780c4u);
    mFlag44 = 0;
    mField40 = f0;
    mFlag46 = 0;
    mField38 = f0;
    mFlag45 = static_cast<u8>((static_cast<u32>(actor->mFlags364) >> 5) & 1u);
    mField34 = f0;
    mField3c = f31;

    auto* rtti_guard = detail::globalPtr<be<u32>>(0x10488f34u);
    auto* rtti_slot = detail::globalPtr<be<u32>>(0x10488f38u);
    if (static_cast<u32>(*rtti_guard) == 0u) {
        *rtti_guard = 1u;
        *rtti_slot = 0x10078098u;
    }
    if (actor != nullptr && detail::vcallAt<u32>(actor, 0xe8, 0x0c, rtti_slot) != 0u) {
        const u64 handle =
            botw::abi::call<u64>(0x031abb78u, actor, detail::globalPtr<const char>(0x100780d4u));
        actor->mEffectHandleHi = static_cast<u32>(handle >> 32);
        actor->mEffectHandleLo = static_cast<u32>(handle & 0xffffffffu);
    }
}

void LastBossPreNormalWarp::leave_() {}

bool LastBossPreNormalWarp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898fcu, 0x10489900u, 0x10078048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10078038u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10078028u>>(type);
}

BOTW_EXPORT(0x022da958, &LastBossPreNormalWarp::loadParams_);

BOTW_EXPORT(0x022da2c0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022da314, &LastBossPreNormalWarp::init_);
BOTW_EXPORT(0x022da31c, &LastBossPreNormalWarp::enter_);
BOTW_EXPORT(0x022da954, &LastBossPreNormalWarp::leave_);
BOTW_EXPORT(0x022db270, &LastBossPreNormalWarp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
