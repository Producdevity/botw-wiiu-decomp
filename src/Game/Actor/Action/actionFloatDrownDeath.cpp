// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFloatDrownDeath.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void FloatDrownDeath::loadParams_() {
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatSpeed_s, "FloatSpeed");
    getStaticParam(&mASName_s, "ASName");
}

bool FloatDrownDeath::init_(sead::Heap* heap) { return true; }

bool FloatDrownDeath::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488654u, 0x10488658u, 0x10046d48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10046d38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10046d28u>>(type);
}

void FloatDrownDeath::leave_() {
    u32 res_1 =
        botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x20), detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x20), res_1);
}

BOTW_EXPORT(0x021d4574, &FloatDrownDeath::leave_);
BOTW_EXPORT(0x021d45b4, &FloatDrownDeath::loadParams_);

BOTW_EXPORT(0x021d42d8, &FloatDrownDeath::init_);
BOTW_EXPORT(0x021d473c, &FloatDrownDeath::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
