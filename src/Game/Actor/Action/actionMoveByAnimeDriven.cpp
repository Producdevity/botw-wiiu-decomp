// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveByAnimeDriven.h"

#include <array>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

bool safeStringsEqual(const sead::SafeString& lhs, const sead::SafeString& rhs, u8 null_ch) {
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    const char* const lhs_str = lhs.cstr();
    rhs.callAssureTermination();
    const char* const rhs_str = rhs.cstr();
    if (lhs_str == rhs_str) {
        return true;
    }
    for (s32 i = 0; i <= sead::SafeString::kMaxLength; ++i) {
        const u8 lc = detail::readField<u8>(lhs_str, i);
        const u8 rc = detail::readField<u8>(rhs_str, i);
        if (lc != rc) {
            return false;
        }
        if (lc == null_ch) {
            return true;
        }
    }
    return false;
}

} // namespace

void MoveByAnimeDriven::loadParams_() {
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getStaticParam(&mTargetBoneName_s, "TargetBoneName");
}

bool MoveByAnimeDriven::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487558u, 0x1048755cu, 0x1007cf64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007cf54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007cf44u>>(type);
}

void MoveByAnimeDriven::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x28, 0u);
    void* anim = detail::readPtr(detail::ptrOf(mActor), 0x394);
    if (anim == nullptr) {
        setFailed();
        return;
    }

    const char* as_name = detail::vcallAt<const char*>(this, 0x0c, 0x104);
    botw::abi::call<void>(
        0x037946f0u, this, as_name,
        static_cast<u32>(detail::readField<u8>(detail::ptrOf(mIsIgnoreSameAS_s), 0)), 0u, 0u,
        detail::readGlobal<f32>(0x1007cf74u));

    botw::GuestLocal<std::array<be<u32>, 2>> str_pair;
    (*str_pair)[0] = detail::readGlobal<u32>(0x1007cf3cu);
    (*str_pair)[1] = detail::readGlobal<u32>(0x1007cf40u);
    if (botw::abi::call<u32>(0x03712d8cu, anim, 0u, 0u, str_pair.ptr()) == 0u) {
        setFailed();
        return;
    }

    const u8 null_ch = detail::readGlobal<u8>(0x10263a00u);
    if (detail::readField<u8>(mTargetBoneName_s.cstr(), 0) != null_ch) {
        botw::GuestLocal<sead::SafeString> cur_bone(detail::globalPtr<const char>(0x1007cf78u));
        const s16 bone_a = detail::readField<s16>(anim, 0x0c);
        const s16 bone_b = detail::readField<s16>(anim, 0x0e);
        if (bone_a != -1 && bone_b != -1) {
            const u32 idx = static_cast<u32>(static_cast<s32>(bone_a));
            void* sub330 = detail::readPtr(detail::ptrOf(mActor), 0x330);
            void* entry = nullptr;
            if (idx < detail::readField<u32>(sub330, 0x1c)) {
                entry = detail::readPtr(detail::readPtr(sub330, 0x24), static_cast<s32>(idx * 4u));
            }
            void* model = detail::readPtr(entry, 0);
            botw::GuestLocal<sead::SafeString> tmp_name;
            detail::vcallAt<void>(model, 0x74, 0x44, tmp_name.ptr());
            botw::abi::call<void>(0x030b0cb8u, cur_bone.ptr(), tmp_name.ptr());
        }
        if (!safeStringsEqual(*cur_bone, mTargetBoneName_s, null_ch)) {
            botw::abi::call<void>(0x0370ea1cu, anim, &mTargetBoneName_s);
            detail::writeField<u8>(this, 0x28, 1u);
            botw::GuestLocal<std::array<be<u32>, 2>> str_pair2;
            (*str_pair2)[0] = detail::readGlobal<u32>(0x1007cf3cu);
            (*str_pair2)[1] = detail::readGlobal<u32>(0x1007cf40u);
            if (botw::abi::call<u32>(0x03712d8cu, anim, 0u, 0u, str_pair2.ptr()) == 0u ||
                detail::readField<s16>(anim, 0x0c) == -1 ||
                detail::readField<s16>(anim, 0x0e) == -1) {
                setFailed();
                return;
            }
        }
    }

    if (detail::readBool(*detail::ptrOf(mIsChangeable_s))) {
        mFlags.set(Flag_Changeable);
    }
}

void MoveByAnimeDriven::calc_() {
    void* anim = detail::readPtr(detail::ptrOf(mActor), 0x394);
    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (anim == nullptr || phys == nullptr) {
        setFailed();
        return;
    }

    const s32 state = botw::abi::call<s32>(0x0344a464u, phys);
    const char* as_name = nullptr;
    if (state == 3) {
        const void* trans_ptr = botw::abi::call<const void*>(0x0370eda4u, anim);
        botw::GuestLocal<sead::Vector3f> pos;
        pos->x = detail::readField<f32>(trans_ptr, 0x0);
        pos->y = detail::readField<f32>(trans_ptr, 0x4);
        pos->z = detail::readField<f32>(trans_ptr, 0x8);

        const void* rot_ptr = botw::abi::call<const void*>(0x0370edecu, anim);
        botw::GuestLocal<sead::Vector3f> rot;
        rot->x = detail::readField<f32>(rot_ptr, 0x0);
        rot->y = detail::readField<f32>(rot_ptr, 0x4);
        rot->z = detail::readField<f32>(rot_ptr, 0x8);

        botw::abi::call<void>(0x03c6fe08u, detail::fieldPtr(detail::ptrOf(mActor), 0x1f8),
                              pos.ptr(), pos.ptr());

        f32 px = static_cast<f32>(pos->x);
        f32 py = static_cast<f32>(pos->y);
        f32 pz = static_cast<f32>(pos->z);
        f32 dist = std::fmaf(pz, pz, std::fmaf(px, px, py * py));
        const f32 zero_f = detail::readGlobal<f32>(0x1007cf7cu);
        if (dist > zero_f) {
            const f32 inv = detail::invSqrt(dist);
            px *= inv;
            py *= inv;
            pz *= inv;
            pos->x = px;
            pos->y = py;
            pos->z = pz;
            dist *= inv;
        }
        if (px == zero_f && py == zero_f && pz == zero_f) {
            pos->x = detail::readField<f32>(phys, 0x34);
            pos->y = detail::readField<f32>(phys, 0x38);
            pos->z = detail::readField<f32>(phys, 0x3c);
        }

        botw::abi::call<void>(0x0344a2b8u, phys, detail::readGlobal<f32>(0x1007cf88u));
        botw::abi::call<void>(0x0344a2c8u, phys, zero_f);
        botw::abi::call<void>(0x0344a29cu, phys, pos.ptr());
        const f32 scale = detail::readGlobal<f32>(0x1007cf8cu);
        botw::abi::call<void>(0x03448b44u, phys, dist * scale);
        rot->x = static_cast<f32>(rot->x) * scale;
        rot->y = static_cast<f32>(rot->y) * scale;
        rot->z = static_cast<f32>(rot->z) * scale;
        botw::abi::call<void>(0x0344afc8u, phys, rot.ptr());
        as_name = detail::vcallAt<const char*>(this, 0x0c, 0x104);
    } else {
        detail::vcallAt<void>(this, 0x0c, 0x10c);
        as_name = detail::vcallAt<const char*>(this, 0x0c, 0x104);
    }

    botw::GuestLocal<sead::SafeString> cur_as(as_name);
    auto* as_slot = botw::abi::call<sead::SafeString*>(0x0370e458u, anim, 0u, 0u);
    if (as_slot->isEqual(*cur_as)) {
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u)
            setFinished();
    }
}

void MoveByAnimeDriven::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x28);
    if (val_1 == 0) {
        return;
    }
    detail::writeField<u8>(this, 0x28, static_cast<u8>(0u));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    botw::abi::tail_call<void>(0x0370ebdcu, val_2);
}

BOTW_EXPORT(0x022fa48c, &MoveByAnimeDriven::enter_);
BOTW_EXPORT(0x022fa8e0, &MoveByAnimeDriven::calc_);
BOTW_EXPORT(0x022fac4c, &MoveByAnimeDriven::leave_);
BOTW_EXPORT(0x022fa430, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022fac6c, &MoveByAnimeDriven::loadParams_);
BOTW_EXPORT(0x022fae64, &MoveByAnimeDriven::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
