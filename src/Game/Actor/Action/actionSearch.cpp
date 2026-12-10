// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSearch.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool Search::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a40cu, 0x1048a410u, 0x10098818u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x10098808u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100987f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100987e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100987d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100987c8u>>(type);
}

void Search::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mNoChangeTime_s, "NoChangeTime");
}

void Search::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10098830u), 0u, 0u, 0u, -1.0f);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mActor), 0x26c);
    botw::abi::call<void>(0x03713060u, val_1, 9u, fval_2);
    botw::abi::call<void>(0x02345624u, this);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mNoChangeTime_s), 0x0);
    detail::writeField<f32>(this, 0x1c, fval_3);
}

void Search::calc_() {
    botw::abi::call<void>(0x0234565cu, this);
    f32 fval_1 = detail::readField<f32>(this, 0x1c);
    if (fval_1 > 0.0f) {
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x1c), -1.0f);
        return;
    }
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02399398, &Search::enter_);
BOTW_EXPORT(0x0239941c, &Search::calc_);
BOTW_EXPORT(0x0239960c, &Search::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0239978c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0239948c, &Search::loadParams_);

} // namespace uking::action
