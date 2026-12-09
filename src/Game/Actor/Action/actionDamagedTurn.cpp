// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDamagedTurn.h"

namespace uking::action {

void DamagedTurn::loadParams_() {
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mASName_s, "ASName");
}

bool DamagedTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d7cu, 0x10487d78u, 0x1002e528u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002e518u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002e508u>>(type);
}

BOTW_EXPORT(0x0214ed18, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0214f0c4, &DamagedTurn::loadParams_);
BOTW_EXPORT(0x0214f26c, &DamagedTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
