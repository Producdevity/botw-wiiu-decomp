// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBasicSignalEnemyForceNotice.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool BasicSignalEnemyForceNotice::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048788cu, 0x10487890u, 0x10021f48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487874u, 0x10487878u, 0x10021ef8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10021ee8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10021ed8u>>(type);
}

bool BasicSignalEnemyForceNotice::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02106fc4u, this, heap);
}
void BasicSignalEnemyForceNotice::calc_() { botw::abi::tail_call<void>(0x02107000u, this); }
void BasicSignalEnemyForceNotice::leave_() { botw::abi::tail_call<void>(0x021070c0u, this); }

void BasicSignalEnemyForceNotice::loadParams_() {
    botw::abi::call<void>(0x021070c4u, this);
    getStaticParam(&mInterval_s, "Interval");
}

void BasicSignalEnemyForceNotice::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02106fccu, this);
    detail::writeField<f32>(this, 0x5c, 0.0f);
}

BOTW_EXPORT(0x02106984, &BasicSignalEnemyForceNotice::enter_);
BOTW_EXPORT(0x021069c4, &BasicSignalEnemyForceNotice::loadParams_);
BOTW_EXPORT(0x02106980, &BasicSignalEnemyForceNotice::init_);
BOTW_EXPORT(0x021069bc, &BasicSignalEnemyForceNotice::calc_);
BOTW_EXPORT(0x021069c0, &BasicSignalEnemyForceNotice::leave_);
BOTW_EXPORT(0x02106e00, &BasicSignalEnemyForceNotice::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
