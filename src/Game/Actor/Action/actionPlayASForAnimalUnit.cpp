// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayASForAnimalUnit.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayASForAnimalUnit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487364u, 0x10487368u, 0x1008d7e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x1008d7d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008d7c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008d7b8u>>(type);
}

bool PlayASForAnimalUnit::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021e7c74u, this, heap);
}
void PlayASForAnimalUnit::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021e7c7cu, this, params);
}
void PlayASForAnimalUnit::leave_() { botw::abi::tail_call<void>(0x021e8108u, this); }
void PlayASForAnimalUnit::loadParams_() { botw::abi::tail_call<void>(0x021e810cu, this); }

BOTW_EXPORT(0x023572e4, &PlayASForAnimalUnit::init_);
BOTW_EXPORT(0x023572e8, &PlayASForAnimalUnit::enter_);
BOTW_EXPORT(0x02357394, &PlayASForAnimalUnit::leave_);
BOTW_EXPORT(0x02357398, &PlayASForAnimalUnit::loadParams_);
BOTW_EXPORT(0x02357290, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021e7c20u>);
BOTW_EXPORT(0x0235747c, &PlayASForAnimalUnit::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0235722c,
            &constructActionWithPad<PlayASForAnimalUnit, 0x1008d800u, 0x021e7b34u, 0x24u>);

} // namespace uking::action
