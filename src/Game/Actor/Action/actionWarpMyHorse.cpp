// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpMyHorse.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ActorLinkBuf {
    u8 data[0x0cu]{};
};
BOTW_CHECK_SIZE(ActorLinkBuf, 0x0cu);

} // namespace

bool WarpMyHorse::oneShot_() {
    void* horse_mgr = detail::readGlobalPtr(0x1046d780u);

    botw::GuestLocal<ActorLinkBuf> actor_link{};
    detail::writeField<u8>(actor_link.ptr(), 0x0, 0u);
    detail::writeField<u32>(actor_link.ptr(), 0x4, 0u);
    detail::writeField<u8>(actor_link.ptr(), 0x8, 0u);

    void* link_ptr = detail::fieldPtr(horse_mgr, 0x10);
    if (detail::readField<s32>(horse_mgr, 0x14) == -1) {
        botw::abi::call<void>(0x031f9dc0u, actor_link.ptr(), 0u);
    } else {
        void* lock = botw::abi::call<void*>(0x0378d87cu, detail::readPtr(link_ptr, 0));
        void* horse = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(link_ptr, 0),
                                             detail::readField<u32>(horse_mgr, 0x14),
                                             detail::readField<u8>(horse_mgr, 0x18));
        if (horse != nullptr) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x100b8940u);
            }
            if (!detail::vcallAt<bool>(horse, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)))
                horse = nullptr;
            botw::abi::call<void>(0x031f9dc0u, actor_link.ptr(), horse);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    const f32 deg_to_rad = detail::readGlobal<f32>(0x100b8950u);
    const f32 zero_f = detail::readGlobal<f32>(0x100b8954u);

    botw::GuestLocal<sead::Vector3f> rot{};
    rot->x = zero_f;
    rot->y = static_cast<f32>(*detail::ptrOf(mDirection_d)) * deg_to_rad;
    rot->z = zero_f;

    botw::GuestLocal<sead::Vector3f> pos{};
    pos->x = static_cast<f32>(*detail::ptrOf(mPositionX_d));
    pos->y = static_cast<f32>(*detail::ptrOf(mPositionY_d));
    pos->z = static_cast<f32>(*detail::ptrOf(mPositionZ_d));

    botw::abi::call<void>(0x0243f28cu, &mMtx20, detail::globalPtr(0x10549e00u), rot.ptr(),
                          pos.ptr());

    botw::GuestLocal<be<u32>> msg_type(0x03800015u);
    void* target = botw::abi::call<void*>(0x030e0414u, actor_link.ptr());
    botw::abi::call<void>(0x03799f3cu, detail::ptrOf(mActor), target, msg_type.ptr(), &mMtx20, 1u);
    botw::abi::call<void>(0x031f9d70u, actor_link.ptr(), 2u);
    return true;
}

void WarpMyHorse::loadParams_() {
    getDynamicParam(&mPositionX_d, "PositionX");
    getDynamicParam(&mPositionY_d, "PositionY");
    getDynamicParam(&mPositionZ_d, "PositionZ");
    getDynamicParam(&mDirection_d, "Direction");
}

bool WarpMyHorse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae84u, 0x1048ae88u, 0x100b8930u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b8920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b8910u>>(type);
}

BOTW_EXPORT(0x0244c3c0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0244c414, &WarpMyHorse::oneShot_);
BOTW_EXPORT(0x0244c5cc, &WarpMyHorse::loadParams_);
BOTW_EXPORT(0x0244cd10, &WarpMyHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
