#include "Game/Actor/AI/aiPriestBossWarpToSafePos.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

using PriestBossActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485ce0u, 0x10485ce4u, 0x10143bd8u>;

struct PriestBossInlineParamPackStorage {
    u8 mEntries[0x680];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(PriestBossInlineParamPackStorage, 0x684);

void copyVec3Words(sead::Vector3f* dst, const void* src, u32 x_off, u32 y_off, u32 z_off) {
    fieldAt<be<u32>>(dst, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(src, x_off));
    fieldAt<be<u32>>(dst, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(src, y_off));
    fieldAt<be<u32>>(dst, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(src, z_off));
}

} // namespace

bool PriestBossWarpToSafePos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

void PriestBossWarpToSafePos::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027fea30u, this, params);

    if (void* model = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
        botw::GuestLocal<sead::Vector3f> vel{};
        botw::abi::call<void>(0x0344a890u, model, vel.ptr());
        const f32 scale = static_cast<f32>(botw::global_at<be<f32>, 0x10143be8u>());
        vel->x = static_cast<f32>(vel->x) * scale;
        vel->y = static_cast<f32>(vel->y) * scale;
        vel->z = static_cast<f32>(vel->z) * scale;
        botw::abi::call<void>(0x0344ae90u, model, vel.ptr());
    }

    if (void* boss = dynamicCast<PriestBossActorTypeNode>(rawPtr(mActor), 0xe8u)) {
        if ((fieldAt<u8>(boss, 0x708u) & 1u) != 0u)
            botw::abi::call<void>(0x02af4174u, boss, 0u);
    }

    botw::GuestLocal<PriestBossInlineParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x0284390cu);
    pack->mCount = 0;

    void* owner = botw::abi::call<void*>(0x027fe888u, this);
    botw::GuestLocal<sead::Vector3f> safe_pos{};
    if (botw::abi::call<u32>(0x02b483f8u, owner, safe_pos.ptr()) == 0u) {
        copyVec3Words(safe_pos.ptr(), botw::global_ptr_at<u8, 0x10549dd0u>(), 0x0u, 0x4u, 0x8u);
    }

    safe_pos->y = static_cast<f32>(safe_pos->y) + static_cast<f32>(*rawPtr(mOffsetY_s));
    safe_pos->z = static_cast<f32>(safe_pos->z) + static_cast<f32>(*rawPtr(mOffsetZ_s));
    copyVec3Words(rawPtr(mTargetPos_a), safe_pos.ptr(), 0x0u, 0x4u, 0x8u);
    *rawPtr(mIsWarp_a) = true;

    owner = botw::abi::call<void*>(0x027fe888u, this);
    if (owner != nullptr && static_cast<s32>(fieldAt<be<s32>>(owner, 0x28u)) == 3) {
        botw::GuestLocal<sead::Vector3f> dir{};
        copyVec3Words(dir.ptr(), rawPtr(mActor), 0x200u, 0x210u, 0x220u);

        sead::Vector3f player_pos{};
        if (void* player_mgr = rawPtr(botw::global_at<gptr<void>, 0x10463f38u>())) {
            const auto* pos = virtualCall<const sead::Vector3f*>(player_mgr, 0u, 1u);
            if (!std::isnan(static_cast<f32>(pos->x)) && !std::isnan(static_cast<f32>(pos->y)) &&
                !std::isnan(static_cast<f32>(pos->z))) {
                player_pos = *pos;
            }
        }

        if (!std::isnan(static_cast<f32>(player_pos.x)) &&
            !std::isnan(static_cast<f32>(player_pos.y)) &&
            !std::isnan(static_cast<f32>(player_pos.z))) {
            const auto& center = botw::global_at<sead::Vector3f, 0x1050ba8cu>();
            dir->x = static_cast<f32>(player_pos.x) - static_cast<f32>(center.x);
            dir->z = static_cast<f32>(player_pos.z) - static_cast<f32>(center.z);
            const f32 sq_xz = std::fmaf(static_cast<f32>(dir->x), static_cast<f32>(dir->x),
                                        static_cast<f32>(dir->z) * static_cast<f32>(dir->z));
            const f32 zero_f = static_cast<f32>(botw::global_at<be<f32>, 0x10143becu>());
            fieldAt<be<u32>>(dir.ptr(), 0x4u) =
                static_cast<u32>(botw::global_at<be<u32>, 0x10143becu>());
            if (sq_xz > zero_f) {
                const f32 inv = invSqrt(sq_xz);
                dir->x = static_cast<f32>(dir->x) * inv;
                dir->y = static_cast<f32>(dir->y) * inv;
                dir->z = static_cast<f32>(dir->z) * inv;
            }
            const f32 dist = static_cast<f32>(botw::global_at<be<f32>, 0x10143bf8u>());
            safe_pos->x = std::fmaf(static_cast<f32>(dir->x), dist, static_cast<f32>(safe_pos->x));
            safe_pos->y = std::fmaf(static_cast<f32>(dir->y), dist, static_cast<f32>(safe_pos->y));
            safe_pos->z = std::fmaf(static_cast<f32>(dir->z), dist, static_cast<f32>(safe_pos->z));
        }

        botw::GuestLocal<sead::SafeString> dir_key(rodataStr<0x10143c10u>(""));
        botw::abi::call<void>(ksys::act::ai::InlineParamPack::kAddVec3, pack.ptr(), dir.ptr(),
                              dir_key.ptr(), -1);
    }

    botw::GuestLocal<sead::SafeString> pos_key1(rodataStr<0x10143c20u>(""));
    botw::abi::call<void>(ksys::act::ai::InlineParamPack::kAddVec3, pack.ptr(), safe_pos.ptr(),
                          pos_key1.ptr(), -1);
    botw::GuestLocal<sead::SafeString> pos_key2(rodataStr<0x10143c04u>(""));
    botw::abi::call<void>(ksys::act::ai::InlineParamPack::kAddVec3, pack.ptr(), safe_pos.ptr(),
                          pos_key2.ptr(), -1);

    aiChangeChildRaw(this, rodataStr<0x10143bfcu>(""),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x028439a8u, 0u, 0u);
}

void PriestBossWarpToSafePos::calc_() {
    botw::abi::call<void>(0x027fea34u, this);
    if (aiIsChildFinished(this) || aiIsChildFailed(this))
        return;

    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsChildFinished(child))
            aiSetFinished(this);
        else
            aiSetFailed(this);
        return;
    }

    if (aiIsChildChangeable(child))
        mFlags.set(Flag_Changeable);
}

void PriestBossWarpToSafePos::leave_() { botw::abi::call<void>(0x027fea38u, this); }

bool PriestBossWarpToSafePos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d5d4u, 0x1048d5d0u, 0x10143bb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x10143ba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10143b98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10143b88u>>(type);
}

BOTW_EXPORT(0x02843248, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027fe828u>);
BOTW_EXPORT(0x0284329c, &PriestBossWarpToSafePos::init_);
BOTW_EXPORT(0x028432a0, &PriestBossWarpToSafePos::enter_);
BOTW_EXPORT(0x028436c0, &PriestBossWarpToSafePos::calc_);
BOTW_EXPORT(0x028437f8, &PriestBossWarpToSafePos::leave_);
BOTW_EXPORT(0x02843a64, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02843aa0, &aiPostLeave);
BOTW_EXPORT(0x02843aac, &PriestBossWarpToSafePos::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
