// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSignalSendingMagneStickAcceptor.h"
#include "Game/Actor/AI/aiChildHelpers.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

bool isSignalOn(actor::ActorAccess& access) {
    const auto* map_object =
        botw::abi::call<const actor::MapObjectView*>(0x030e1b88u, access.ptr());
    if (map_object == nullptr)
        return false;
    auto* links = detail::ptrOf(map_object->mLinks);
    if (links == nullptr || botw::abi::call<u32>(0x0313dde0u, links, 0) == 0u)
        return false;
    return botw::abi::call<u32>(0x0313ec98u, detail::fieldPtr(links, 0x10), 0, 1) != 0u;
}

} // namespace

bool SignalSendingMagneStickAcceptor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da60u, 0x1048da64u, 0x1015302cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015301cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015300cu>>(type);
}

bool SignalSendingMagneStickAcceptor::init_(sead::Heap* heap) { return true; }

void SignalSendingMagneStickAcceptor::leave_() {}

void SignalSendingMagneStickAcceptor::loadParams_() {
    getMapUnitParam(&mMagneStickMaxSearchDistance_m, "MagneStickMaxSearchDistance");
}

void SignalSendingMagneStickAcceptor::calc_() {
    constexpr u32 kPulledOut = 0x10153048u;
    constexpr u32 kStuck = 0x10153054u;
    if (detail::ptrOf(mActor) == nullptr)
        return;
    actor::ActorAccess stick;
    botw::abi::call<void>(0x028a15b8u, this, stick.ptr());
    if (!stick.hasProc())
        return;
    const bool is_held = isSignalOn(stick);
    const bool is_pulled_out = isCurrentChild(*this, kPulledOut);
    if (is_pulled_out == is_held) {
        botw::abi::call<void>(kAiChangeChildByName, this,
                              detail::globalPtr<const char>(is_held ? kStuck : kPulledOut),
                              nullptr);
    }
}

BOTW_EXPORT(0x028a1934, &SignalSendingMagneStickAcceptor::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028a1398, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028a13ec, &SignalSendingMagneStickAcceptor::init_);
BOTW_EXPORT(0x028a1808, &SignalSendingMagneStickAcceptor::leave_);
BOTW_EXPORT(0x028a180c, &SignalSendingMagneStickAcceptor::loadParams_);

BOTW_EXPORT(0x028a132c, (&constructAiZero<SignalSendingMagneStickAcceptor, kAiCtor, 0x10153088u>));
BOTW_EXPORT(0x028a16e8, &SignalSendingMagneStickAcceptor::calc_);

} // namespace uking::ai
