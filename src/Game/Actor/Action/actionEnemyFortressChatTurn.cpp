// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyFortressChatTurn.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const botw::gptr<T>& ptr) noexcept { return ptr.get(); }
#endif

} // namespace

EnemyFortressChatTurn* EnemyFortressChatTurn::construct(EnemyFortressChatTurn* self,
                                                        const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<EnemyFortressChatTurn*>(0x0308e578u, 0xccu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02185148u, self, arg);
    const u32 actor_addr = detail::readField<u32>(self, 0x00);
    self->mTargetActor_d = nullptr;
    detail::writeField<u32>(self, 0x0c, 0x10039548u);

    void* sub_ac = detail::fieldPtr(self, 0xac);
    detail::writeField<u8>(sub_ac, 0x08, 0u);
    detail::writeField<u32>(sub_ac, 0x00, actor_addr + 0x3d4u);
    detail::writeField<u32>(sub_ac, 0x0c, 0x100394e4u);
    detail::writeField<u32>(sub_ac, 0x04, 0x0800009du);
    detail::writeField<u32>(sub_ac, 0x0c, 0x1003951cu);

    void* link = detail::fieldPtr(sub_ac, 0x10);
    botw::abi::call<void>(0x0378dca0u, link);
    detail::writeField<u32>(sub_ac, 0x1c, 0u);
    detail::writeField<u32>(sub_ac, 0x1c, 1u);
    botw::abi::call<void>(0x0378dce8u, link, rawPtr(self->mActor), 0u);
    botw::abi::call<void>(0x02022594u);
    detail::writeField<u32>(sub_ac, 0x1c, 0u);
    return self;
}

bool EnemyFortressChatTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488190u, 0x10488194u, 0x1003950cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488180u, 0x10488184u, 0x100394fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100394d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100394c4u>>(type);
}

void EnemyFortressChatTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0218526cu, this, params);
}
void EnemyFortressChatTurn::leave_() { botw::abi::tail_call<void>(0x02185478u, this); }

void EnemyFortressChatTurn::loadParams_() {
    botw::abi::call<void>(0x0218547cu, this);
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x02187750, &EnemyFortressChatTurn::construct);
BOTW_EXPORT(0x02187a5c, &EnemyFortressChatTurn::loadParams_);
BOTW_EXPORT(0x021879c4, &EnemyFortressChatTurn::enter_);
BOTW_EXPORT(0x02187a58, &EnemyFortressChatTurn::leave_);
BOTW_EXPORT(0x02187ec0, &EnemyFortressChatTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
