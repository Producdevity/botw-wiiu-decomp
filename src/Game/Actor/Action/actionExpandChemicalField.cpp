// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionExpandChemicalField.h"

#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "botw/float_bits.h"
#include "botw/globals.h"

namespace uking::action {

namespace {

struct ExpandChemSubView {
    BOTW_PAD(0x00, 0x10);
    be<u32> mFlags10{};
};
BOTW_CHECK_OFFSET(ExpandChemSubView, mFlags10, 0x10);

struct ExpandChemActorView {
    BOTW_PAD(0x000, 0x364);
    be<u32> mFlags364{};
    BOTW_PAD(0x368, 0x48);
    gptr<ExpandChemSubView> mSub3b0{};
};
BOTW_CHECK_OFFSET(ExpandChemActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(ExpandChemActorView, mSub3b0, 0x3b0);

void copyActorPos(void* dst, const void* actor) {
    detail::writeField<u32>(dst, 0x0, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(dst, 0x4, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(dst, 0x8, detail::readField<u32>(actor, 0x224));
}

} // namespace

void ExpandChemicalField::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    if (void* sub = detail::readPtr(actor, 0x3b0)) {
        detail::writeField<u32>(sub, 0x10, detail::readField<u32>(sub, 0x10) | 0x40u);
        if (detail::readBool(*detail::ptrOf(mIsReuseActor_m))) {
            detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) | 0x2000u);
        }
    }

    if (void* sub_col = detail::vcallAt<void*>(actor, 0xe8, 0x30c)) {
        botw::abi::call<void>(0x031983c8u, sub_col, 1u);
        if (detail::readBool(*detail::ptrOf(mIsUseAtCollision_m))) {
            detail::writeField<u32>(sub_col, 0x08, detail::readField<u32>(sub_col, 0x08) | 0x20u);
        }
    }

    detail::writeField<u32>(this, 0x40, detail::readField<u32>(actor, 0x274));
    const f32 scale_time = static_cast<f32>(*detail::ptrOf(mScaleTime_m));
    const f32 min_time = detail::readGlobal<f32>(0x100450ccu);
    const u32 default_rate_bits = detail::readGlobal<u32>(0x100450c8u);
    const f32 default_rate = detail::readGlobal<f32>(0x100450c8u);

    if (scale_time > min_time) {
        const f32 rate = detail::readField<f32>(actor, 0x274) / scale_time;
        mScaleRate = rate;
        const auto& ones = botw::global_at<sead::Vector3f, 0x10549e00u>();
        detail::writeField<f32>(actor, 0x274, static_cast<f32>(ones.x) * rate);
        detail::writeField<f32>(actor, 0x278, static_cast<f32>(ones.y) * rate);
        detail::writeField<f32>(actor, 0x27c, static_cast<f32>(ones.z) * rate);
    } else {
        detail::writeField<u32>(this, 0x3c, default_rate_bits);
    }

    if (detail::readBool(*detail::ptrOf(mIsUseAtCollision_m))) {
        const s32 raw_atk_type = static_cast<s32>(*detail::ptrOf(mAttackType_m));
        const s32 atk_type = (raw_atk_type != 0) ? raw_atk_type : 0x8000;
        const s32 atk_attr = static_cast<s32>(*detail::ptrOf(mAttackAttr_m));
        botw::abi::call<void>(0x02c19b48u, actor);
        void* atk_mgr = botw::abi::call<void*>(0x02c199c0u, actor);

        void* tbl = detail::readPtr(detail::readPtr(actor, 0x39c), 0x78);
        const u32 count = detail::readField<u32>(tbl, 0x240);
        void* entries = detail::readPtr(tbl, 0x244);
        void* entry = detail::readPtr(entries, (count > 8u) ? 0x20 : 0x0);
        const u32 entry_val = detail::readField<u32>(entry, 0x3c);
        const s32 atk_power = static_cast<s32>(*detail::ptrOf(mAttackPower_m));
        const s32 atk_dir_type = static_cast<s32>(*detail::ptrOf(mAttackDirType_m));
        botw::abi::call<void>(0x02c14f90u, atk_mgr, atk_type, atk_attr, atk_power, entry_val, 0u,
                              1u, atk_dir_type, default_rate, 0u, 0u, -1);

        const s32 atk_target = static_cast<s32>(*detail::ptrOf(mAttackTarget_m));
        if (atk_target >= 0) {
            u32 mode = 0x30u;
            if (atk_target == 1) {
                mode = 0x28u;
            } else if (atk_target == 2) {
                mode = 0x27u;
            }
            void* cur_actor = detail::ptrOf(mActor);
            const auto* group_name = botw::abi::call<const sead::SafeString*>(0x033a4300u);
            group_name->callAssureTermination();
            void* sensor_list = botw::abi::call<void*>(0x037a7ef0u, cur_actor, group_name->cstr());
            if (sensor_list != nullptr) {
                u32 cur_count = detail::readField<u32>(sensor_list, 0x0c);
                if (static_cast<s32>(cur_count) > 0) {
                    u32 remaining = cur_count;
                    u32 idx = 0u;
                    while (true) {
                        void* sensor = nullptr;
                        if (idx < cur_count) {
                            sensor = detail::readPtr(detail::readPtr(sensor_list, 0x14),
                                                     static_cast<s32>(idx * 4u));
                        }
                        if (sensor != nullptr) {
                            botw::GuestLocal<be<u32>> local_mode(mode);
                            botw::abi::call<void>(0x034875c8u, sensor, local_mode.ptr(), 0u);
                        }
                        if (--remaining == 0u) {
                            break;
                        }
                        ++idx;
                        cur_count = detail::readField<u32>(sensor_list, 0x0c);
                    }
                }
            }
        }
    }

    const u8 null_ch = detail::readGlobal<u8>(0x10263a00u);
    if (static_cast<u8>(mXLinkKey_m.cstr()[0]) != null_ch) {
        mXLinkKey_m.callAssureTermination();
        botw::abi::call<void>(0x0383e968u, actor, mXLinkKey_m.cstr(), 2u, &mHandleA);
    }
}

void ExpandChemicalField::calc_() {
    void* actor = detail::ptrOf(mActor);
    const f32 target_scale = static_cast<f32>(mTargetScale);
    const f32 actor_scale_x = detail::readField<f32>(actor, 0x274);

    if (actor_scale_x < target_scale) {
        botw::GuestLocal<be<u32>> cur_scale_bits(detail::readField<u32>(actor, 0x274));
        void* world_mgr = detail::readGlobalPtr<void>(0x1047c258u);
        const f32 rate = static_cast<f32>(mScaleRate);
        const u32 core_id = botw::abi::call<u32>(0x020077c4u);
        const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
        const s32 delta_off = 0xc0 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
        const f32 delta = detail::readField<f32>(detail::readPtr(world_mgr, delta_off), 0x0);

        botw::abi::call<void>(0x02034490u, cur_scale_bits.ptr(), target_scale, rate * delta);

        const f32 new_scale =
            botw::from_fpr<f32>(botw::f32_bits_to_f64(static_cast<u32>(*cur_scale_bits)));
        const auto& ones = botw::global_at<sead::Vector3f, 0x10549e00u>();
        detail::writeField<f32>(actor, 0x274, static_cast<f32>(ones.x) * new_scale);
        detail::writeField<f32>(actor, 0x278, static_cast<f32>(ones.y) * new_scale);
        detail::writeField<f32>(actor, 0x27c, static_cast<f32>(ones.z) * new_scale);
    } else {
        botw::abi::call<void>(0x021cb280u, this);
    }

    const u32 cut_type = static_cast<u32>(static_cast<s32>(*detail::ptrOf(mCutGrassType_m)));
    if (cut_type == 0u) {
        return;
    }

    void* dbg = detail::readGlobalPtr<void>(0x1047bf14u);
    if (dbg == nullptr || (detail::readField<u32>(dbg, 0x944) & 2u) == 0u) {
        return;
    }

    const f32 intensity = detail::readGlobal<f32>(0x100450d0u);
    if (cut_type == 1u) {
        botw::GuestLocal<sead::Vector3f> pos;
        copyActorPos(pos.ptr(), actor);
        void* drawer = botw::abi::call<void*>(0x036f3c04u, dbg);
        botw::abi::call<void>(0x036ff498u, drawer, pos.ptr(), detail::readField<f32>(actor, 0x274),
                              detail::readGlobal<f32>(0x100450c8u));
    } else if (cut_type == 2u) {
        botw::GuestLocal<sead::Vector3f> pos;
        copyActorPos(pos.ptr(), actor);
        void* drawer = botw::abi::call<void*>(0x036f3c04u, dbg);
        botw::abi::call<void>(0x037004f0u, drawer, pos.ptr(), 1u, 1u, 1u,
                              detail::readField<f32>(actor, 0x274), intensity);
    } else if (cut_type == 3u) {
        botw::GuestLocal<sead::Vector3f> pos;
        copyActorPos(pos.ptr(), actor);
        void* drawer = botw::abi::call<void*>(0x036f3c04u, dbg);
        botw::abi::call<void>(0x036ff9f8u, drawer, pos.ptr(), detail::readField<f32>(actor, 0x274),
                              intensity);
    }
}

void ExpandChemicalField::leave_() {
    if (detail::readBool(*detail::ptrOf(mIsUseAtCollision_m))) {
        botw::abi::call<void>(0x02c19cc4u, detail::ptrOf(mActor));
    }
    auto* actor = reinterpret_cast<ExpandChemActorView*>(detail::ptrOf(mActor));
    if (auto* sub = detail::ptrOf(actor->mSub3b0)) {
        sub->mFlags10 = static_cast<u32>(sub->mFlags10) & ~0x40u;
        actor->mFlags364 = static_cast<u32>(actor->mFlags364) & ~0x2000u;
    }

    if (auto* h = detail::ptrOf(mHandleA)) {
        if (static_cast<u32>(h->mId) == static_cast<u32>(mHandleAId)) {
            auto* sys = detail::ptrOf(h->mSystem);
            const u32 p1 = static_cast<u32>(*detail::ptrOf(h->mParamPtr));
            botw::abi::call<void>(0x03b9f470u, sys, detail::globalPtr(0x10045080u), p1);
            auto* h2 = detail::ptrOf(mHandleA);
            const u32 p2 = static_cast<u32>(*detail::ptrOf(h2->mParamPtr));
            botw::abi::call<void>(0x03ba12a8u, sys, h2, detail::globalPtr(0x10045080u), p2);
            botw::abi::call<void>(0x03b95c88u, detail::ptrOf(mHandleA));
        }
    }
    if (auto* h = detail::ptrOf(mHandleB)) {
        if (static_cast<u32>(h->mId) == static_cast<u32>(mHandleBId)) {
            auto* sys = detail::ptrOf(h->mSystem);
            const u32 p1 = static_cast<u32>(*detail::ptrOf(h->mParamPtr));
            botw::abi::call<void>(0x03b9f470u, sys, detail::globalPtr(0x100450a4u), p1);
            auto* h2 = detail::ptrOf(mHandleB);
            const u32 p2 = static_cast<u32>(*detail::ptrOf(h2->mParamPtr));
            botw::abi::call<void>(0x03ba12a8u, sys, h2, detail::globalPtr(0x100450a4u), p2);
            botw::abi::call<void>(0x03b95c88u, detail::ptrOf(mHandleB));
        }
    }
}

void ExpandChemicalField::loadParams_() {
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackAttr_m, "AttackAttr");
    getMapUnitParam(&mAttackType_m, "AttackType");
    getMapUnitParam(&mCutGrassType_m, "CutGrassType");
    getMapUnitParam(&mAttackTarget_m, "AttackTarget");
    getMapUnitParam(&mAttackDirType_m, "AttackDirType");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
    getMapUnitParam(&mIsReuseActor_m, "IsReuseActor");
    getMapUnitParam(&mIsUseAtCollision_m, "IsUseAtCollision");
    getMapUnitParam(&mXLinkKey_m, "XLinkKey");
}

bool ExpandChemicalField::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104885e8u, 0x104885ecu, 0x10045070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10045030u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10045020u>>(type);
}

BOTW_EXPORT(0x021caf00, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021caf5c, &ExpandChemicalField::enter_);
BOTW_EXPORT(0x021cb46c, &ExpandChemicalField::calc_);
BOTW_EXPORT(0x021cb734, &ExpandChemicalField::leave_);
BOTW_EXPORT(0x021cb870, &ExpandChemicalField::loadParams_);
BOTW_EXPORT(0x021cbad8, &ExpandChemicalField::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
