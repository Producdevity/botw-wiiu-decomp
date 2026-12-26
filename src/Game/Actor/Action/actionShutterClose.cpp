// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShutterClose.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

bool ShutterClose::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a60cu, 0x1048a610u, 0x1009e44cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1009e43cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009e42cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009e41cu>>(type);
}

void ShutterClose::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
    getMapUnitParam(&mMoveAxis_m, "MoveAxis");
    getMapUnitParam(&mMoveDis_m, "MoveDis");
    getMapUnitParam(&mMoveSpeed_m, "MoveSpeed");
}

void ShutterClose::calc_() {
    constexpr u32 kChase = 0x020077e4u;
    constexpr u32 kGetTransform = 0x037985e0u;
    constexpr u32 kMakeTranslation = 0x03c7006cu;
    constexpr u32 kMultiply = 0x03c6fe90u;
    constexpr u32 kSetTransform = 0x03489a80u;
    auto* actor = actor::actorView(mActor);
    const f32 speed = *mMoveSpeed_m;
    if (botw::abi::call<u32>(kChase, &mOffset, &mTargetOffset, speed * actor::getDeltaTime()) != 0u)
        detail::setFinished(this);
    botw::GuestLocal<actor::Mtx34> mtx;
    botw::abi::call<void>(kGetTransform, actor, mtx.ptr());
    botw::GuestLocal<actor::Mtx34> translation;
    botw::abi::call<void>(kMakeTranslation, translation.ptr(), static_cast<f32>(mOffset.x),
                          static_cast<f32>(mOffset.y), static_cast<f32>(mOffset.z));
    botw::abi::call<void>(kMultiply, mtx.ptr(), translation.ptr(), mtx.ptr());
    if (auto* body = detail::ptrOf(actor->mMainBody))
        botw::abi::call<void>(kSetTransform, body, mtx.ptr(), std::numeric_limits<f32>::epsilon());
}

BOTW_EXPORT(0x023b4b9c, &ShutterClose::loadParams_);
BOTW_EXPORT(0x023b4d30, &ShutterClose::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b4e2c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023b4a94, &ShutterClose::calc_);

} // namespace uking::action
