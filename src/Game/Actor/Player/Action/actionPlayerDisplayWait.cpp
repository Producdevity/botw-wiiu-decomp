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
    botw::abi::call<void>(0x02c64378u, this, params);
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

void PlayerDisplayWait::calc_() {
    const u32 zero_bits = detail::readGlobal<u32>(0x101cd6f0u);
    void* init_actor = detail::ptrOf(mActor);
    detail::writeField<u32>(init_actor, 0x1ae4, zero_bits);
    detail::writeField<u32>(init_actor, 0x1ae8, zero_bits);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));

    auto dispatch_slot = [this](u32 slot_fn_addr, u32 msg_id_val) {
        void* actor = detail::ptrOf(mActor);
        const u32 slot_idx = botw::abi::call<u32>(slot_fn_addr, actor);
        void* slot_table = detail::vcallAt<void*>(actor, 0xe8, 0x314);
        void* equip_actor = botw::abi::call<void*>(0x033bccd8u, slot_table, slot_idx);
        const auto* rtti =
            sead::RuntimeTypeInfo::TypeNode<0x10486440u, 0x104864a4u, 0x101cd6bcu>::get();
        if (equip_actor == nullptr || detail::vcallAt<u32>(equip_actor, 0xe8, 0x0c, rtti) == 0u)
            return;

        actor = detail::ptrOf(mActor);
        if (detail::readField<u8>(actor, 0x12a8) != 0u) {
            detail::writeField<u8>(actor, 0x12a8, 0u);
            return;
        }

        botw::abi::call<void>(0x0378dce8u, detail::fieldPtr(actor, 0xa44), equip_actor, 0u);
        actor = detail::ptrOf(mActor);
        const u32 arg_val = botw::abi::call<u32>(slot_fn_addr, actor);
        botw::abi::call<void>(0x0294d96cu, actor, detail::globalPtr(0x10549dd0u), arg_val, 0u, 0u,
                              0u, 0u);

        botw::GuestLocal<be<u32>> msg_id(msg_id_val);
        void* actor_cur = detail::ptrOf(mActor);
        botw::abi::call<void>(0x03172a24u, detail::readGlobalPtr(0x1046ce48u), msg_id.ptr(),
                              detail::fieldPtr(actor_cur, 0x2174));
        detail::setFinished(this);
    };

    const s32 mode = detail::readField<s32>(detail::ptrOf(mActor), 0x12b0);
    if (mode == 0x35) {
        dispatch_slot(0x02da588cu, 0x0180001du);
    } else if (mode == 0x36) {
        dispatch_slot(0x02d95b74u, 0x0180001fu);
    } else if (mode == 0x37) {
        dispatch_slot(0x02d8d0e4u, 0x0180001eu);
    }
}

BOTW_EXPORT(0x02c853ec, &PlayerDisplayWait::enter_);
BOTW_EXPORT(0x02c854c4, &PlayerDisplayWait::calc_);
BOTW_EXPORT(0x02c85b14, &PlayerDisplayWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c85c54, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c85388, &constructActionWithPad<PlayerDisplayWait, 0x101cd70cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
