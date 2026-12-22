// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShockWave.h"

#include "Game/Actor/Action/actionCommon.h"
#include "botw/globals.h"

namespace uking::action {

void ShockWave::calc_() {
    auto* actor = detail::ptrOf(mActor);
    const f32 scale_x = detail::readField<f32>(actor, 0x274);
    const f32 max_scale = detail::readField<f32>(this, 0x28);
    if (scale_x < max_scale) {
        f32 new_scale = scale_x + detail::readField<f32>(this, 0x24);
        if (new_scale > max_scale)
            new_scale = max_scale;
        const auto& ones = botw::global_at<sead::Vector3f, 0x10549e00u>();
        detail::writeField<f32>(actor, 0x274, static_cast<f32>(ones.x) * new_scale);
        detail::writeField<f32>(actor, 0x278, static_cast<f32>(ones.y) * new_scale);
        detail::writeField<f32>(actor, 0x27c, static_cast<f32>(ones.z) * new_scale);
    } else {
        botw::abi::call<void>(0x023af16cu, this);
    }

    u8* dbg = detail::readGlobalPtr<u8>(0x1047bf14u);
    if (!dbg || (detail::readField<u32>(dbg, 0x944) & 2u) == 0u)
        return;

    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = detail::readField<f32>(actor, 0x204);
    pos->y = detail::readField<f32>(actor, 0x214);
    pos->z = detail::readField<f32>(actor, 0x224);
    void* drawer = botw::abi::call<void*>(0x036f3c04u, dbg);
    botw::abi::call<void>(0x036ff498u, drawer, pos.ptr(), detail::readField<f32>(actor, 0x274),
                          detail::readGlobal<f32>(0x1009d864u));
}

void ShockWave::loadParams_() {
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackAttr_m, "AttackAttr");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
    getMapUnitParam(&mIsReuseActor_m, "IsReuseActor");
}

bool ShockWave::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a5dcu, 0x1048a5e0u, 0x1009d824u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009d814u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009d804u>>(type);
}

void ShockWave::leave_() {
    void* obj_1 = botw::abi::call<void*>(0x02c1960cu, this);
    detail::vcallAt<void>(obj_1, 0x4, 0x1c);
    u32 val_2 = detail::readField<u32>(obj_1, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037a7f44u, detail::ptrOf(mActor), val_2,
                                     detail::globalPtr(0x1009d874u));
    if (res_3 == 0) {
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x3b0);
        if (val_4 == 0) {
            return;
        }
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x10);
        detail::writeField<u32>(detail::globalPtr(val_4), 0x10,
                                static_cast<u32>((val_5 & 0xffffffbfu)));
        u8 val_6 = detail::readField<u8>(detail::ptrOf(mIsReuseActor_m), 0x0);
        if (val_6 == 0) {
            return;
        }
        u32 val_7 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x364,
                                static_cast<u32>((val_7 & 0xffffdfffu)));
        return;
    } else {
        botw::abi::call<void>(0x02c1a140u, res_3, 0u);
        botw::abi::call<void>(0x02c19bfcu, res_3);
        u32 val_8 = detail::readField<u32>(detail::ptrOf(mActor), 0x3b0);
        if (val_8 == 0) {
            return;
        }
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x10);
        detail::writeField<u32>(detail::globalPtr(val_8), 0x10,
                                static_cast<u32>((val_9 & 0xffffffbfu)));
        u8 val_10 = detail::readField<u8>(detail::ptrOf(mIsReuseActor_m), 0x0);
        if (val_10 == 0) {
            return;
        }
        u32 val_11 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x364,
                                static_cast<u32>((val_11 & 0xffffdfffu)));
        return;
    }
}

BOTW_EXPORT(0x023af358, &ShockWave::calc_);
BOTW_EXPORT(0x023af470, &ShockWave::leave_);
BOTW_EXPORT(0x023aef18, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023af530, &ShockWave::loadParams_);
BOTW_EXPORT(0x023af6e4, &ShockWave::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
