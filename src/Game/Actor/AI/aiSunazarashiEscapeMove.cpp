#include "Game/Actor/AI/aiSunazarashiEscapeMove.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionVector.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool SunazarashiEscapeMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd10u, 0x1048dd0cu, 0x10160ae0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10160ad0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10160ac0u>>(type);
}

void SunazarashiEscapeMove::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kGetMaxSpeed = 0x0344a2c0u;
    constexpr u32 kEscapeOnGround = 0x10160b0cu;
    constexpr u32 kEscape = 0x10160b04u;
    constexpr u32 kSwimEvent = 0x42;
    constexpr u32 kSwimSlot = 0x0a;
    constexpr f32 kFramesPerSecond = 30.0f;
    auto* actor = actor::actorView(mActor);
    botw::GuestLocal<sead::Vector3f> front(actor->mMtx[0][2], actor->mMtx[1][2], actor->mMtx[2][2]);
    detail::normalize(*front);
    auto* controller = botw::abi::call<void*>(0x037966a8u, actor);
    auto* as_list = detail::ptrOf(actor->mASList);
    if (controller != nullptr) {
        botw::abi::call<void>(0x0344a2c8u, controller, 0.0f);
        botw::abi::call<void>(0x0344a2b8u, controller, 1.0f);
        botw::abi::call<void>(0x0344a29cu, controller, front.ptr());
        const f32 speed = botw::abi::call<f32>(kGetMaxSpeed, controller);
        botw::abi::call<void>(0x03713060u, as_list, kSwimSlot, speed / kFramesPerSecond);
    }
    const bool is_swimming =
        botw::abi::call<u32>(0x0370f0d8u, as_list, kSwimEvent, kSwimSlot) != 0u;
    botw::abi::call<void>(kAiChangeChildByName, this,
                          detail::globalPtr<const char>(is_swimming ? kEscape : kEscapeOnGround),
                          params);
}

BOTW_EXPORT(0x02906a50, (&constructAiZero<SunazarashiEscapeMove, kAiCtor, 0x10160b54u>));
BOTW_EXPORT(0x02906abc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02907614, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02907650, &aiPostLeave);
BOTW_EXPORT(0x0290765c, &SunazarashiEscapeMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02906b18, &SunazarashiEscapeMove::enter_);

} // namespace uking::ai
