// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKorokTargetMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "math/seadVector.h"

namespace uking::action {

void KorokTargetMove::loadParams_() {
    getDynamicParam(&mSpeed_d, "Speed");
    getDynamicParam(&mIsBezier_d, "IsBezier");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getMapUnitParam(&mIsTargetWarp_m, "IsTargetWarp");
}

bool KorokTargetMove::init_(sead::Heap* heap) { return true; }

void KorokTargetMove::enter_(ksys::act::ai::InlineParamPack* params) {}

void KorokTargetMove::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* motion_ctrl = detail::readPtr(actor, 0xf4);
    if (!detail::readBool(*detail::ptrOf(mIsBezier_d)) &&
        !detail::readBool(*detail::ptrOf(mIsTargetWarp_m))) {
        botw::GuestLocal<sead::Vector3f> next_pos{};
        next_pos->x = detail::readField<f32>(actor, 0x204);
        next_pos->y = detail::readField<f32>(actor, 0x214);
        next_pos->z = detail::readField<f32>(actor, 0x224);

        const f32 speed = static_cast<f32>(*detail::ptrOf(mSpeed_d));
        void* world_mgr = detail::readGlobalPtr(0x1047c258u);
        const u32 core_id = botw::abi::call<u32>(0x020077c4u);
        const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
        const s32 offset = 0xc0 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
        void* frame_ptr = detail::readPtr(world_mgr, offset);
        const f32 dt = detail::readField<f32>(frame_ptr, 0);

        botw::abi::call<void>(0x020077e4u, next_pos.ptr(), detail::ptrOf(mTargetPos_d), speed * dt);
        botw::abi::call<void>(0x0348a4bcu, motion_ctrl, next_pos.ptr(), 1u,
                              detail::readGlobal<f32>(0x10076298u));

        const auto* target_pos = detail::ptrOf(mTargetPos_d);
        botw::GuestLocal<sead::Vector3f> diff{};
        diff->x = static_cast<f32>(next_pos->x) - static_cast<f32>(target_pos->x);
        diff->y = static_cast<f32>(next_pos->y) - static_cast<f32>(target_pos->y);
        diff->z = static_cast<f32>(next_pos->z) - static_cast<f32>(target_pos->z);

        const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, diff.ptr());
        if (dist < static_cast<f32>(*detail::ptrOf(mSpeed_d))) {
            detail::setFinished(this);
        }
        return;
    }

    botw::abi::call<void>(0x03486d80u, motion_ctrl, detail::ptrOf(mTargetPos_d), 1u);
    detail::setFinished(this);
}

void KorokTargetMove::leave_() {}

bool KorokTargetMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489880u, 0x10489884u, 0x10076288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10076278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10076268u>>(type);
}

BOTW_EXPORT(0x022c9308, &KorokTargetMove::loadParams_);

BOTW_EXPORT(0x022c9080, &constructAction<KorokTargetMove, 0x100762dcu>);
BOTW_EXPORT(0x022c9110, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022c9164, &KorokTargetMove::init_);
BOTW_EXPORT(0x022c916c, &KorokTargetMove::enter_);
BOTW_EXPORT(0x022c9170, &KorokTargetMove::calc_);
BOTW_EXPORT(0x022c9304, &KorokTargetMove::leave_);
BOTW_EXPORT(0x022c9ef4, &KorokTargetMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
