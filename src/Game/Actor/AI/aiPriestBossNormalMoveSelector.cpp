#include "Game/Actor/AI/aiPriestBossNormalMoveSelector.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct PriestBossInlineParamPackBuf {
    u8 raw[0x684];
};
BOTW_CHECK_SIZE(PriestBossInlineParamPackBuf, 0x684);

class ScopedPriestBossInlineParamPack {
  public:
    ScopedPriestBossInlineParamPack() {
        botw::abi::call<void>(0x0420cbd8u, mPack.ptr(), 32u, 52u, 0x02832790u);
        fieldAt<be<s32>>(mPack.ptr(), 0x680u) = 0;
    }

    ~ScopedPriestBossInlineParamPack() {
        botw::abi::call<void>(0x0420cd64u, mPack.ptr(), 32u, 52u, 0x0283282cu, 0u, 0u);
    }

    ksys::act::ai::InlineParamPack* ptr() {
        return reinterpret_cast<ksys::act::ai::InlineParamPack*>(mPack.ptr());
    }

    void addVec3(const void* vec, u32 key_addr) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
        botw::abi::call<void>(0x030ec7dcu, mPack.ptr(), vec, key.ptr(), -1);
    }

  private:
    botw::GuestLocal<PriestBossInlineParamPackBuf> mPack;
};

} // namespace

bool PriestBossNormalMoveSelector::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

void PriestBossNormalMoveSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027fea30u, this, params);
    ScopedPriestBossInlineParamPack pack;
    pack.addVec3(rawPtr(mMoveTargetPos_d), 0x10140f80u);

    if (!botw::abi::call<void*>(0x027fe888u, this))
        return;

    void* shape_ctx = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
    const f32 marker_radius = static_cast<f32>(botw::global_at<be<f32>, 0x10140f54u>());
    const u32 marker_ok = botw::abi::call<u32>(0x02b83600u, nullptr, shape_ctx,
                                               rawPtr(mMoveTargetPos_d), marker_radius);

    void* owner = botw::abi::call<void*>(0x027fe888u, this);
    mActorMode2C = botw::abi::call<s32>(0x02b482e0u, owner, rawPtr(mActor));

    void* owner_check1 = botw::abi::call<void*>(0x027fe888u, this);
    if (fieldAt<be<s32>>(owner_check1, 0x28u) != 1) {
        void* owner_check2 = botw::abi::call<void*>(0x027fe888u, this);
        if (fieldAt<be<s32>>(owner_check2, 0x28u) != 3) {
            if (marker_ok == 0u) {
                aiSetFailed(this);
                return;
            }
            aiChangeChildRaw(this, rodataStr<0x10140f70u>(""), pack.ptr());
            return;
        }
    }

    const auto* actor_ptr = rawPtr(mActor);
    const sead::Vector3f pos = actorPosition(actor_ptr);
    const auto* player_pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);

    const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x10140f58u>());
    const f32 three = static_cast<f32>(botw::global_at<be<f32>, 0x10140f5cu>());

    f32 dx = static_cast<f32>(player_pos->x) - static_cast<f32>(pos.x);
    f32 dy = zero;
    f32 dz = static_cast<f32>(player_pos->z) - static_cast<f32>(pos.z);
    const f32 len_sq_player = std::fmaf(dx, dx, dz * dz);
    f32 dist_player = len_sq_player;
    if (len_sq_player > zero) {
        const f32 inv = invSqrt(len_sq_player);
        dx *= inv;
        dy *= inv;
        dz *= inv;
        dist_player = len_sq_player * inv;
    }

    const auto* move_target = rawPtr(mMoveTargetPos_d);
    f32 tx = static_cast<f32>(move_target->x) - static_cast<f32>(pos.x);
    f32 ty = zero;
    f32 tz = static_cast<f32>(move_target->z) - static_cast<f32>(pos.z);
    const f32 len_sq_target = std::fmaf(tx, tx, tz * tz);
    f32 dist_target = len_sq_target;
    if (len_sq_target > zero) {
        const f32 inv = invSqrt(len_sq_target);
        tx *= inv;
        ty *= inv;
        tz *= inv;
        dist_target = len_sq_target * inv;
    }

    const f32 dot = std::fmaf(dz, tz, dx * tx + dy * ty);
    if (marker_ok != 0u) {
        const f32 thresh = static_cast<f32>(botw::global_at<be<f32>, 0x10140f64u>());
        if ((!(dot < thresh) && !(dist_target > dist_player)) || !(dist_target > three)) {
            aiChangeChildRaw(this, rodataStr<0x10140f70u>(""), pack.ptr());
            return;
        }
    }

    botw::GuestLocal<sead::Vector3f> dir_to_player;
    dir_to_player->x = dx;
    dir_to_player->y = dy;
    dir_to_player->z = dz;
    botw::GuestLocal<sead::Vector3f> side_dir;
    botw::abi::call<void>(0x03c6fc8cu, dir_to_player.ptr(),
                          botw::global_ptr_at<sead::Vector3f, 0x10549de8u>(), side_dir.ptr());

    f32 sx = static_cast<f32>(side_dir->x);
    f32 sy = static_cast<f32>(side_dir->y);
    f32 sz = static_cast<f32>(side_dir->z);
    const f32 len_sq_side = std::fmaf(sz, sz, std::fmaf(sx, sx, sy * sy));
    if (len_sq_side > zero) {
        const f32 inv = invSqrt(len_sq_side);
        sx *= inv;
        sy *= inv;
        sz *= inv;
        side_dir->x = sx;
        side_dir->y = sy;
        side_dir->z = sz;
    }

    const f32 side_dot = std::fmaf(sz, tz, sx * tx + sy * ty);
    botw::GuestLocal<sead::Vector3f> move_pos;
    botw::GuestLocal<sead::Vector3f> probe_pos;
    if (side_dot > zero) {
        move_pos->x = static_cast<f32>(pos.x) + sx;
        move_pos->y = static_cast<f32>(pos.y) + sy;
        move_pos->z = static_cast<f32>(pos.z) + sz;
        probe_pos->x = std::fmaf(sx, three, static_cast<f32>(pos.x));
        probe_pos->y = std::fmaf(sy, three, static_cast<f32>(pos.y));
        probe_pos->z = std::fmaf(sz, three, static_cast<f32>(pos.z));
    } else {
        const f32 neg_one = static_cast<f32>(botw::global_at<be<f32>, 0x10140f68u>());
        const f32 neg_three = static_cast<f32>(botw::global_at<be<f32>, 0x10140f6cu>());
        move_pos->x = std::fmaf(sx, neg_one, static_cast<f32>(pos.x));
        move_pos->y = std::fmaf(sy, neg_one, static_cast<f32>(pos.y));
        move_pos->z = static_cast<f32>(pos.z) - sz;
        probe_pos->x = std::fmaf(sx, neg_three, static_cast<f32>(pos.x));
        probe_pos->y = std::fmaf(sy, neg_three, static_cast<f32>(pos.y));
        probe_pos->z = std::fmaf(sz, neg_three, static_cast<f32>(pos.z));
    }

    pack.addVec3(move_pos.ptr(), 0x10140f90u);
    void* shape_ctx2 = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
    const u32 marker_ok2 =
        botw::abi::call<u32>(0x02b83600u, nullptr, shape_ctx2, probe_pos.ptr(), marker_radius);
    if (marker_ok2 == 0u) {
        aiSetFailed(this);
        return;
    }
    aiChangeChildRaw(this, rodataStr<0x10140f78u>(""), pack.ptr());
}

void PriestBossNormalMoveSelector::calc_() {
    botw::abi::call<void>(0x027fea34u, this);
    if (aiIsChildFinished(this) || aiIsChildFailed(this))
        return;
    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child))
        aiSetFinished(this);
}

void PriestBossNormalMoveSelector::leave_() { botw::abi::call<void>(0x027fea38u, this); }

bool PriestBossNormalMoveSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d4b0u, 0x1048d4acu, 0x10140f44u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x10140f34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10140f24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10140f14u>>(type);
}

void PriestBossNormalMoveSelector::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this);
    getDynamicParam(&mMoveTargetPos_d, "MoveTargetPos");
}

BOTW_EXPORT(0x0283258c, &PriestBossNormalMoveSelector::loadParams_);
BOTW_EXPORT(0x02831f1c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027fe828u>);
BOTW_EXPORT(0x02831f70, &PriestBossNormalMoveSelector::init_);
BOTW_EXPORT(0x02831f74, &PriestBossNormalMoveSelector::enter_);
BOTW_EXPORT(0x028324c8, &PriestBossNormalMoveSelector::calc_);
BOTW_EXPORT(0x02832588, &PriestBossNormalMoveSelector::leave_);
BOTW_EXPORT(0x02832a78, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02832ab4, &aiPostLeave);
BOTW_EXPORT(0x02832ac0, &PriestBossNormalMoveSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
