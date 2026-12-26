// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmUpDownMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AnmUpDownMove::loadParams_() {
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mASName_s, "ASName");
}

bool AnmUpDownMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104875a0u, 0x104875a4u, 0x10019fa4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10019f94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10019f84u>>(type);
}

void AnmUpDownMove::leave_() {
    u32 res_1 =
        botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x30), detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x30), res_1);
}

bool AnmUpDownMove::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

BOTW_EXPORT(0x020d3e14, &AnmUpDownMove::leave_);
BOTW_EXPORT(0x020d40ac, &AnmUpDownMove::isFinished);
BOTW_EXPORT(0x020d3e54, &AnmUpDownMove::loadParams_);
BOTW_EXPORT(0x020d3ff0, &AnmUpDownMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
