// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionApplyMoveTrigger.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ApplyMoveMatrix34 {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(ApplyMoveMatrix34, 0x30);

struct ApplyMoveActorRef {
    u8 mFlag0{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> mPtr4{};
    u8 mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(ApplyMoveActorRef, 0x0c);

void applyMoveForce(void* actor, void* force_data, u32 force_type, f32 force_value) {
    botw::GuestLocal<ApplyMoveMatrix34> mtx;
    botw::abi::call<void>(0x037985e0u, actor, mtx.ptr());

    botw::GuestLocal<sead::Vector3f> force;
    force->x = static_cast<f32>(mtx->m[0][2]) * force_value;
    force->y = static_cast<f32>(mtx->m[1][2]) * force_value;
    force->z = static_cast<f32>(mtx->m[2][2]) * force_value;

    botw::GuestLocal<sead::Vector3f> pos;
    detail::writeField<u32>(pos.ptr(), 0x00, detail::readField<u32>(mtx.ptr(), 0x0c));
    detail::writeField<u32>(pos.ptr(), 0x04, detail::readField<u32>(mtx.ptr(), 0x1c));
    detail::writeField<u32>(pos.ptr(), 0x08, detail::readField<u32>(mtx.ptr(), 0x2c));

    const f32 dt_scale = detail::readGlobal<f32>(0x1001b4f0u);
    switch (force_type) {
    case 0: {
        botw::GuestLocal<sead::Vector3f> scaled;
        scaled->x = static_cast<f32>(force->x) * dt_scale;
        scaled->y = static_cast<f32>(force->y) * dt_scale;
        scaled->z = static_cast<f32>(force->z) * dt_scale;
        botw::abi::call<void>(0x031275a0u, force_data, 0u, scaled.ptr(), nullptr, 1u);
        break;
    }
    case 1: {
        botw::GuestLocal<sead::Vector3f> scaled;
        scaled->x = static_cast<f32>(force->x) * dt_scale;
        scaled->y = static_cast<f32>(force->y) * dt_scale;
        scaled->z = static_cast<f32>(force->z) * dt_scale;
        botw::abi::call<void>(0x031275a0u, force_data, 1u, scaled.ptr(), pos.ptr(), 1u);
        break;
    }
    case 2:
        botw::abi::call<void>(0x031275a0u, force_data, 0u, force.ptr(), nullptr, 0u);
        break;
    case 3:
        botw::abi::call<void>(0x031275a0u, force_data, 1u, force.ptr(), pos.ptr(), 0u);
        break;
    default:
        break;
    }
}

} // namespace

bool ApplyMoveTrigger::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048760cu, 0x10487610u, 0x1001b4e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001b4d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001b4c0u>>(type);
}

bool ApplyMoveTrigger::init_(sead::Heap* heap) { return true; }

void ApplyMoveTrigger::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    applyMoveForce(detail::ptrOf(mActor), mForceData,
                   static_cast<u32>(static_cast<s32>(*detail::ptrOf(mForceType_m))),
                   static_cast<f32>(*detail::ptrOf(mApplyForceValue_m)));
    mFlag40 = 0;
}

void ApplyMoveTrigger::calc_() {
    void* actor = detail::ptrOf(mActor);
    applyMoveForce(actor, mForceData,
                   static_cast<u32>(static_cast<s32>(*detail::ptrOf(mForceType_m))),
                   static_cast<f32>(*detail::ptrOf(mApplyForceValue_m)));

    if (static_cast<s32>(*detail::ptrOf(mTriggerType_m)) == 0 && mFlag40 != 0)
        return;

    if (botw::abi::call<u32>(0x0339a0d0u, actor) == 0u)
        return;

    detail::vcallAt<void>(actor, 0xe8, 0x35c);

    void* link_mgr = detail::readPtr(actor, 0x4fc);
    if (link_mgr == nullptr)
        return;

    void* arr = detail::readPtr(link_mgr, 0x28);
    if (arr == nullptr)
        return;

    const s32 count = detail::readField<s32>(arr, 0x08);
    if (count <= 0)
        return;

    void* buf = detail::readPtr(arr, 0x0c);
    for (s32 i = 0; i < count; ++i) {
        void* elem = detail::readPtr(buf, i * 4);
        if (elem == nullptr)
            continue;

        botw::GuestLocal<ApplyMoveActorRef> ref;
        ref->mFlag0 = 0;
        ref->mPtr4 = nullptr;
        ref->mFlag8 = 0;

        botw::abi::call<void>(0x03138570u, elem, ref.ptr());
        if (detail::ptrOf(ref->mPtr4) != nullptr &&
            botw::abi::call<u32>(0x030e0facu, ref.ptr()) != 0u) {
            botw::abi::call<void>(0x03127360u, mForceData, actor, ref.ptr(), 0u);
            mFlag40 = 1;
        }
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }
}

void ApplyMoveTrigger::leave_() {}

void ApplyMoveTrigger::loadParams_() {
    getStaticParam(&mIsOnDebugDraw_s, "IsOnDebugDraw");
    getMapUnitParam(&mTriggerType_m, "TriggerType");
    getMapUnitParam(&mForceType_m, "ForceType");
    getMapUnitParam(&mApplyForceValue_m, "ApplyForceValue");
}

BOTW_EXPORT(0x020dc758, &ApplyMoveTrigger::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020dc09c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020dc0f0, &ApplyMoveTrigger::init_);
BOTW_EXPORT(0x020dc0f8, &ApplyMoveTrigger::enter_);
BOTW_EXPORT(0x020dc2b0, &ApplyMoveTrigger::calc_);
BOTW_EXPORT(0x020dc5a0, &ApplyMoveTrigger::leave_);
BOTW_EXPORT(0x020dc5a4, &ApplyMoveTrigger::loadParams_);

} // namespace uking::action
