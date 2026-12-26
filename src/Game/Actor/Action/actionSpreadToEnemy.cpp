// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSpreadToEnemy.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

SpreadToEnemy* SpreadToEnemy::construct(SpreadToEnemy* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<SpreadToEnemy*>(detail::allocObject(0x6cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02344874u, self, arg);
#if BOTW_GUEST_LAYOUT
    detail::writeGuestPtr(self, 0xc, 0x100a7ef0u);
    self->mSpreadDist_s = nullptr;

    const u32 actor = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0x28, actor + 0x3d4u);
    detail::writeField<u32>(self, 0x2c, 0x08000006u);
    detail::writeField<u8>(self, 0x30, 0u);
    detail::writeGuestPtr(self, 0x34, 0x100a7eb4u);

    botw::abi::call<void>(0x0378dca0u, detail::fieldPtr(self, 0x38));
    botw::abi::call<void>(0x0378dca0u, detail::fieldPtr(self, 0x44));
    detail::writeField<u32>(self, 0x50, 0x7fffffffu);
    detail::writeField<u32>(self, 0x54, 0u);
    *detail::fieldPtr<sead::Vector3f>(self, 0x58) = sead::Vector3f::zero();
    detail::writeField<u8>(self, 0x64, 0u);
    detail::writeField<u32>(self, 0x68, 0u);
#endif
    return self;
}

bool SpreadToEnemy::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a900u, 0x1048a904u, 0x100a7eccu>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100a7e7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100a7e6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100a7e5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a7e4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a7e3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a7e2cu>>(type);
}

void SpreadToEnemy::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02344914u, this, params);
}
void SpreadToEnemy::calc_() { botw::abi::tail_call<void>(0x0234498cu, this); }
void SpreadToEnemy::leave_() { botw::abi::tail_call<void>(0x02344990u, this); }

void SpreadToEnemy::loadParams_() {
    botw::abi::call<void>(0x02344994u, this);
    getStaticParam(&mSpreadDist_s, "SpreadDist");
}

bool SpreadToEnemy::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x023edc34, &SpreadToEnemy::construct);
BOTW_EXPORT(0x023edf94, &SpreadToEnemy::isFinished);
BOTW_EXPORT(0x023ede50, &SpreadToEnemy::loadParams_);
BOTW_EXPORT(0x023ede44, &SpreadToEnemy::enter_);
BOTW_EXPORT(0x023ede48, &SpreadToEnemy::calc_);
BOTW_EXPORT(0x023ede4c, &SpreadToEnemy::leave_);
BOTW_EXPORT(0x023edfe4, &SpreadToEnemy::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
