// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHuntingDead.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

void HuntingDead::calc_() {
    void* as_list = detail::readPtr(detail::ptrOf(mActor), 0x394);
    if (botw::abi::call<s32>(0x0370e3bcu, as_list, 0u, 0u) != 0) {
        setFinished();
        return;
    }

    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (phys == nullptr) {
        setFailed();
        return;
    }

    botw::abi::call<void>(0x022a1364u, this, phys);
    const f32 zero = detail::readGlobal<f32>(0x10070838u);

    const char* bone_name = mOffsetBoneName_s.cstr();
    if (static_cast<u8>(bone_name[0]) != detail::readGlobal<u8>(0x10263a00u)) {
        auto* model = detail::readPtr<actor::ModelView>(detail::ptrOf(mActor), 0x330);
        const u32 bone_key_raw = botw::abi::call<u32>(0x03985f28u, model, &mOffsetBoneName_s);
        const s32 unit_idx = static_cast<s16>(bone_key_raw >> 16);
        const s32 bone_idx = static_cast<s16>(bone_key_raw & 0xFFFFu);
        if (unit_idx != -1 && bone_idx != -1) {
            auto* cur_model = detail::readPtr<actor::ModelView>(detail::ptrOf(mActor), 0x330);
            auto* unit_entry = cur_model->getUnitEntry(unit_idx);
            botw::GuestLocal<actor::Mtx34> bone_mtx;
            detail::vcallAt<void>(detail::ptrOf(*unit_entry), actor::ModelUnitView::kVtableOffset,
                                  0x74, bone_mtx.ptr(), bone_idx);
            const sead::Vector3f bone_pos = actor::getTranslation(*bone_mtx);

            const auto* av = actor::actorView(mActor);
            const sead::Vector3f actor_pos = av->getPosition();
            const f32 dx = static_cast<f32>(bone_pos.x) - static_cast<f32>(actor_pos.x);
            const f32 dy = detail::readBool(*detail::ptrOf(mIsUseOffsetY_s))
                               ? (static_cast<f32>(bone_pos.y) - static_cast<f32>(actor_pos.y))
                               : zero;
            const f32 dz = static_cast<f32>(bone_pos.z) - static_cast<f32>(actor_pos.z);

            const f32 m00 = static_cast<f32>(av->mMtx[0][0]);
            const f32 m01 = static_cast<f32>(av->mMtx[0][1]);
            const f32 m02 = static_cast<f32>(av->mMtx[0][2]);
            const f32 m10 = static_cast<f32>(av->mMtx[1][0]);
            const f32 m11 = static_cast<f32>(av->mMtx[1][1]);
            const f32 m12 = static_cast<f32>(av->mMtx[1][2]);
            const f32 m20 = static_cast<f32>(av->mMtx[2][0]);
            const f32 m21 = static_cast<f32>(av->mMtx[2][1]);
            const f32 m22 = static_cast<f32>(av->mMtx[2][2]);

            const f32 out_x = std::fmaf(m20, dz, std::fmaf(m10, dy, m00 * dx));
            const f32 out_y = std::fmaf(m21, dz, std::fmaf(m11, dy, m01 * dx));
            const f32 out_z = std::fmaf(m22, dz, std::fmaf(m12, dy, m02 * dx));

            const f32 scale_x = static_cast<f32>(av->mScale.x);
            const auto* extra = detail::ptrOf(mExtraOffset_s);
            const f32 extra_x = static_cast<f32>(extra->x) * scale_x;
            const f32 extra_y = static_cast<f32>(extra->y) * scale_x;
            const f32 extra_z = static_cast<f32>(extra->z) * scale_x;

            botw::GuestLocal<sead::Vector3f> target_pos;
            target_pos->x = (-out_x + detail::readField<f32>(this, 0x24)) + extra_x;
            target_pos->y = (-out_y + detail::readField<f32>(this, 0x28)) + extra_y;
            target_pos->z = (-out_z + detail::readField<f32>(this, 0x2c)) + extra_z;
            botw::abi::call<void>(0x0344ba78u, phys, target_pos.ptr());
        }
    }

    botw::abi::call<void>(0x03448b44u, phys, zero);
    botw::abi::call<void>(0x0344b720u, phys, detail::globalPtr(0x10549de8u), 0u);
}

bool HuntingDead::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489600u, 0x10489604u, 0x10070828u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10070818u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10070808u>>(type);
}

void HuntingDead::leave_() {}

void HuntingDead::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mIsUseOffsetY_s, "IsUseOffsetY");
    getStaticParam(&mOffsetBoneName_s, "OffsetBoneName");
    getStaticParam(&mExtraOffset_s, "ExtraOffset");
}

BOTW_EXPORT(0x022a1568, &HuntingDead::calc_);
BOTW_EXPORT(0x022a1ad8, &HuntingDead::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022a1b98, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022a1b94, &HuntingDead::leave_);
BOTW_EXPORT(0x022a193c, &HuntingDead::loadParams_);

} // namespace uking::action
