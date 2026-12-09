// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOctarockBulletLExplode.h"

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

BOTW_EXPORT(0x0233f864, &OctarockBulletLExplode::init_);
BOTW_EXPORT(0x0233f868, &OctarockBulletLExplode::enter_);
BOTW_EXPORT(0x0233f86c, &OctarockBulletLExplode::calc_);
BOTW_EXPORT(0x0233f8d0, &OctarockBulletLExplode::loadParams_);
BOTW_EXPORT(0x0233f810, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021cca40u>);
BOTW_EXPORT(0x0233f9b4, &OctarockBulletLExplode::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0233f7ac,
            &constructActionWithPad<OctarockBulletLExplode, 0x10089190u, 0x021cc944u, 0x3cu>);

} // namespace uking::action
