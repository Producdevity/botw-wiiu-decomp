// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyFortressChatCall.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

EnemyFortressChatCall* EnemyFortressChatCall::construct(EnemyFortressChatCall* self,
                                                        const InitArg* arg) {
    if (!self) {
        self = static_cast<EnemyFortressChatCall*>(detail::allocObject(0xb4u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02186470u, self, arg);
    const u32 actor_raw = detail::readField<u32>(self, 0x00);
    detail::writeField<u32>(self, 0x0c, 0x10038e2cu);

    detail::writeField<u8>(self, 0x9c, 0u);
    detail::writeField<u32>(self, 0x94, actor_raw + 0x3d4u);
    detail::writeField<u32>(self, 0xa0, 0x10038dd4u);
    detail::writeField<u32>(self, 0x98, 0x0800009cu);
    detail::writeField<u32>(self, 0xa0, 0x10038e0cu);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0xa4));
    detail::writeField<u32>(self, 0xb0, 0u);
    detail::writeField<u32>(self, 0xb0, 1u);
    botw::abi::call<void>(0x0378dce8u, detail::addOffset(self, 0xa4),
                          detail::readPtr<u8>(self, 0x00), 0u);
    botw::abi::call<void>(0x02022594u);
    detail::writeField<u32>(self, 0xb0, 0u);
    return self;
}

bool EnemyFortressChatCall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488170u, 0x10488174u, 0x10038dfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488168u, 0x1048816cu, 0x10038decu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10038db4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10038da4u>>(type);
}

void EnemyFortressChatCall::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02186788u, this, params);
}
void EnemyFortressChatCall::calc_() { botw::abi::tail_call<void>(0x02186844u, this); }
void EnemyFortressChatCall::leave_() { botw::abi::tail_call<void>(0x0218693cu, this); }
void EnemyFortressChatCall::loadParams_() { botw::abi::tail_call<void>(0x02186940u, this); }

BOTW_EXPORT(0x02184aa4, &EnemyFortressChatCall::construct);
BOTW_EXPORT(0x02184d14, &EnemyFortressChatCall::enter_);
BOTW_EXPORT(0x02184d18, &EnemyFortressChatCall::calc_);
BOTW_EXPORT(0x02184d1c, &EnemyFortressChatCall::leave_);
BOTW_EXPORT(0x02184d20, &EnemyFortressChatCall::loadParams_);
BOTW_EXPORT(0x02185044, &EnemyFortressChatCall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
