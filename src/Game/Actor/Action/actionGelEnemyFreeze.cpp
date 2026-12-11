// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGelEnemyFreeze.h"

#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct GelEnemyFreezeActorView {
    BOTW_PAD(0x00, 0xfb8);
    be<u8> mStateFlags{};
};
BOTW_CHECK_OFFSET(GelEnemyFreezeActorView, mStateFlags, 0xfb8);

} // namespace

bool GelEnemyFreeze::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489004u, 0x10489008u, 0x10061848u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b40u, 0x10487b44u, 0x10061838u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10061818u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10061808u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100617f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100617e8u>>(type);
}

bool GelEnemyFreeze::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02231b00u, this, heap);
}
void GelEnemyFreeze::calc_() { botw::abi::tail_call<void>(0x02232060u, this); }

void GelEnemyFreeze::leave_() {
    if (auto* gel =
            dynamicCastActor<GelEnemyFreezeActorView, 0x10486b28u, 0x10486b24u, 0x10061888u>(
                detail::ptrOf(mActor))) {
        gel->mStateFlags = static_cast<u8>(static_cast<u8>(gel->mStateFlags) & 0xfcu);
    }
    botw::abi::call<void>(0x022321ecu, this);
}

void GelEnemyFreeze::loadParams_() {
    botw::abi::call<void>(0x02232514u, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0224f614, &GelEnemyFreeze::loadParams_);
BOTW_EXPORT(0x0224f484, &GelEnemyFreeze::init_);
BOTW_EXPORT(0x0224f570, &GelEnemyFreeze::calc_);
BOTW_EXPORT(0x0224f574, &GelEnemyFreeze::leave_);
BOTW_EXPORT(0x0224f430, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022319d8u>);
BOTW_EXPORT(0x0224f930, &GelEnemyFreeze::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
