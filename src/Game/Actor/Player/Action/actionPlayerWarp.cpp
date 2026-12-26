// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWarp.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerWarp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900c4u, 0x10491168u, 0x101dd344u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dd334u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dd324u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dd314u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dd304u>>(type);
}

void PlayerWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101dd35cu), 1u,
                          -1.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
}

void PlayerWarp::calc_() {
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    u32 res_2 = botw::abi::call<u32>(0x0370e3bcu, val_1, 0x0u, 0x0u);
    if (res_2 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02cf7e94, &PlayerWarp::enter_);
BOTW_EXPORT(0x02cf7ef0, &PlayerWarp::calc_);
BOTW_EXPORT(0x02cf8220, &PlayerWarp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf8360, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cf7e30, &constructActionWithPad<PlayerWarp, 0x101dd374u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
