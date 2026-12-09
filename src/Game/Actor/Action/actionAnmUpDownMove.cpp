// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmUpDownMove.h"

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

BOTW_EXPORT(0x020d3e54, &AnmUpDownMove::loadParams_);
BOTW_EXPORT(0x020d3ff0, &AnmUpDownMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
