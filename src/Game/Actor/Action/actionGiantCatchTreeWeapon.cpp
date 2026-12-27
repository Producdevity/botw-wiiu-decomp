// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantCatchTreeWeapon.h"

#include <array>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

namespace {

struct GiantTreeActorView {
    BOTW_PAD(0x00, 0xee4);
    gptr<void> mWeaponMgr{};
};
BOTW_CHECK_OFFSET(GiantTreeActorView, mWeaponMgr, 0xee4);

struct GiantHeldWeaponView {
    BOTW_PAD(0x00, 0x70);
    be<u8> mHeldFlag{};
};
BOTW_CHECK_OFFSET(GiantHeldWeaponView, mHeldFlag, 0x70);

} // namespace

void GiantCatchTreeWeapon::leave_() {
    if (auto* giant = dynamicCastActor<GiantTreeActorView, 0x10486b78u, 0x10486b7cu, 0x10064064u>(
            detail::ptrOf(mActor))) {
        auto* weaponMgr = detail::ptrOf(giant->mWeaponMgr);
        void* held = weaponMgr ? detail::vcallAt<void*>(weaponMgr, 0x04, 0x3c) : nullptr;
        auto* guard = reinterpret_cast<be<u32>*>(detail::globalPtr(0x10486b34u));
        auto* typeInfo = reinterpret_cast<be<u32>*>(detail::globalPtr(0x10486b38u));
        if (static_cast<u32>(*guard) == 0) {
            *guard = 1u;
            *typeInfo = 0x10064024u;
        }
        if (held && detail::vcallAt<u32>(held, 0x00, 0x14, typeInfo) != 0) {
            reinterpret_cast<GiantHeldWeaponView*>(held)->mHeldFlag = 0;
        }
    }
    botw::abi::call<void>(0x02135394u, this);
}

void GiantCatchTreeWeapon::loadParams_() {
    botw::abi::call<void>(0x02134becu, this); // base::loadParams_
    getStaticParam(&mCatchPosOffset_s, "CatchPosOffset");
}

bool GiantCatchTreeWeapon::init_(sead::Heap* heap) { return true; }

bool GiantCatchTreeWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890f0u, 0x104890f4u, 0x10064014u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b74u, 0x10487b70u, 0x10064004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10063ff4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10063fd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10063fc4u>>(type);
}

void GiantCatchTreeWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021341f0u, this, params);
}

void GiantCatchTreeWeapon::calc_() {
    botw::abi::call<void>(0x0213456cu, this);

    auto* giant = dynamicCastActor<GiantTreeActorView, 0x10486b78u, 0x10486b7cu, 0x10064064u>(
        detail::ptrOf(mActor));
    if (giant == nullptr)
        return;

    auto* weapon_mgr = detail::ptrOf(giant->mWeaponMgr);
    void* held = weapon_mgr ? detail::vcallAt<void*>(weapon_mgr, 0x04, 0x3c) : nullptr;
    auto* guard = reinterpret_cast<be<u32>*>(detail::globalPtr(0x10486b34u));
    auto* type_info = reinterpret_cast<be<u32>*>(detail::globalPtr(0x10486b38u));
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *type_info = 0x10064024u;
    }
    if (held != nullptr && detail::vcallAt<u32>(held, 0x00, 0x14, type_info) == 0u) {
        held = nullptr;
    }

    if (held != nullptr &&
        botw::abi::call<u32>(0x029534d8u, detail::ptrOf(mActor), 44u, 0u, 0u, 0u) != 0u) {
        botw::GuestLocal<actor::ActorAccess::Data> access{};
        void* const target_link = detail::readPtr(this, 0x18);
        if (detail::readField<s32>(target_link, 0x04) == -1) {
            botw::abi::call<void>(0x031f9dc0u, access.ptr(), nullptr);
        } else {
            void* const handle = detail::readPtr(target_link, 0x00);
            void* const lock = botw::abi::call<void*>(0x0378d87cu, handle);
            void* proc = botw::abi::call<void*>(0x0378d8dcu, handle,
                                                detail::readField<u32>(target_link, 0x04),
                                                detail::readField<u8>(target_link, 0x08));
            if (proc != nullptr) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x10063fe4u);
                }
                if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u)
                    proc = nullptr;
                botw::abi::call<void>(0x031f9dc0u, access.ptr(), proc);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        }

        botw::GuestLocal<sead::Vector3f> pos{};
        void* const mgr = detail::readGlobalPtr(0x1046d6d8u);
        void* const sub14 = (mgr != nullptr) ? detail::readPtr(mgr, 0x14) : nullptr;
        if (sub14 == nullptr) {
            const void* weapon_mtx = botw::abi::call<const void*>(0x030e3a9cu, access.ptr());
            detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(weapon_mtx, 0x0c));
            detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(weapon_mtx, 0x1c));
            detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(weapon_mtx, 0x2c));
        } else {
            botw::GuestLocal<sead::Vector3f> neg_vec{};
            detail::writeField<u32>(neg_vec.ptr(), 0x0,
                                    detail::readField<u32>(sub14, 0x35c) ^ 0x80000000u);
            detail::writeField<u32>(neg_vec.ptr(), 0x4,
                                    detail::readField<u32>(sub14, 0x360) ^ 0x80000000u);
            detail::writeField<u32>(neg_vec.ptr(), 0x8,
                                    detail::readField<u32>(sub14, 0x364) ^ 0x80000000u);

            const f32 scale = detail::readGlobal<f32>(0x10064074u);
            botw::GuestLocal<sead::Vector3f> scaled_vec{};
            scaled_vec->x = detail::readField<f32>(sub14, 0x374) * scale;
            scaled_vec->y = detail::readField<f32>(sub14, 0x378) * scale;
            scaled_vec->z = detail::readField<f32>(sub14, 0x37c) * scale;

            botw::GuestLocal<std::array<be<f32>, 9>> rot_mtx{};
            botw::abi::call<void>(0x020344ecu, rot_mtx.ptr(), scaled_vec.ptr());

            const f32 nx = static_cast<f32>(neg_vec->x);
            const f32 ny = static_cast<f32>(neg_vec->y);
            const f32 nz = static_cast<f32>(neg_vec->z);
            const auto& m = *rot_mtx;
            const f32 rx =
                std::fmaf(static_cast<f32>(m[6]), nz,
                          std::fmaf(static_cast<f32>(m[3]), ny, static_cast<f32>(m[0]) * nx));
            const f32 ry =
                std::fmaf(static_cast<f32>(m[7]), nz,
                          std::fmaf(static_cast<f32>(m[4]), ny, static_cast<f32>(m[1]) * nx));
            const f32 rz =
                std::fmaf(nz, static_cast<f32>(m[8]),
                          std::fmaf(nx, static_cast<f32>(m[2]), ny * static_cast<f32>(m[5])));
            neg_vec->x = rx;
            neg_vec->y = ry;
            neg_vec->z = rz;

            const void* weapon_mtx = botw::abi::call<const void*>(0x030e3a9cu, access.ptr());
            botw::abi::call<void>(0x03c6fdb4u, weapon_mtx, neg_vec.ptr(), pos.ptr());
        }

        void* const model = detail::readPtr(detail::ptrOf(mActor), 0x330);
        botw::GuestLocal<actor::Mtx34> inv_mtx{};
        botw::abi::call<void>(0x03c6ff74u, detail::fieldPtr(model, 0x34), inv_mtx.ptr());
        botw::abi::call<void>(0x03c6fdb4u, inv_mtx.ptr(), pos.ptr(), pos.ptr());

        auto* held_view = reinterpret_cast<GiantHeldWeaponView*>(held);
        held_view->mHeldFlag = static_cast<u8>(static_cast<u8>(held_view->mHeldFlag) | 1u);
        detail::writeField<u32>(held, 0x74, 1u);
        detail::writeField<u32>(held, 0x98, detail::readField<u32>(pos.ptr(), 0x0));
        detail::writeField<u32>(held, 0x9c, detail::readField<u32>(pos.ptr(), 0x4));
        detail::writeField<u32>(held, 0xa0, detail::readField<u32>(pos.ptr(), 0x8));

        const void* catch_offset = detail::ptrOf(mCatchPosOffset_s);
        detail::writeField<u32>(held, 0xa4, detail::readField<u32>(catch_offset, 0x0));
        detail::writeField<u32>(held, 0xa8, detail::readField<u32>(catch_offset, 0x4));
        detail::writeField<u32>(held, 0xac, detail::readField<u32>(catch_offset, 0x8));

        void* const actor_mtx = detail::fieldPtr(detail::ptrOf(mActor), 0x1f8);
        botw::abi::call<void>(0x03c6fdb4u, actor_mtx, pos.ptr(), pos.ptr());
        botw::GuestLocal<sead::Vector3f> out_offset{};
        botw::abi::call<void>(0x03c6fdb4u, actor_mtx, catch_offset, out_offset.ptr());
        botw::abi::call<void>(0x02950880u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
    }

    if (botw::abi::call<u32>(0x02953444u, detail::ptrOf(mActor), 44u, 0u, 0u, 0u) != 0u) {
        reinterpret_cast<GiantHeldWeaponView*>(held)->mHeldFlag = 0u;
    }
}

BOTW_EXPORT(0x02259c24, &GiantCatchTreeWeapon::enter_);
BOTW_EXPORT(0x02259c28, &GiantCatchTreeWeapon::calc_);
BOTW_EXPORT(0x0225a0c0, &GiantCatchTreeWeapon::leave_);
BOTW_EXPORT(0x0225a1f4, &GiantCatchTreeWeapon::loadParams_);

BOTW_EXPORT(0x02259c1c, &GiantCatchTreeWeapon::init_);
BOTW_EXPORT(0x0225a5b8, &GiantCatchTreeWeapon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02259b54,
            &constructActionWithPad<GiantCatchTreeWeapon, 0x100640a8u, 0x0213410cu, 0x54u>);

} // namespace uking::action
