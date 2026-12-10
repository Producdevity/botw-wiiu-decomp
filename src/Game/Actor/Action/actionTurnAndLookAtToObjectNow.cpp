// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTurnAndLookAtToObjectNow.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool TurnAndLookAtToObjectNow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad48u, 0x1048ad44u, 0x100b417cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104899acu, 0x104899b0u, 0x100b416cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104899a4u, 0x104899a8u, 0x100b414cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x100b413cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b410cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b40fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b40ecu>>(type);
}

bool TurnAndLookAtToObjectNow::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022e78a0u, this, heap);
}

void TurnAndLookAtToObjectNow::loadParams_() {
    botw::abi::call<void>(0x022e78a4u, this);
    getDynamicParam(&mIsConfront_d, "IsConfront");
}

void TurnAndLookAtToObjectNow::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x02431a90, &TurnAndLookAtToObjectNow::leave_);
BOTW_EXPORT(0x02431ac8, &TurnAndLookAtToObjectNow::loadParams_);
BOTW_EXPORT(0x0243171c, &TurnAndLookAtToObjectNow::init_);
BOTW_EXPORT(0x024316c8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e764cu>);
BOTW_EXPORT(0x02432560, &TurnAndLookAtToObjectNow::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
