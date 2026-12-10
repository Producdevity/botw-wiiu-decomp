// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDisplayWait.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerDisplayWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fedcu, 0x10490f80u, 0x101cd6dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cd6ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cd68cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cd67cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cd66cu>>(type);
}

void PlayerDisplayWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 1u)));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101cd6f4u), 1u,
                          -1.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x16dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x12b0, static_cast<u32>(val_2));
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(1u));
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x12b0);
    if (static_cast<s32>(val_3) != 0x35) {
        if (static_cast<s32>(val_3) != 0x36) {
            if (static_cast<s32>(val_3) != 0x37) {
                return;
            }
            u32 res_4 = botw::abi::call<u32>(0x02d89c14u, detail::ptrOf(mActor));
            if (res_4 != 0) {
                return;
            }
            detail::setFinished(this);
            return;
        } else {
            u32 res_5 = botw::abi::call<u32>(0x02d955e8u, detail::ptrOf(mActor));
            if (res_5 == 0) {
                detail::setFinished(this);
                return;
            } else {
                return;
            }
        }
    } else {
        u32 res_6 = botw::abi::call<u32>(0x02da2328u, detail::ptrOf(mActor));
        if (res_6 == 0) {
            detail::setFinished(this);
            return;
        } else {
            return;
        }
    }
}

BOTW_EXPORT(0x02c853ec, &PlayerDisplayWait::enter_);
BOTW_EXPORT(0x02c85b14, &PlayerDisplayWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c85c54, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c85388, &constructActionWithPad<PlayerDisplayWait, 0x101cd70cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
