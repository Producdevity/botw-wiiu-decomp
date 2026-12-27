#include "Game/Actor/AI/aiLastBossShootGaleArrowRoot.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1011daa0u>;
using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1011da60u>;

struct GaleMtx34 {
    be<u32> m[3][4]{};
};
BOTW_CHECK_SIZE(GaleMtx34, 0x30);

struct GaleMtx33 {
    be<f32> m[3][3]{};
};
BOTW_CHECK_SIZE(GaleMtx33, 0x24);

struct ActorAcquireHandle {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(ActorAcquireHandle, 0x0c);

struct FixedString48 {
    u8 data[48]{};
};
BOTW_CHECK_SIZE(FixedString48, 0x30);

struct EnemyLinkView {
    BOTW_PAD(0x0, 0xbf0);
    be<u32> subBf0;
};
BOTW_CHECK_OFFSET(EnemyLinkView, subBf0, 0xbf0);

struct ActorLinkData {
    gptr<void> mgr;
    be<s32> handleId;
    be<u8> handleFlag;
    u8 pad9[3];
};
BOTW_CHECK_OFFSET(ActorLinkData, mgr, 0x0);
BOTW_CHECK_OFFSET(ActorLinkData, handleId, 0x4);
BOTW_CHECK_OFFSET(ActorLinkData, handleFlag, 0x8);

} // namespace

void LastBossShootGaleArrowRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027233b4u, this, params);

    auto* enemy =
        reinterpret_cast<EnemyLinkView*>(dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xe8u));
    if (enemy == nullptr)
        return;

    mArrowName.callAssureTermination();
    botw::GuestLocal<FixedString48> fmt_buf{};
    botw::abi::call<void>(0x02722898u, fmt_buf.ptr(), rodataStr<0x1011dae8u>("%s_%d"),
                          mArrowName.cstr(), static_cast<s32>(mArrowIdx));

    botw::GuestLocal<ActorAcquireHandle> ref{};
    ref.ptr()->flag0 = 0u;
    ref.ptr()->ptr4 = 0u;
    ref.ptr()->flag8 = 0u;

    auto* link = botw::abi::call<ActorLinkData*>(0x031271f0u, &enemy->subBf0, fmt_buf.ptr());
    if (static_cast<s32>(link->handleId) != -1) {
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
        void* target =
            botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr), static_cast<s32>(link->handleId),
                                   static_cast<u32>(link->handleFlag));
        if (target != nullptr) {
            target = dynamicCast<ActorTypeNode>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
        }
        if (lock != nullptr) {
            botw::abi::call<void>(0x030bb69cu, lock);
        }
    } else {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    }

    if (static_cast<u32>(ref.ptr()->ptr4) != 0u) {
        botw::GuestLocal<sead::SafeString> bone_key(rodataStr<0x1011daf0u>("Weapon_R"));
        void* skel = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x330u));
        const u32 bone_packed = botw::abi::call<u32>(0x03985f28u, skel, bone_key.ptr());
        const s32 bone_hi = static_cast<s32>(bone_packed) >> 16;
        const s32 bone_lo = static_cast<s16>(bone_packed & 0xffffu);

        botw::GuestLocal<GaleMtx34> bone_mtx{};
        if (bone_hi != -1 && bone_lo != -1) {
            void* cur_skel = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x330u));
            const u32 count = static_cast<u32>(fieldAt<be<u32>>(cur_skel, 0x1cu));
            const u32 u_hi = static_cast<u32>(bone_hi);
            void* slot = nullptr;
            if (u_hi < count) {
                void* arr = rawPtr(fieldAt<gptr<void>>(cur_skel, 0x24u));
                slot = rawPtr(fieldAt<gptr<void>>(arr, u_hi * 4u));
            }
            void* elem = rawPtr(fieldAt<gptr<void>>(slot, 0x0u));
            virtualCall<void>(elem, 0x74u, 13u, bone_mtx.ptr(), bone_lo);
        } else {
            void* actor_mtx = reinterpret_cast<u8*>(rawPtr(mActor)) + 0x1f8u;
            botw::abi::call<void>(0x03c6fe5cu, actor_mtx, bone_mtx.ptr());
        }

        const f32 base_x = std::bit_cast<f32>(static_cast<u32>(bone_mtx->m[0][3]));
        const f32 base_y = std::bit_cast<f32>(static_cast<u32>(bone_mtx->m[1][3]));
        const f32 base_z = std::bit_cast<f32>(static_cast<u32>(bone_mtx->m[2][3]));

        const f32 r00 = std::bit_cast<f32>(static_cast<u32>(bone_mtx->m[0][0]));
        const f32 r01 = std::bit_cast<f32>(static_cast<u32>(bone_mtx->m[0][1]));
        const f32 r02 = std::bit_cast<f32>(static_cast<u32>(bone_mtx->m[0][2]));
        const f32 r10 = std::bit_cast<f32>(static_cast<u32>(bone_mtx->m[1][0]));
        const f32 r11 = std::bit_cast<f32>(static_cast<u32>(bone_mtx->m[1][1]));
        const f32 r12 = std::bit_cast<f32>(static_cast<u32>(bone_mtx->m[1][2]));
        const f32 r20 = std::bit_cast<f32>(static_cast<u32>(bone_mtx->m[2][0]));
        const f32 r21 = std::bit_cast<f32>(static_cast<u32>(bone_mtx->m[2][1]));
        const f32 r22 = std::bit_cast<f32>(static_cast<u32>(bone_mtx->m[2][2]));

        botw::GuestLocal<GaleMtx33> rot_mtx{};
        botw::abi::call<void>(0x020344ecu, rot_mtx.ptr(),
                              botw::global_ptr_at<const u8, 0x104e15c0u>());

        const f32 off_x = static_cast<f32>(botw::global_at<be<f32>, 0x104e15b4u>());
        const f32 off_y = static_cast<f32>(botw::global_at<be<f32>, 0x104e15b8u>());
        const f32 off_z = static_cast<f32>(botw::global_at<be<f32>, 0x104e15bcu>());

        const f32 tx = std::fmaf(r02, off_z, std::fmaf(r00, off_x, r01 * off_y));
        const f32 ty = std::fmaf(r12, off_z, std::fmaf(r10, off_x, r11 * off_y));
        const f32 tz = std::fmaf(r22, off_z, std::fmaf(r20, off_x, r21 * off_y));

        const f32 b00 = static_cast<f32>(rot_mtx->m[0][0]);
        const f32 b01 = static_cast<f32>(rot_mtx->m[0][1]);
        const f32 b02 = static_cast<f32>(rot_mtx->m[0][2]);
        const f32 b10 = static_cast<f32>(rot_mtx->m[1][0]);
        const f32 b11 = static_cast<f32>(rot_mtx->m[1][1]);
        const f32 b12 = static_cast<f32>(rot_mtx->m[1][2]);
        const f32 b20 = static_cast<f32>(rot_mtx->m[2][0]);
        const f32 b21 = static_cast<f32>(rot_mtx->m[2][1]);
        const f32 b22 = static_cast<f32>(rot_mtx->m[2][2]);

        const f32 ux = std::fmaf(b02, tz, std::fmaf(b00, tx, b01 * ty));
        const f32 uy = std::fmaf(b12, tz, std::fmaf(b10, tx, b11 * ty));
        const f32 uz = std::fmaf(b22, tz, std::fmaf(b20, tx, b21 * ty));

        const f32 final_x = base_x + ux;
        const f32 final_y = base_y + uy;
        const f32 final_z = base_z + uz;

        botw::abi::call<void>(0x030e5958u, ref.ptr(), rawPtr(mActor), 0u);

        botw::GuestLocal<GaleMtx34> out_mtx{};
        for (u32 r = 0u; r < 3u; ++r) {
            for (u32 c = 0u; c < 3u; ++c) {
                out_mtx->m[r][c] = bone_mtx->m[r][c];
            }
        }
        out_mtx->m[0][3] = std::bit_cast<u32>(final_x);
        out_mtx->m[1][3] = std::bit_cast<u32>(final_y);
        out_mtx->m[2][3] = std::bit_cast<u32>(final_z);

        botw::abi::call<u32>(0x030e0e24u, ref.ptr(), out_mtx.ptr(), 0u, 0u, 0u, 0u, 0u,
                             0xffffffffu);
    }

    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

void LastBossShootGaleArrowRoot::leave_() {
    botw::abi::call<void>(0x02724a1cu, this);
    if (static_cast<s32>(mArrowIdx) != 0)
        return;

    auto* enemy =
        reinterpret_cast<EnemyLinkView*>(dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xe8u));
    if (enemy != nullptr) {
        virtualCall<void>(&mArrowName, 0x4u, 2);
        botw::GuestLocal<FixedString48> fmt_buf{};
        botw::abi::call<void>(0x02722898u, fmt_buf.ptr(), rodataStr<0x1011dafcu>("%s_%d"),
                              mArrowName.cstr(), static_cast<u32>(mArrowIdx));
        const u32 link_res = botw::abi::call<u32>(0x031271f0u, &enemy->subBf0, fmt_buf.ptr());
        if (botw::abi::call<u32>(0x0378db34u, link_res) != 0u) {
            botw::GuestLocal<ActorAcquireHandle> ref{};
            ref.ptr()->flag0 = 0u;
            ref.ptr()->ptr4 = 0u;
            ref.ptr()->flag8 = 0u;

            auto* link =
                botw::abi::call<ActorLinkData*>(0x031271f0u, &enemy->subBf0, fmt_buf.ptr());
            if (static_cast<s32>(link->handleId) != -1) {
                void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
                void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr),
                                                      static_cast<s32>(link->handleId),
                                                      static_cast<u32>(link->handleFlag));
                if (target != nullptr) {
                    target = dynamicCast<ActorTypeNode>(target, 0xe8u);
                    botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);
            } else {
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
            }
            botw::abi::call<void>(0x030e0bd0u, ref.ptr(), 0u);
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        }
    }

    if (botw::abi::call<u32>(0x0378af4cu, rawPtr(mActor)) != 0u) {
        botw::abi::call<void>(0x0378b19cu, rawPtr(mActor), 0u);
    }
}

bool LastBossShootGaleArrowRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027231fcu, this, heap);
}

void LastBossShootGaleArrowRoot::calc_() { botw::abi::call<void>(0x0272470cu, this); }

bool LastBossShootGaleArrowRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8ecu, 0x1048c8f0u, 0x1011da70u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c0d0u, 0x1048c0ccu, 0x1011da50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011d9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011d9c8u>>(type);
}

void LastBossShootGaleArrowRoot::loadParams_() { botw::abi::call<void>(0x02724aa4u, this); }

BOTW_EXPORT(0x02721f4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02722ee0u>);
BOTW_EXPORT(0x02721fa0, &LastBossShootGaleArrowRoot::init_);
BOTW_EXPORT(0x02721fa4, &LastBossShootGaleArrowRoot::enter_);
BOTW_EXPORT(0x02722438, &LastBossShootGaleArrowRoot::calc_);
BOTW_EXPORT(0x0272243c, &LastBossShootGaleArrowRoot::leave_);
BOTW_EXPORT(0x02722c2c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02722c68, &aiPostLeave);
BOTW_EXPORT(0x02722c74, &LastBossShootGaleArrowRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0272263c, &LastBossShootGaleArrowRoot::loadParams_);

} // namespace uking::ai
