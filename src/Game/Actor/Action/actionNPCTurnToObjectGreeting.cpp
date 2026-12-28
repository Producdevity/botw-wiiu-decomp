// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTurnToObjectGreeting.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool NPCTurnToObjectGreeting::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ebcu, 0x10489ec0u, 0x10087e1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489eb8u, 0x10489eb4u, 0x10087e0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10087d84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10087d74u>>(type);
}

void NPCTurnToObjectGreeting::enter_() {
    botw::abi::call<void>(0x02334dd4u, this);

    botw::GuestLocal<sead::SafeString> str_a(sead::SafeString::fromGuestAddr(0x10088098u));
    void* actor = detail::ptrOf(mActor);
    auto* cur_as_a =
        botw::abi::call<sead::SafeString*>(0x0370e458u, detail::readPtr(actor, 0x394), 0u, 0u);
    if (cur_as_a->findIndex(*str_a) != -1) {
        void* cur_actor = detail::ptrOf(mActor);
        detail::writeField<u32>(cur_actor, 0x364,
                                detail::readField<u32>(cur_actor, 0x364) | 0x40000u);
    } else {
        botw::GuestLocal<sead::SafeString> str_b(sead::SafeString::fromGuestAddr(0x10088090u));
        auto* cur_as_b = botw::abi::call<sead::SafeString*>(
            0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
        if (cur_as_b->findIndex(*str_b) != -1) {
            const auto* npc_rtti =
                sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x10087e3cu>::get();
            void* cur_actor = detail::ptrOf(mActor);
            if (cur_actor != nullptr &&
                detail::vcallAt<u32>(cur_actor, 0xe8, 0xc, npc_rtti) != 0u) {
                detail::writeField<u32>(cur_actor, 0xb34,
                                        detail::readField<u32>(cur_actor, 0xb34) | 0x40000000u);
            }
        }
    }

    botw::abi::call<void>(0x03713120u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x42u, 0xeu,
                          0u, 0u);
    const s32 state = detail::readField<s32>(this, 0x20);
    if (state == 6 || state == 1)
        botw::abi::call<void>(0x02337b94u, this);
}

void NPCTurnToObjectGreeting::calc_() { botw::abi::tail_call<void>(0x02336038u, this); }

void NPCTurnToObjectGreeting::loadParams_() {
    botw::abi::call<void>(0x02336478u, this);
    getDynamicParam(&mGreetingType_d, "GreetingType");
}

void NPCTurnToObjectGreeting::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x104868f4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x02336474u, this);
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104868f8u));
        if (res_2 == 0) {
            botw::abi::call<void>(0x02336474u, this);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x02336474u, this);
            return;
        }
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xb34);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xb34,
                                static_cast<u32>((val_3 & 0xbfffffffu)));
        botw::abi::call<void>(0x02336474u, this);
        return;
    } else {
        detail::writeGlobal<u32>(0x104868f4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104868f8u, static_cast<u32>(0x10087e3cu));
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x02336474u, this);
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104868f8u));
        if (res_4 == 0) {
            botw::abi::call<void>(0x02336474u, this);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x02336474u, this);
            return;
        }
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0xb34);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xb34,
                                static_cast<u32>((val_5 & 0xbfffffffu)));
        botw::abi::call<void>(0x02336474u, this);
        return;
    }
}

BOTW_EXPORT(0x02338384, &NPCTurnToObjectGreeting::enter_);
BOTW_EXPORT(0x023387e8, &NPCTurnToObjectGreeting::leave_);
BOTW_EXPORT(0x02338888, &NPCTurnToObjectGreeting::loadParams_);
BOTW_EXPORT(0x023387e4, &NPCTurnToObjectGreeting::calc_);
BOTW_EXPORT(0x02337b38, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02334c20u>);
BOTW_EXPORT(0x02339580, &NPCTurnToObjectGreeting::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
