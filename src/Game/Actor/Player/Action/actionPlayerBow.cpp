// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerBow.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerBow::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe64u, 0x10490ed8u, 0x101c90a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c9098u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c9088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c9078u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c9068u>>(type);
}

void PlayerBow::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 0x20000000u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_2 | 0x10000000u)));
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_3 | 0x8000000u)));
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_4 | 4u)));
    u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_5 | 0x400000u)));
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12fc, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1300, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1304, -1.0f);
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
}

BOTW_EXPORT(0x02c65628, &PlayerBow::enter_);
BOTW_EXPORT(0x02c65c20, &PlayerBow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c65d60, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c655c4, &constructActionWithPad<PlayerBow, 0x101c90dcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
