// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysForceGetUpWithOffset.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkAlwaysForceGetUpWithOffset::calc_() {
    botw::abi::call<void>(0x021e46b4u, this);
    if (detail::readField<u8>(this, 0x58) != 0u)
        return;

    void* actor = detail::ptrOf(mActor);
    void* motion_acc = botw::abi::call<void*>(0x037966a8u, actor);
    if (!motion_acc)
        return;

    const sead::Vector3f* rot_center = detail::ptrOf(mRotCenterPos_s);
    botw::GuestLocal<sead::Vector3f> world_pos{};
    botw::abi::call<void>(0x03c6fe08u, detail::fieldPtr(actor, 0x1f8), rot_center, world_pos.ptr());

    const f32 rx = static_cast<f32>(rot_center->x);
    const f32 ry = static_cast<f32>(rot_center->y);
    const f32 rz = static_cast<f32>(rot_center->z);

    const f32 m00 = detail::readField<f32>(this, 0x30);
    const f32 m01 = detail::readField<f32>(this, 0x34);
    const f32 m02 = detail::readField<f32>(this, 0x38);
    const f32 m10 = detail::readField<f32>(this, 0x3c);
    const f32 m11 = detail::readField<f32>(this, 0x40);
    const f32 m12 = detail::readField<f32>(this, 0x44);
    const f32 m20 = detail::readField<f32>(this, 0x48);
    const f32 m21 = detail::readField<f32>(this, 0x4c);
    const f32 m22 = detail::readField<f32>(this, 0x50);

    const f32 rot_x = std::fmaf(m02, rz, std::fmaf(m00, rx, m01 * ry));
    const f32 rot_y = std::fmaf(m12, rz, std::fmaf(m10, rx, m11 * ry));
    const f32 rot_z = std::fmaf(m22, rz, std::fmaf(m20, rx, m21 * ry));

    botw::GuestLocal<sead::Vector3f> delta{};
    delta->x = static_cast<f32>(world_pos->x) - rot_x;
    delta->y = static_cast<f32>(world_pos->y) - rot_y;
    delta->z = static_cast<f32>(world_pos->z) - rot_z;

    if (botw::abi::call<u32>(0x0344a464u, motion_acc) != 3u)
        delta->y =
            static_cast<f32>(delta->y) + detail::readField<f32>(detail::ptrOf(mActor), 0x260);

    botw::abi::call<void>(0x02b738c8u, motion_acc, delta.ptr());
}

bool ForkAlwaysForceGetUpWithOffset::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887fcu, 0x10488800u, 0x1004b5e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104887e8u, 0x104887e4u, 0x1004b5d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004b5c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004b5b8u>>(type);
}

bool ForkAlwaysForceGetUpWithOffset::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021e4384u, this, heap);
}
void ForkAlwaysForceGetUpWithOffset::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021e45b4u, this, params);
}
void ForkAlwaysForceGetUpWithOffset::leave_() { botw::abi::tail_call<void>(0x021e4860u, this); }

void ForkAlwaysForceGetUpWithOffset::loadParams_() {
    botw::abi::call<void>(0x021e4924u, this);
    getStaticParam(&mRotCenterPos_s, "RotCenterPos");
}

BOTW_EXPORT(0x021e5038, &ForkAlwaysForceGetUpWithOffset::loadParams_);
BOTW_EXPORT(0x021e4ee8, &ForkAlwaysForceGetUpWithOffset::init_);
BOTW_EXPORT(0x021e4eec, &ForkAlwaysForceGetUpWithOffset::enter_);
BOTW_EXPORT(0x021e4ef0, &ForkAlwaysForceGetUpWithOffset::calc_);
BOTW_EXPORT(0x021e5034, &ForkAlwaysForceGetUpWithOffset::leave_);
BOTW_EXPORT(0x021e4e94, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021e4268u>);
BOTW_EXPORT(0x021e5180, &ForkAlwaysForceGetUpWithOffset::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x021e4e28,
    &constructActionWithPad<ForkAlwaysForceGetUpWithOffset, 0x1004b610u, 0x021e4194u, 0x4cu>);

} // namespace uking::action
