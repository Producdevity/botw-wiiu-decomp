// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGelEnemySystemHideChase.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct GelEnemyActorView {
    BOTW_PAD(0x00, 0xfb8);
    be<u8> mStateFlags{};
};
BOTW_CHECK_OFFSET(GelEnemyActorView, mStateFlags, 0xfb8);

} // namespace

bool GelEnemySystemHideChase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048901cu, 0x10489020u, 0x100619f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489014u, 0x10489018u, 0x100619e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048900cu, 0x10489010u, 0x100619d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100619c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100619b8u>>(type);
}

bool GelEnemySystemHideChase::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0241a6e0u, this, heap);
}

void GelEnemySystemHideChase::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0241a6e4u, this, params);
    if (auto* gel = dynamicCastActor<GelEnemyActorView, 0x10486b28u, 0x10486b24u, 0x10061a48u>(
            detail::ptrOf(mActor))) {
        botw::abi::call<void>(0x020338e0u, gel);
        gel->mStateFlags = static_cast<u8>(static_cast<u8>(gel->mStateFlags) | 2u);
    }
}

void GelEnemySystemHideChase::loadParams_() { botw::abi::tail_call<void>(0x0241a758u, this); }

BOTW_EXPORT(0x0224fb68, &GelEnemySystemHideChase::init_);
BOTW_EXPORT(0x0224fb6c, &GelEnemySystemHideChase::enter_);
BOTW_EXPORT(0x0224fd48, &GelEnemySystemHideChase::loadParams_);
BOTW_EXPORT(0x0224fb14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0241a68cu>);
BOTW_EXPORT(0x02250014, &GelEnemySystemHideChase::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0224fab0,
            &constructActionWithPad<GelEnemySystemHideChase, 0x10061a6cu, 0x0241a620u, 0x18u>);

} // namespace uking::action
