// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerStepMove.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerStepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049004cu, 0x104910e8u, 0x101d98ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d98dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d98ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d98bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d98acu>>(type);
}

void PlayerStepMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 2u);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x8000000u);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 4u);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x200000u);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x800u);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 8u);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d9900u), 1u,
                          detail::readGlobal<f32>(0x101d98fcu));
    void* model = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!model) {
        return;
    }
    botw::GuestLocal<be<u32>> kind(3u);
    botw::abi::call<void>(0x0344a898u, model, kind.ptr());
    botw::abi::call<void>(0x0344f174u, model, 0u, 1u);
}

bool PlayerStepMove::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cdd078, &PlayerStepMove::enter_);
BOTW_EXPORT(0x02cddc48, &PlayerStepMove::isChangeable);
BOTW_EXPORT(0x02cddab4, &PlayerStepMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cddbf4, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cdd014, &constructActionWithPad<PlayerStepMove, 0x101d9928u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
