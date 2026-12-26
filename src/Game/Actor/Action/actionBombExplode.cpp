// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBombExplode.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool BombExplode::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a68u, 0x10487a6cu, 0x10026cd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10026cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10026cb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10026ca0u>>(type);
}

void BombExplode::calc_() {
    constexpr u32 kUpdateTimer = 0x037924b4u;
    constexpr u32 kDisableBody = 0x02c19bfcu;
    constexpr u32 kIsAlive = 0x0378af6cu;
    constexpr u32 kDeleteLater = 0x0378b1f0u;
    constexpr u32 kGetCoreId = 0x020077c4u;
    constexpr u32 kChase = 0x02034490u;
    constexpr u32 kSetSphereRadius = 0x034aa718u;
    constexpr s32 kStopMoving = 0x35c;
    if (detail::ptrOf(mAttackBody) == nullptr) {
        detail::setFailed(this);
        return;
    }
    detail::vcallAt<void>(detail::ptrOf(mActor), actor::ActorView::kVtableOffset, kStopMoving);
    if (!(mTimer > std::numeric_limits<f32>::epsilon())) {
        if (auto* body = detail::ptrOf(mAttackBody))
            botw::abi::call<void>(kDisableBody, body);
        if (auto* actor = detail::ptrOf(mActor)) {
            detail::setFinished(this);
            if (botw::abi::call<u32>(kIsAlive, actor) != 0u)
                botw::abi::call<void>(kDeleteLater, actor, 0);
        }
        return;
    }
    botw::abi::call<void>(kUpdateTimer, &mTimer);
    const f32 speed = mRadiusSpeed;
    const f32 delta = actor::getDeltaTime(botw::abi::call<u32>(kGetCoreId));
    botw::abi::call<void>(kChase, &mRadius, static_cast<f32>(mMaxRadius), speed * delta);
    botw::abi::call<void>(kSetSphereRadius, detail::ptrOf(mAttackBody), static_cast<f32>(mRadius));
}

BOTW_EXPORT(0x0211dc90, &BombExplode::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0211dd8c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0211d9d4, &BombExplode::calc_);

} // namespace uking::action
