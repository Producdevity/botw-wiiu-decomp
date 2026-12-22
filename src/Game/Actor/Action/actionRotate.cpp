// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRotate.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {
struct Mtx34f {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(Mtx34f, 0x30);
} // namespace

void Rotate::calc_() {
    void* world_mgr = detail::readGlobalPtr(0x1047c258u);
    void* actor = detail::ptrOf(mActor);
    const f32 ang_speed = static_cast<f32>(*detail::ptrOf(mTiltAngularSpeed_m));
    const f32 scaled_speed = ang_speed * detail::readGlobal<f32>(0x10096f38u);

    const u32 core_id = botw::abi::call<u32>(0x04005070u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const s32 delta_off = 0xc0 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
    const f32 world_delta = detail::readField<f32>(detail::readPtr(world_mgr, delta_off), 0);

    const f32 step = scaled_speed * world_delta;
    if (botw::abi::call<s32>(0x020077e4u, detail::fieldPtr(this, 0x2c),
                             detail::fieldPtr(this, 0x38), step) != 0) {
        detail::setFinished(this);
    }

    void* rigid_body = detail::readPtr(actor, 0xf4);
    if (rigid_body != nullptr) {
        botw::GuestLocal<Mtx34f> actor_mtx;
        botw::GuestLocal<Mtx34f> rot_mtx;
        botw::abi::call<void>(0x037985e0u, actor, actor_mtx.ptr());
        botw::abi::call<void>(0x020225b4u, rot_mtx.ptr(), detail::fieldPtr(this, 0x2c));
        botw::abi::call<void>(0x03c6fe90u, actor_mtx.ptr(), rot_mtx.ptr(), actor_mtx.ptr());
        botw::abi::call<void>(0x03489a80u, rigid_body, actor_mtx.ptr(),
                              detail::readGlobal<f32>(0x10096f3cu));
    }
}

void Rotate::loadParams_() {
    getStaticParam(&mIsReturn_s, "IsReturn");
    getMapUnitParam(&mRotAxis_m, "RotAxis");
    getMapUnitParam(&mTiltAngle_m, "TiltAngle");
    getMapUnitParam(&mTiltAngularSpeed_m, "TiltAngularSpeed");
}

bool Rotate::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a388u, 0x1048a38cu, 0x10096f28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10096f18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10096f08u>>(type);
}

BOTW_EXPORT(0x02391070, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0239133c, &Rotate::calc_);
BOTW_EXPORT(0x0239144c, &Rotate::loadParams_);
BOTW_EXPORT(0x023915e0, &Rotate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
