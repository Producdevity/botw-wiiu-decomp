// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDemoAirWait.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking::action {

void PlayerDemoAirWait::calc_() {
    void* actor = detail::ptrOf(mActor);
    const u32 init_bits = detail::readGlobal<u32>(0x101cc848u);
    detail::writeField<u32>(actor, 0x1ae4, init_bits);
    detail::writeField<u32>(actor, 0x1ae8, init_bits);
    botw::abi::call<void>(0x02d6b514u, actor);

    actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(actor, 0x12a8) != 0u)
        return;

    auto isCurrentAS = [&](u32 slot_a, u32 slot_b, u32 guest_name_addr) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(guest_name_addr));
        const auto* as_name = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), slot_a, slot_b);
        return as_name->isEqual(*key);
    };

    const f32 blend_time = detail::readGlobal<f32>(0x101cc84cu);
    if (isCurrentAS(1u, 1u, 0x101cc83cu) || isCurrentAS(1u, 1u, 0x101cc80cu) ||
        isCurrentAS(0u, 0u, 0x101cc81cu) || isCurrentAS(0u, 0u, 0x101cc82cu)) {
        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 1u,
                                 1u) != 0u) {
            botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
            auto* target = botw::abi::call<ksys::act::BaseProc*>(
                0x0378de50u, detail::fieldPtr(detail::ptrOf(mActor), 0x234c), 0u, 0u);
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x101cc7dcu);
            }
            if (target != nullptr &&
                detail::vcallAt<u32>(target, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) != 0u) {
                target->wakeUp(0u);
            }
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101cc884u), 1u, blend_time);
            void* actor_flags_owner = detail::ptrOf(mActor);
            const u32 flags = detail::readField<u32>(actor_flags_owner, 0x8dc);
            detail::writeField<u32>(actor_flags_owner, 0x8dc, flags | 0x8000u);
        }
        return;
    }

    if (isCurrentAS(0u, 0u, 0x101cc884u)) {
        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                 0u) != 0u) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101cc890u), 1u, blend_time);
        }
    }
}

bool PlayerDemoAirWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fec0u, 0x10490f64u, 0x101cc7fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cc7ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cc7ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cc7bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cc7acu>>(type);
}

BOTW_EXPORT(0x02c7d458, &PlayerDemoAirWait::calc_);
BOTW_EXPORT(0x02c7dc38, &PlayerDemoAirWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c7dd78, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c7cbdc, &constructActionWithPad<PlayerDemoAirWait, 0x101cc8b0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
