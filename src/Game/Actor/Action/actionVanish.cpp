// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionVanish.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Vanish::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ade4u, 0x1048ade8u, 0x100b6b7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487af8u, 0x10487afcu, 0x100b6b6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x100b6b5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100b6b4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b6b3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b6b2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b6b1cu>>(type);
}

bool Vanish::init_(sead::Heap* heap) { return botw::abi::tail_call<bool>(0x0242a610u, this, heap); }

void Vanish::leave_() { botw::abi::tail_call<void>(0x0242a694u, this); }

void Vanish::loadParams_() {
    botw::abi::call<void>(0x0242a698u, this); // base::loadParams_
    getStaticParam(&mDieType_s, "DieType");
    getStaticParam(&mNoDrop_s, "NoDrop");
}

void Vanish::calc_() { botw::abi::tail_call<void>(0x0242a690u, this); }

BOTW_EXPORT(0x02445578, &Vanish::calc_);
BOTW_EXPORT(0x024458c4, &Vanish::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024453b0, &Vanish::init_);
BOTW_EXPORT(0x0244557c, &Vanish::leave_);
BOTW_EXPORT(0x02445580, &Vanish::loadParams_);

BOTW_EXPORT(0x024452e4, &constructActionWithPad<Vanish, 0x100b6c00u, 0x0242a57cu, 0x24u>);

} // namespace uking::action
