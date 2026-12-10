// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGoronHeroDescendentAppear.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GoronHeroDescendentAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104891dcu, 0x104891e0u, 0x10066250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10066240u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10066230u>>(type);
}

bool GoronHeroDescendentAppear::oneShot_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x364,
                                static_cast<u32>((val_2 & 0xffffffdfu)));
        return true;
    }
    botw::abi::call<void>(0x0344e880u, res_1, 0u);
    botw::abi::call<void>(0x0344bafcu, res_1);
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x364, static_cast<u32>((val_3 & 0xffffffdfu)));
    return true;
}

BOTW_EXPORT(0x02265d74, &GoronHeroDescendentAppear::oneShot_);
BOTW_EXPORT(0x02265cbc, &constructAction<GoronHeroDescendentAppear, 0x10066268u>);
BOTW_EXPORT(0x02265d20, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02265ed0, &GoronHeroDescendentAppear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
