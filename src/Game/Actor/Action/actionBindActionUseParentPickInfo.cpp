// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBindActionUseParentPickInfo.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BindActionUseParentPickInfo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a08u, 0x10487a0cu, 0x10025b60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487a00u, 0x10487a04u, 0x10025b50u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879f8u, 0x104879fcu, 0x10025b40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10025b30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10025b20u>>(type);
}

bool BindActionUseParentPickInfo::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0211754cu, this, heap);
}
void BindActionUseParentPickInfo::calc_() { botw::abi::tail_call<void>(0x02117718u, this); }
void BindActionUseParentPickInfo::loadParams_() { botw::abi::tail_call<void>(0x02117804u, this); }

void BindActionUseParentPickInfo::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02117554u, this, params);
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x10c);
    if (res_2 == 0) {
        return;
    }
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x330);
    botw::abi::call<void>(0x037aaa70u, res_2, val_3);
}

BOTW_EXPORT(0x02118258, &BindActionUseParentPickInfo::enter_);
BOTW_EXPORT(0x02118254, &BindActionUseParentPickInfo::init_);
BOTW_EXPORT(0x021182ac, &BindActionUseParentPickInfo::calc_);
BOTW_EXPORT(0x021182ec, &BindActionUseParentPickInfo::loadParams_);
BOTW_EXPORT(0x02118200, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021174c8u>);
BOTW_EXPORT(0x021183cc, &BindActionUseParentPickInfo::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0211819c,
            &constructActionWithPad<BindActionUseParentPickInfo, 0x10025b78u, 0x02117438u, 0x94u>);

} // namespace uking::action
