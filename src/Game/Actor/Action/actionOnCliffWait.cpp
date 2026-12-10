// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnCliffWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void OnCliffWait::loadParams_() {
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mAngReduceRatio_s, "AngReduceRatio");
    getStaticParam(&mASName_s, "ASName");
}

bool OnCliffWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f4cu, 0x10489f50u, 0x10089af4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10089ae4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10089ad4u>>(type);
}

void OnCliffWait::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 != 0) {
        f32 fval_2 = detail::readField<f32>(detail::ptrOf(mPosReduceRatio_s), 0x0);
        botw::abi::call<void>(0x02b73a54u, res_1, fval_2);
        f32 fval_3 = detail::readField<f32>(detail::ptrOf(mAngReduceRatio_s), 0x0);
        botw::abi::call<void>(0x02b744a0u, res_1, fval_3);
        return;
    }
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_4 == 0) {
        return;
    }
    f32 fval_5 = detail::readField<f32>(detail::ptrOf(mPosReduceRatio_s), 0x0);
    botw::abi::call<void>(0x02b73b54u, val_4, fval_5);
    f32 fval_6 = detail::readField<f32>(detail::ptrOf(mAngReduceRatio_s), 0x0);
    botw::abi::call<void>(0x02b745b4u, val_4, fval_6);
}

BOTW_EXPORT(0x02341698, &OnCliffWait::calc_);
BOTW_EXPORT(0x02341598, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02341794, &OnCliffWait::loadParams_);
BOTW_EXPORT(0x0234191c, &OnCliffWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
