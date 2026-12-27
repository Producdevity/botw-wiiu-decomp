// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTravelerRest.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct TravelerParamView {
    BOTW_PAD(0x00, 0xac);
    be<s32> mStatus{};
    BOTW_PAD(0xb0, 0x20);
    be<u16> mFlags{};
};
BOTW_CHECK_OFFSET(TravelerParamView, mStatus, 0xac);
BOTW_CHECK_OFFSET(TravelerParamView, mFlags, 0xd0);

struct TravelerSubView {
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(TravelerSubView, mFlags, 0x00);

struct TravelerActorView {
    BOTW_PAD(0x00, 0xfc);
    be<u32> mState{};
    BOTW_PAD(0x100, 0x290);
    gptr<TravelerParamView> mParam{};
    gptr<void> mEventCtrl{};
    BOTW_PAD(0x398, 0x164);
    gptr<TravelerSubView> mSub{};
};
BOTW_CHECK_OFFSET(TravelerActorView, mState, 0xfc);
BOTW_CHECK_OFFSET(TravelerActorView, mParam, 0x390);
BOTW_CHECK_OFFSET(TravelerActorView, mEventCtrl, 0x394);
BOTW_CHECK_OFFSET(TravelerActorView, mSub, 0x4fc);

struct TravelerNpcView {
    BOTW_PAD(0x00, 0xb34);
    be<u32> mNpcFlags{};
};
BOTW_CHECK_OFFSET(TravelerNpcView, mNpcFlags, 0xb34);

struct TravelerSafeString {
    gptr<const char> mStringTop{};
    be<u32> mVptr{};
};
BOTW_CHECK_SIZE(TravelerSafeString, 0x08);

} // namespace

void NPCTravelerRest::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02333d14u, this, params);
    auto* npc = dynamicCastActor<TravelerNpcView, 0x104868f4u, 0x104868f8u, 0x10087778u>(
        detail::ptrOf(mActor));
    if (npc != nullptr) {
        auto* actor = reinterpret_cast<TravelerActorView*>(detail::ptrOf(mActor));
        const s32 status = static_cast<s32>(detail::ptrOf(actor->mParam)->mStatus);
        if (status == 8) {
            const u32 flags = static_cast<u32>(npc->mNpcFlags);
            mFlag15 = 0u;
            mFlag14 = static_cast<u8>((flags >> 16) & 1u);
        } else if (status == 9) {
            const u32 flags = static_cast<u32>(npc->mNpcFlags);
            mFlag15 = 1u;
            mFlag14 = static_cast<u8>((flags >> 16) & 1u);
        }
        npc->mNpcFlags = (static_cast<u32>(npc->mNpcFlags) & ~0x10000u) | 0x4000u;

        if (void* sub53c = detail::readPtr(npc, 0x53c); sub53c != nullptr) {
            const char* str_ptr = botw::abi::call<const char*>(0x033aad54u, sub53c, npc);
            botw::GuestLocal<sead::SafeString> src(sead::SafeString{str_ptr});
            const u32 dst_raw = detail::readField<u32>(npc, 0x688);
            src->callAssureTermination();
            const u32 src_raw = detail::readField<u32>(src.ptr(), 0x0);
            if (dst_raw != src_raw) {
                src->callAssureTermination();
                const u8 nul = detail::readGlobal<u8>(0x10263a00u);
                const char* cur = src->cstr();
                s32 len = 0;
                while (static_cast<u8>(cur[len]) != nul) {
                    ++len;
                    if (len > 0x80000) {
                        len = 0;
                        break;
                    }
                }
                const s32 cap = detail::readField<s32>(npc, 0x690);
                if (len >= cap) {
                    len = static_cast<s32>(static_cast<u32>(cap) - 1u);
                }
                botw::abi::call<void>(0x0200bfccu, detail::globalPtr<char>(dst_raw),
                                      detail::globalPtr<const char>(src_raw), static_cast<u32>(len),
                                      0u);
                detail::writeGlobal<u8>(dst_raw + static_cast<u32>(len), nul);
            }
        }
    }

    const f32 default_blend = detail::readGlobal<f32>(0x100877a8u);
    if (mFlag14 == 0u) {
        npc->mNpcFlags = static_cast<u32>(npc->mNpcFlags) | 0x100u;
        botw::GuestLocal<TravelerSafeString> as_name;
        as_name->mStringTop = reinterpret_cast<const char*>(detail::globalPtr(0x100877bcu));
        as_name->mVptr = 0x10263910u;
        auto* actor = reinterpret_cast<TravelerActorView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0370ee34u, detail::ptrOf(actor->mEventCtrl), 0x3bu, as_name.ptr(),
                              1u);
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100877ccu), 0u, 0u, 0u,
                              default_blend);
        return;
    }

    void* actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(actor, 0x54) != 1u) {
        const f32 blend_val = mFlag15 != 0u ? detail::readGlobal<f32>(0x100877acu) : default_blend;
        botw::GuestLocal<std::array<be<u32>, 12>> mtx34;
        std::memcpy(mtx34.ptr(), detail::fieldPtr(actor, 0x1f8), 0x30);

        const f32 fx = std::bit_cast<f32>(static_cast<u32>((*mtx34)[2]));
        const f32 fy = std::bit_cast<f32>(static_cast<u32>((*mtx34)[6]));
        const f32 fz = std::bit_cast<f32>(static_cast<u32>((*mtx34)[10]));

        const u32 pos_x_bits = detail::readField<u32>(actor, 0x204);
        const u32 pos_y_bits = detail::readField<u32>(actor, 0x214);
        const u32 pos_z_bits = detail::readField<u32>(actor, 0x224);

        const u32 zero_bits = detail::readGlobal<u32>(0x100877b8u);
        const f32 rot_y = (blend_val * detail::readGlobal<f32>(0x100877b0u)) *
                          detail::readGlobal<f32>(0x100877b4u);
        botw::GuestLocal<std::array<be<u32>, 3>> rot_vec;
        (*rot_vec)[0] = zero_bits;
        (*rot_vec)[1] = std::bit_cast<u32>(rot_y);
        (*rot_vec)[2] = zero_bits;

        botw::GuestLocal<std::array<be<f32>, 9>> rot_mtx;
        botw::abi::call<void>(0x020344ecu, rot_mtx.ptr(), rot_vec.ptr());

        const f32 r00 = static_cast<f32>((*rot_mtx)[0]);
        const f32 r01 = static_cast<f32>((*rot_mtx)[1]);
        const f32 r02 = static_cast<f32>((*rot_mtx)[2]);
        const f32 r10 = static_cast<f32>((*rot_mtx)[3]);
        const f32 r11 = static_cast<f32>((*rot_mtx)[4]);
        const f32 r12 = static_cast<f32>((*rot_mtx)[5]);
        const f32 r20 = static_cast<f32>((*rot_mtx)[6]);
        const f32 r21 = static_cast<f32>((*rot_mtx)[7]);
        const f32 r22 = static_cast<f32>((*rot_mtx)[8]);

        const f32 new_fx = std::fmaf(r02, fz, std::fmaf(r00, fx, r01 * fy));
        const f32 new_fy = std::fmaf(r12, fz, std::fmaf(r10, fx, r11 * fy));
        const f32 new_fz = std::fmaf(r22, fz, std::fmaf(r20, fx, r21 * fy));

        (*mtx34)[2] = std::bit_cast<u32>(new_fx);
        (*mtx34)[3] = pos_x_bits;
        (*mtx34)[6] = std::bit_cast<u32>(new_fy);
        (*mtx34)[7] = pos_y_bits;
        (*mtx34)[10] = std::bit_cast<u32>(new_fz);
        (*mtx34)[11] = pos_z_bits;

        botw::abi::call<void>(0x037966a8u, detail::ptrOf(mActor));
        void* cur_actor = detail::ptrOf(mActor);
        detail::vcallAt<void>(cur_actor, 0xe8, 0x2ac, mtx34.ptr(), 1u, 1u);
        botw::abi::call<void>(0x037b4ddcu, cur_actor);
    }

    npc->mNpcFlags = static_cast<u32>(npc->mNpcFlags) | 0x20000u;
    botw::GuestLocal<TravelerSafeString> as_name;
    as_name->mStringTop = reinterpret_cast<const char*>(detail::globalPtr(0x100877c0u));
    as_name->mVptr = 0x10263910u;
    auto* actor_view = reinterpret_cast<TravelerActorView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x0370ee34u, detail::ptrOf(actor_view->mEventCtrl), 0x3bu, as_name.ptr(),
                          1u);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100877c4u), 0u, 0u, 0u,
                          default_blend);
}

void NPCTravelerRest::leave_() {
    auto* actor = reinterpret_cast<TravelerActorView*>(detail::ptrOf(mActor));
    if (static_cast<u32>(actor->mState) != 0) {
        return;
    }
    if (auto* sub = detail::ptrOf(actor->mSub);
        sub && (static_cast<u32>(sub->mFlags) & 0x20000u) != 0) {
        return;
    }
    if ((static_cast<u16>(detail::ptrOf(actor->mParam)->mFlags) & 0x20u) != 0) {
        return;
    }
    botw::abi::call<void>(0x0294c5ccu, actor, 1u);
    if (auto* npc = dynamicCastActor<TravelerNpcView, 0x104868f4u, 0x104868f8u, 0x10087778u>(
            detail::ptrOf(mActor))) {
        npc->mNpcFlags = static_cast<u32>(npc->mNpcFlags) & ~0x4000u;
    }
    botw::GuestLocal<TravelerSafeString> emptyName;
    emptyName->mStringTop = reinterpret_cast<const char*>(detail::globalPtr(0x100877d4u));
    emptyName->mVptr = 0x10263910u;
    auto* actor2 = reinterpret_cast<TravelerActorView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x0370ee34u, detail::ptrOf(actor2->mEventCtrl), 59u, emptyName.ptr(), 1u);
}

void NPCTravelerRest::loadParams_() { getDynamicParam(&mIsWarpHorse_d, "IsWarpHorse"); }

bool NPCTravelerRest::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489eacu, 0x10489eb0u, 0x10087748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10087738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10087728u>>(type);
}

BOTW_EXPORT(0x02333cc0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0233401c, &NPCTravelerRest::enter_);
BOTW_EXPORT(0x02334534, &NPCTravelerRest::leave_);
BOTW_EXPORT(0x0233463c, &NPCTravelerRest::loadParams_);
BOTW_EXPORT(0x02334a74, &NPCTravelerRest::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
