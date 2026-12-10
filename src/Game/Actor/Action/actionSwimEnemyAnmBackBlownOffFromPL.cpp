// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimEnemyAnmBackBlownOffFromPL.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SwimEnemyAnmBackBlownOffFromPL::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa98u, 0x1048aa94u, 0x100aca94u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aa8cu, 0x1048aa90u, 0x100aca84u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aa84u, 0x1048aa88u, 0x100aca74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aca64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aca54u>>(type);
}

bool SwimEnemyAnmBackBlownOffFromPL::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0240dbbcu, this, heap);
}
void SwimEnemyAnmBackBlownOffFromPL::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0240dbc0u, this, params);
}
void SwimEnemyAnmBackBlownOffFromPL::calc_() { botw::abi::tail_call<void>(0x0240dc98u, this); }
void SwimEnemyAnmBackBlownOffFromPL::leave_() { botw::abi::tail_call<void>(0x0240dc9cu, this); }
void SwimEnemyAnmBackBlownOffFromPL::loadParams_() {
    botw::abi::tail_call<void>(0x0240dca0u, this);
}

bool SwimEnemyAnmBackBlownOffFromPL::isFinished() const {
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

BOTW_EXPORT(0x0240e2fc, &SwimEnemyAnmBackBlownOffFromPL::isFinished);
BOTW_EXPORT(0x0240e108, &SwimEnemyAnmBackBlownOffFromPL::init_);
BOTW_EXPORT(0x0240e10c, &SwimEnemyAnmBackBlownOffFromPL::enter_);
BOTW_EXPORT(0x0240e110, &SwimEnemyAnmBackBlownOffFromPL::calc_);
BOTW_EXPORT(0x0240e114, &SwimEnemyAnmBackBlownOffFromPL::leave_);
BOTW_EXPORT(0x0240e118, &SwimEnemyAnmBackBlownOffFromPL::loadParams_);
BOTW_EXPORT(0x0240e0b4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0240db68u>);
BOTW_EXPORT(0x0240e364, &SwimEnemyAnmBackBlownOffFromPL::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x0240e050,
    &constructActionWithPad<SwimEnemyAnmBackBlownOffFromPL, 0x100acab8u, 0x0240dadcu, 0x5cu>);

} // namespace uking::action
