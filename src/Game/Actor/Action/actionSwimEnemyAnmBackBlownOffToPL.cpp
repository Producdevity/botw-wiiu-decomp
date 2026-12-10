// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimEnemyAnmBackBlownOffToPL.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SwimEnemyAnmBackBlownOffToPL::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aaa0u, 0x1048aa9cu, 0x100acc08u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aa8cu, 0x1048aa90u, 0x100acbf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aa84u, 0x1048aa88u, 0x100acbe8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100acbd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100acbc8u>>(type);
}

bool SwimEnemyAnmBackBlownOffToPL::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0240dbbcu, this, heap);
}
void SwimEnemyAnmBackBlownOffToPL::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0240dbc0u, this, params);
}
void SwimEnemyAnmBackBlownOffToPL::calc_() { botw::abi::tail_call<void>(0x0240dc98u, this); }
void SwimEnemyAnmBackBlownOffToPL::leave_() { botw::abi::tail_call<void>(0x0240dc9cu, this); }
void SwimEnemyAnmBackBlownOffToPL::loadParams_() { botw::abi::tail_call<void>(0x0240dca0u, this); }

bool SwimEnemyAnmBackBlownOffToPL::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0x34);
    if (val_1 != 0) {
        return ((0u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x0240ee8cu, this);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0240ef00u, this);
        if (res_3 == 0) {
            return ((0u & 0xffu)) != 0;
        }
        return ((1u & 0xffu)) != 0;
    }
}

BOTW_EXPORT(0x0240e74c, &SwimEnemyAnmBackBlownOffToPL::isFinished);
BOTW_EXPORT(0x0240e55c, &SwimEnemyAnmBackBlownOffToPL::init_);
BOTW_EXPORT(0x0240e560, &SwimEnemyAnmBackBlownOffToPL::enter_);
BOTW_EXPORT(0x0240e564, &SwimEnemyAnmBackBlownOffToPL::calc_);
BOTW_EXPORT(0x0240e568, &SwimEnemyAnmBackBlownOffToPL::leave_);
BOTW_EXPORT(0x0240e56c, &SwimEnemyAnmBackBlownOffToPL::loadParams_);
BOTW_EXPORT(0x0240e508, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0240db68u>);
BOTW_EXPORT(0x0240e7b4, &SwimEnemyAnmBackBlownOffToPL::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0240e4a4,
            &constructActionWithPad<SwimEnemyAnmBackBlownOffToPL, 0x100acc2cu, 0x0240dadcu, 0x5cu>);

} // namespace uking::action
