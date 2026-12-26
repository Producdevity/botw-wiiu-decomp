// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionInvisibleKorokMove.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/Action/actionMath.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void InvisibleKorokMove::loadParams_() {
    getDynamicParam(&mSpeed_d, "Speed");
    getDynamicParam(&mIsBezier_d, "IsBezier");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool InvisibleKorokMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104896b8u, 0x104896bcu, 0x10072608u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100725f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100725e8u>>(type);
}

void InvisibleKorokMove::calc_() {
    constexpr u32 kGetCharacterController = 0x037966a8u;
    constexpr u32 kSetPosition = 0x0344b168u;
    constexpr u32 kGetCoreId = 0x020077c4u;
    constexpr u32 kChaseVector = 0x020077e4u;
    constexpr u32 kGetLength = 0x03c6fcf0u;
    auto* controller = botw::abi::call<void*>(kGetCharacterController, detail::ptrOf(mActor));
    if (controller == nullptr)
        return;
    if (detail::readBool(*mIsBezier_d)) {
        botw::abi::call<void>(kSetPosition, controller, detail::ptrOf(mTargetPos_d));
        detail::setFinished(this);
        return;
    }
    const auto* target_pos = detail::ptrOf(mTargetPos_d);
    botw::GuestLocal<sead::Vector3f> pos(actor::actorView(mActor)->getPosition());
    const f32 speed = *mSpeed_d;
    const f32 delta = actor::getDeltaTime(botw::abi::call<u32>(kGetCoreId));
    botw::abi::call<void>(kChaseVector, pos.ptr(), target_pos, speed * delta);
    botw::abi::call<void>(kSetPosition, controller, pos.ptr());
    sead::Vector3f target = *mTargetPos_d;
    target.y = pos->y;
    botw::GuestLocal<sead::Vector3f> distance(
        sead::Vector3f{pos->x - target.x, pos->y - target.y, pos->z - target.z});
    if (botw::abi::call<f32>(kGetLength, distance.ptr()) < *mSpeed_d)
        detail::setFinished(this);
}

BOTW_EXPORT(0x022abab4, &constructAction<InvisibleKorokMove, 0x10072640u>);
BOTW_EXPORT(0x022abb40, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022abd48, &InvisibleKorokMove::loadParams_);
BOTW_EXPORT(0x022ac72c, &InvisibleKorokMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022abba0, &InvisibleKorokMove::calc_);

} // namespace uking::action
