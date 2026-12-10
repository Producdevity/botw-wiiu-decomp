// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerShock.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerShock::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490000u, 0x104910a0u, 0x101d7974u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d7964u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d7954u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d7944u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d7934u>>(type);
}

void PlayerShock::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d798cu), 1u,
                          -1.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    botw::abi::call<void>(0x02d97c40u, detail::ptrOf(mActor));
}

void PlayerShock::calc_() {
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    u16 val_1 = detail::readField<u16>(detail::ptrOf(mActor), 0x1e7c);
    if ((val_1 & 0x20u) != 0u) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02ccfd68, &PlayerShock::enter_);
BOTW_EXPORT(0x02ccfdd4, &PlayerShock::calc_);
BOTW_EXPORT(0x02cd00f8, &PlayerShock::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd0238, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ccfd04, &constructActionWithPad<PlayerShock, 0x101d79a8u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
