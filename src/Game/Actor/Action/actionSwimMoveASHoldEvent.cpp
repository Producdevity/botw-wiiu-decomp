// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimMoveASHoldEvent.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SwimMoveASHoldEvent::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aab4u, 0x1048aab8u, 0x100ad274u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489f20u, 0x10489f1cu, 0x100ad264u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100ad254u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ad244u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ad234u>>(type);
}

void SwimMoveASHoldEvent::loadParams_() {
    botw::abi::call<void>(0x02410df0u, this);
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mASName_s, "ASName");
}

void SwimMoveASHoldEvent::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x024104b8u, this);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0xa0);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, 0u, -1.0f);
    detail::writeField<f32>(this, 0xa8, -10.0f);
}

BOTW_EXPORT(0x0240fe88, &SwimMoveASHoldEvent::enter_);
BOTW_EXPORT(0x0240fef4, &SwimMoveASHoldEvent::loadParams_);
BOTW_EXPORT(0x02410268, &SwimMoveASHoldEvent::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
