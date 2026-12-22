// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPuddle.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {
struct Mtx34f {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(Mtx34f, 0x30);
} // namespace

void Puddle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    void* world_mgr = detail::readGlobalPtr(0x1047be88u);
    void* sub = nullptr;
    if (detail::readField<u32>(world_mgr, 0x45cu) > 3u)
        sub = detail::readPtr(detail::readPtr(world_mgr, 0x464u), 0x0cu);
    const f32 water_y = 1.0f - detail::readField<f32>(sub, 0x2c0u);

    botw::GuestLocal<Mtx34f> mtx;
    botw::abi::call<void>(0x037985e0u, actor, mtx.ptr());
    mtx->m[1][3] = static_cast<f32>(mtx->m[1][3]) - water_y;
    detail::vcallAt<void>(actor, 0xe8, 0x2ac, mtx.ptr(), 0u, 1u);
}

void Puddle::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* rigid_body = detail::readPtr(actor, 0xf4);
    if (!rigid_body)
        return;

    void* world_mgr = detail::readGlobalPtr(0x1047be88u);
    void* water_info = nullptr;
    if (detail::readField<u32>(world_mgr, 0x45c) > 3u)
        water_info = detail::readPtr(detail::readPtr(world_mgr, 0x464), 0x0c);

    const f32 water_height_offset =
        detail::readGlobal<f32>(0x100901f0u) - detail::readField<f32>(water_info, 0x2c8);

    botw::GuestLocal<Mtx34f> mtx;
    botw::abi::call<void>(0x037985e0u, actor, mtx.ptr());
    mtx->m[1][3] = static_cast<f32>(mtx->m[1][3]) - water_height_offset;
    botw::abi::call<void>(0x03489a80u, rigid_body, mtx.ptr(), detail::readGlobal<f32>(0x100901f4u));
}

bool Puddle::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a154u, 0x1048a158u, 0x100901e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100901d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100901c0u>>(type);
}

BOTW_EXPORT(0x02365fd4, &constructAction<Puddle, 0x10090200u>);
BOTW_EXPORT(0x02366038, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02366094, &Puddle::enter_);
BOTW_EXPORT(0x0236613c, &Puddle::calc_);
BOTW_EXPORT(0x023662c8, &Puddle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
