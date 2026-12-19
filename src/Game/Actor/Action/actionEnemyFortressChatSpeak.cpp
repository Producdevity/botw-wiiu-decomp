// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyFortressChatSpeak.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void initLockedMessageSlot(void* base, s32 offset, u32 actor_addr, u32 msg_id, u32 vtable) {
    void* slot = detail::addOffset(base, offset);
    detail::writeField<u32>(slot, 0x0, actor_addr + 0x3d4u);
    detail::writeField<u32>(slot, 0x4, msg_id);
    detail::writeField<u8>(slot, 0x8, 0u);
    detail::writeGuestPtr(slot, 0x0c, vtable);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(slot, 0x10));
    detail::writeField<u32>(slot, 0x1c, 0u);
    detail::writeField<u32>(slot, 0x1c, 1u);
    botw::abi::call<void>(0x0378dce8u, detail::addOffset(slot, 0x10), detail::globalPtr(actor_addr),
                          0u);
    botw::abi::call<void>(0x02022594u);
    detail::writeField<u32>(slot, 0x1c, 0u);
}

} // namespace

EnemyFortressChatSpeak* EnemyFortressChatSpeak::construct(EnemyFortressChatSpeak* self,
                                                          const InitArg* arg) {
    if (!self) {
        self = static_cast<EnemyFortressChatSpeak*>(detail::allocObject(0x108u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02186470u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1003919cu);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    initLockedMessageSlot(self, 0x94, actor_addr, 0x0800009eu, 0x10039144u);

    void* proc_hold = detail::addOffset(self, 0xb4);
    botw::abi::call<void>(0x0378dca0u, proc_hold);
    detail::writeField<u32>(proc_hold, 0x0c, 0xffffffffu);
    detail::writeField<u32>(proc_hold, 0x10, 0xffffffffu);
    detail::writeField<u32>(proc_hold, 0x14, 0u);
    detail::writeField<u32>(proc_hold, 0x18, 0u);
    detail::writeField<u8>(proc_hold, 0x1c, 0u);
    detail::writeGuestPtr(proc_hold, 0x20, 0x1003915cu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(proc_hold, 0x24));
    detail::writeField<u32>(proc_hold, 0x30, 0u);

    initLockedMessageSlot(self, 0xe8, detail::readField<u32>(self, 0x0), 0x080000a2u, 0x1003917cu);
    return self;
}

bool EnemyFortressChatSpeak::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488188u, 0x1048818cu, 0x10039134u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488168u, 0x1048816cu, 0x10039124u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100390dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100390ccu>>(type);
}

void EnemyFortressChatSpeak::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02186788u, this, params);
}
void EnemyFortressChatSpeak::calc_() { botw::abi::tail_call<void>(0x02186844u, this); }
void EnemyFortressChatSpeak::leave_() { botw::abi::tail_call<void>(0x0218693cu, this); }
void EnemyFortressChatSpeak::loadParams_() { botw::abi::tail_call<void>(0x02186940u, this); }

BOTW_EXPORT(0x02185bf4, &EnemyFortressChatSpeak::construct);
BOTW_EXPORT(0x0218602c, &EnemyFortressChatSpeak::enter_);
BOTW_EXPORT(0x02186030, &EnemyFortressChatSpeak::calc_);
BOTW_EXPORT(0x02186034, &EnemyFortressChatSpeak::leave_);
BOTW_EXPORT(0x02186230, &EnemyFortressChatSpeak::loadParams_);
BOTW_EXPORT(0x02186360, &EnemyFortressChatSpeak::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
