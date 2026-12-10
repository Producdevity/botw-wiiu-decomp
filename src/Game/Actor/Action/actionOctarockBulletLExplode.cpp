// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOctarockBulletLExplode.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool OctarockBulletLExplode::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f0cu, 0x10489f10u, 0x10089178u>,
        sead::RuntimeTypeInfo::TypeNode<0x104880c0u, 0x104880c4u, 0x10089168u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10089158u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10089148u>>(type);
}

bool OctarockBulletLExplode::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021ccac8u, this, heap);
}
void OctarockBulletLExplode::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021ccbd8u, this, params);
}
void OctarockBulletLExplode::calc_() { botw::abi::tail_call<void>(0x021cccd8u, this); }
void OctarockBulletLExplode::loadParams_() { botw::abi::tail_call<void>(0x021ccea8u, this); }

void OctarockBulletLExplode::leave_() {
    botw::abi::call<void>(0x021cce40u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x330);
    if (val_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x1c);
    if (val_2 == 0) {
        const u8 gval_3 = detail::readGlobal<u8>(0x00000012u);
        detail::writeGlobal<u8>(0x00000012u, static_cast<u8>((gval_3 | 0x20u)));
        return;
    } else {
        void* ptr_4 = detail::readPtr(detail::globalPtr(val_1), 0x24);
        u32 val_5 = detail::readField<u32>(ptr_4, 0x0);
        u8 val_6 = detail::readField<u8>(detail::globalPtr(val_5), 0x12);
        detail::writeField<u8>(detail::globalPtr(val_5), 0x12, static_cast<u8>((val_6 | 0x20u)));
        return;
    }
}

BOTW_EXPORT(0x0233f870, &OctarockBulletLExplode::leave_);
BOTW_EXPORT(0x0233f864, &OctarockBulletLExplode::init_);
BOTW_EXPORT(0x0233f868, &OctarockBulletLExplode::enter_);
BOTW_EXPORT(0x0233f86c, &OctarockBulletLExplode::calc_);
BOTW_EXPORT(0x0233f8d0, &OctarockBulletLExplode::loadParams_);
BOTW_EXPORT(0x0233f810, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021cca40u>);
BOTW_EXPORT(0x0233f9b4, &OctarockBulletLExplode::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0233f7ac,
            &constructActionWithPad<OctarockBulletLExplode, 0x10089190u, 0x021cc944u, 0x3cu>);

} // namespace uking::action
