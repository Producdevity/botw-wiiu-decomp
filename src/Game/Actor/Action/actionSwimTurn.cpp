// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimTurn.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SwimTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aaf4u, 0x1048aaf8u, 0x100add84u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aaecu, 0x1048aaf0u, 0x100add74u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aad8u, 0x1048aad4u, 0x100add64u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100add54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100add44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100add34u>>(type);
}

bool SwimTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02413dccu, this, heap);
}
void SwimTurn::calc_() { botw::abi::tail_call<void>(0x02413dd4u, this); }
void SwimTurn::leave_() { botw::abi::tail_call<void>(0x02414138u, this); }

void SwimTurn::loadParams_() {
    botw::abi::call<void>(0x0241413cu, this);
    getStaticParam(&mASName_s, "ASName");
}

void SwimTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02413dd0u, this);
    void* ptr_1 = detail::readPtr(this, 0xa8);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) != static_cast<u32>(gval_2)) {
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(this, 0xa8);
    botw::abi::call<void>(0x037946f0u, this, val_4, 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x02413980, &SwimTurn::enter_);
BOTW_EXPORT(0x02413a00, &SwimTurn::loadParams_);
BOTW_EXPORT(0x0241397c, &SwimTurn::init_);
BOTW_EXPORT(0x024139f8, &SwimTurn::calc_);
BOTW_EXPORT(0x024139fc, &SwimTurn::leave_);
BOTW_EXPORT(0x02413b1c, &SwimTurn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02413c9c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02413d78u>);

} // namespace uking::action
