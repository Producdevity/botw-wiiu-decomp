// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void GanonMove::loadParams_() {
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mMoveAccel_s, "MoveAccel");
    getStaticParam(&mAvoidMoveSpeed_s, "AvoidMoveSpeed");
    getStaticParam(&mAvoidMoveAccel_s, "AvoidMoveAccel");
    getStaticParam(&mIsUpEqualGravity_s, "IsUpEqualGravity");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mIsChangeable_d, "IsChangeable");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mDstPos_d, "DstPos");
}

bool GanonMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488facu, 0x10488fa8u, 0x1005ffb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005ffa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005ff98u>>(type);
}

bool GanonMove::init_(sead::Heap* heap) {
    (void)heap;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x330);
    if (val_1 == 0) {
        detail::writeField<u16>(this, 0x8e, static_cast<u16>(0xffffffffu));
        detail::writeField<u16>(this, 0x8c, static_cast<u16>(0xffffffffu));
        return true;
    } else {
        botw::GuestCString key_2_cs("Head");
        botw::GuestLocal<sead::SafeString> key_2(key_2_cs.cstr());
        botw::abi::call<void>(0x0398863cu, detail::fieldPtr(this, 0x90), val_1, key_2.ptr());
        return true;
    }
}

void GanonMove::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344ae90u, res_1, detail::globalPtr(0x10549dd0u));
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x02244484, &GanonMove::init_);
BOTW_EXPORT(0x0224538c, &GanonMove::leave_);
BOTW_EXPORT(0x022453e8, &GanonMove::loadParams_);

BOTW_EXPORT(0x02245eb4, &GanonMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
