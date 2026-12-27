// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossGetUpLinear.h"

#include <array>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGetUpLinear.h"
#include "Game/Actor/Action/actorCastView.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::action {

namespace {

struct SiteBossParamView {
    BOTW_PAD(0x00, 0xd8);
    gptr<void> mRbParam{};
};
BOTW_CHECK_OFFSET(SiteBossParamView, mRbParam, 0xd8);

struct SiteBossActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mSubF4{};
    BOTW_PAD(0xf8, 0x2a8);
    gptr<SiteBossParamView> mParam{};
    BOTW_PAD(0x3a4, 0xb5c);
    be<u32> mBossFlags{};
};
BOTW_CHECK_OFFSET(SiteBossActorView, mSubF4, 0xf4);
BOTW_CHECK_OFFSET(SiteBossActorView, mParam, 0x3a0);
BOTW_CHECK_OFFSET(SiteBossActorView, mBossFlags, 0xf00);

void addRayCastLayer(void* query_sub, u32 layer) {
    botw::GuestLocal<be<u32>> bit_arg(layer);
    const u32 mask = botw::abi::call<u32>(0x0332ec0cu, bit_arg.ptr());
    botw::GuestLocal<be<u32>> word_arg(layer);
    const u32 word_idx = botw::abi::call<u32>(0x0332ebe4u, word_arg.ptr());
    const s32 set_off = 0x0c + (word_idx < 2u ? static_cast<s32>(word_idx * 4u) : 0);
    detail::writeField<u32>(query_sub, set_off, detail::readField<u32>(query_sub, set_off) | mask);
    const s32 clr_off = 0x14 + (word_idx < 2u ? static_cast<s32>(word_idx * 4u) : 0);
    detail::writeField<u32>(query_sub, clr_off, detail::readField<u32>(query_sub, clr_off) & ~mask);
}

} // namespace

void SiteBossGetUpLinear::enter_(ksys::act::ai::InlineParamPack* params) {
    reinterpret_cast<GetUpLinear*>(this)->enter_(params);
    if (detail::readBool(*detail::ptrOf(mIsRestoreRigidBody_s))) {
        botw::GuestLocal<std::array<u8, 0x48>> query;
        botw::GuestLocal<be<u32>> layer_a(16u);
        botw::GuestLocal<be<u32>> layer_b(15u);
        botw::abi::call<void>(0x034d1b60u, query.ptr(), layer_a.ptr(), layer_b.ptr(), 0u, 0x80u, 0u,
                              botw::global_ptr_at<u8, 0x10549dd0u>(),
                              botw::global_ptr_at<u8, 0x10549fecu>(), 0u,
                              detail::readGlobal<f32>(0x100a14dcu));
        void* query_sub = detail::readPtr(query.ptr(), 0x04);
        addRayCastLayer(query_sub, 0u);
        addRayCastLayer(query_sub, 8u);
        addRayCastLayer(query_sub, 2u);
        addRayCastLayer(query_sub, 7u);

        void* body = botw::abi::call<void*>(0x037a7f44u, detail::ptrOf(mActor),
                                            botw::global_ptr_at<u8, 0x100a14e8u>(),
                                            botw::global_ptr_at<u8, 0x100a14f0u>());
        if (body != nullptr) {
            botw::GuestLocal<std::array<be<u32>, 12>> mtx;
            botw::abi::call<void>(0x03488a84u, mtx.ptr(), body);

            botw::GuestLocal<sead::Vector3f> best_pos;
            std::memcpy(&best_pos->x, &(*mtx)[3], sizeof(u32));
            std::memcpy(&best_pos->y, &(*mtx)[7], sizeof(u32));
            std::memcpy(&best_pos->z, &(*mtx)[11], sizeof(u32));

            botw::GuestLocal<sead::Vector3f> start_pos;
            std::memcpy(&start_pos->x, &best_pos->x, sizeof(u32));
            start_pos->y = static_cast<f32>(best_pos->y) + detail::readGlobal<f32>(0x100a14e0u);
            std::memcpy(&start_pos->z, &best_pos->z, sizeof(u32));

            botw::GuestLocal<std::array<be<u32>, 3>> dir;
            (*dir)[0] = detail::readGlobal<u32>(0x10549de8u) ^ 0x80000000u;
            (*dir)[1] = detail::readGlobal<u32>(0x10549decu) ^ 0x80000000u;
            (*dir)[2] = detail::readGlobal<u32>(0x10549df0u) ^ 0x80000000u;

            botw::abi::call<void>(0x034d01f8u, query.ptr(), start_pos.ptr(), dir.ptr(),
                                  detail::readGlobal<f32>(0x100a14e4u));
            if (detail::vcallAt<u32>(query.ptr(), 0x3c, 0x1c, 1u) != 0u) {
                const u32 list = detail::readField<u32>(query_sub, 0x08);
                void* point_buf = detail::fieldPtr(query_sub, 0x34);

                botw::GuestLocal<ksys::phys::ContactPointInfo::Iterator> init_it;
                botw::abi::call<void>(0x034cefacu, init_it.ptr(), point_buf, list);
                init_it->mVtable = detail::globalPtr<const void>(0x102ccd20u);

                botw::GuestLocal<sead::Vector3f> contact_pos;
                botw::abi::call<void>(0x034c99ccu, init_it.ptr(), contact_pos.ptr(), 1u);

                botw::GuestLocal<ksys::phys::ContactPointInfo::Iterator> it;
                botw::abi::call<void>(0x034cefacu, it.ptr(), point_buf, list);
                it->mVtable = detail::globalPtr<const void>(0x102ccd20u);

                botw::GuestLocal<ksys::phys::ContactPointInfo::Iterator> end;
                botw::abi::call<void>(0x034cf0b4u, end.ptr(), point_buf, list, 1u);
                end->mVtable = detail::globalPtr<const void>(0x102ccd20u);

                while (it->mPoint != end->mPoint) {
                    botw::GuestLocal<ksys::phys::ContactPointInfo::Iterator> cur_it;
                    botw::abi::call<void>(0x034cefacu, cur_it.ptr(), point_buf, list);
                    cur_it->mVtable = detail::globalPtr<const void>(0x102ccd20u);
                    botw::abi::call<void>(0x034c99ccu, cur_it.ptr(), contact_pos.ptr(), 1u);

                    if (!(static_cast<f32>(best_pos->y) > static_cast<f32>(contact_pos->y))) {
                        std::memcpy(&best_pos->x, &contact_pos->x, sizeof(u32));
                        std::memcpy(&best_pos->z, &contact_pos->z, sizeof(u32));
                        std::memcpy(&best_pos->y, &contact_pos->y, sizeof(u32));
                    }

                    auto* cur = detail::ptrOf(it->mPoint);
                    auto* sentinel = detail::ptrOf(it->mPointsEnd);
                    do {
                        ++cur;
                        if (cur == sentinel)
                            break;
                    } while ((detail::ptrOf(*cur)->mFlags &
                              ksys::phys::ContactPoint::kFlag_Disabled) != 0);
                    it->mPoint = cur;

                    botw::abi::call<void>(0x034cf0b4u, end.ptr(), point_buf, list, 1u);
                    end->mVtable = detail::globalPtr<const void>(0x102ccd20u);
                }
            }

            if (void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
                botw::GuestLocal<std::array<be<u32>, 12>> phys_mtx;
                botw::abi::call<void>(0x0344e6a0u, phys, phys_mtx.ptr());
                std::memcpy(&(*phys_mtx)[3], &best_pos->x, sizeof(u32));
                std::memcpy(&(*phys_mtx)[11], &best_pos->z, sizeof(u32));
                std::memcpy(&(*phys_mtx)[7], &best_pos->y, sizeof(u32));
                botw::abi::call<void>(0x0344b964u, phys, phys_mtx.ptr());
            }
        }
        botw::abi::call<void>(0x034d1dd0u, query.ptr(), 2u);
    }

    if (auto* boss = dynamicCastActor<SiteBossActorView, 0x10487aa4u, 0x10487aa0u, 0x100a14ccu>(
            detail::ptrOf(mActor))) {
        boss->mBossFlags = static_cast<u32>(boss->mBossFlags) | 0x08000000u;
    }
}

void SiteBossGetUpLinear::leave_() {
    botw::abi::call<void>(0x022565ecu, this);
    auto* actor = reinterpret_cast<SiteBossActorView*>(detail::ptrOf(mActor));
    if (auto* sub = detail::ptrOf(actor->mSubF4)) {
        botw::abi::call<void>(0x0348799cu, sub);
    }
    if (auto* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
        botw::abi::call<void>(0x0344bafcu, phys);
        botw::GuestLocal<be<s32>> mode;
        *mode = 3;
        botw::abi::call<void>(0x0344a898u, phys, mode.ptr());
        if (*reinterpret_cast<const u8*>(detail::ptrOf(mIsRestoreRigidBody_s)) != 0) {
            if (auto* phys2 = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
                auto* actor2 = reinterpret_cast<SiteBossActorView*>(detail::ptrOf(mActor));
                if (auto* param = detail::ptrOf(actor2->mParam)) {
                    auto* rbParam = detail::ptrOf(param->mRbParam);
                    if (auto* rb = botw::abi::call<void*>(0x0344c5c4u, phys2)) {
                        botw::GuestLocal<be<s32>> layer;
                        *layer = 16;
                        botw::abi::call<void>(0x034875c8u, rb, layer.ptr(), rbParam);
                    }
                }
            }
        }
    }
    if (auto* boss = dynamicCastActor<SiteBossActorView, 0x10487aa4u, 0x10487aa0u, 0x100a14ccu>(
            detail::ptrOf(mActor))) {
        boss->mBossFlags = static_cast<u32>(boss->mBossFlags) & ~0x08000000u;
        botw::abi::call<void>(0x024879ccu, boss);
    }
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100a14fcu), 1u, 2u, 0u, -1.0f);
}

void SiteBossGetUpLinear::loadParams_() {
    botw::abi::call<void>(0x022566f0u, this); // base::loadParams_
    getStaticParam(&mIsRestoreRigidBody_s, "IsRestoreRigidBody");
    getStaticParam(&mForceRecoverOffset_s, "ForceRecoverOffset");
    getStaticParam(&mForceRecoverDist_s, "ForceRecoverDist");
}

bool SiteBossGetUpLinear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6fcu, 0x1048a700u, 0x100a148cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048909cu, 0x10489098u, 0x100a147cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048908cu, 0x10489088u, 0x100a146cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a144cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a143cu>>(type);
}

bool SiteBossGetUpLinear::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022565acu, this, heap);
}
void SiteBossGetUpLinear::calc_() { botw::abi::tail_call<void>(0x022565e8u, this); }

BOTW_EXPORT(0x023c3a44, &SiteBossGetUpLinear::init_);
BOTW_EXPORT(0x023c3a48, &SiteBossGetUpLinear::enter_);
BOTW_EXPORT(0x023c3f0c, &SiteBossGetUpLinear::calc_);
BOTW_EXPORT(0x023c3f10, &SiteBossGetUpLinear::leave_);
BOTW_EXPORT(0x023c4074, &SiteBossGetUpLinear::loadParams_);

BOTW_EXPORT(0x023c39f0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02256558u>);
BOTW_EXPORT(0x023c43e0, &SiteBossGetUpLinear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
