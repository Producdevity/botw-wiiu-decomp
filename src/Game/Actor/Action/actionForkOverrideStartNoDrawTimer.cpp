// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkOverrideStartNoDrawTimer.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkOverrideStartNoDrawTimer::loadParams_() { getStaticParam(&mTime_s, "Time"); }

bool ForkOverrideStartNoDrawTimer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d28u, 0x10488d2cu, 0x10057fdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10057fccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10057fbcu>>(type);
}

void ForkOverrideStartNoDrawTimer::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
    u32 res_2 = botw::abi::call<u32>(0x030ea2f4u, this);
    if (res_2 == 0) {
        return;
    }
    auto* gval_3 = detail::readGlobalPtr(0x104867bcu);
    if (gval_3 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867b8u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        f32 fval_5 = detail::readField<f32>(detail::ptrOf(mTime_s), 0x0);
        botw::abi::call<void>(0x020188acu, detail::ptrOf(mActor), fval_5);
        return;
    } else {
        detail::writeGlobal<u32>(0x104867bcu, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104867b8u, static_cast<u32>(0x1005801cu));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_6 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867b8u));
        if (res_6 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        f32 fval_7 = detail::readField<f32>(detail::ptrOf(mTime_s), 0x0);
        botw::abi::call<void>(0x020188acu, detail::ptrOf(mActor), fval_7);
        return;
    }
}

BOTW_EXPORT(0x0221a5b4, &ForkOverrideStartNoDrawTimer::enter_);
BOTW_EXPORT(0x0221a4ec, &constructAction<ForkOverrideStartNoDrawTimer, 0x10058048u>);
BOTW_EXPORT(0x0221a558, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0221a670, &ForkOverrideStartNoDrawTimer::loadParams_);
BOTW_EXPORT(0x0221a978, &ForkOverrideStartNoDrawTimer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
