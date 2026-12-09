// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmBackMove.h"

namespace uking::action {

void AnmBackMove::loadParams_() {
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mASName_s, "ASName");
}

bool AnmBackMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487508u, 0x1048750cu, 0x10018b7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10018b6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10018b5cu>>(type);
}

BOTW_EXPORT(0x020ccd2c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020cd060, &AnmBackMove::loadParams_);
BOTW_EXPORT(0x020cd1e8, &AnmBackMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
