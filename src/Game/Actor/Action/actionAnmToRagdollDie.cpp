// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmToRagdollDie.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct Matrix34Raw {
    be<f32> m[12];
};

struct AsEventArg {
    be<u32> lo;
    be<u32> hi;
};

struct SafeStringRaw {
    be<u32> cstr;
    be<u32> vtbl;
};

[[maybe_unused]] f32 getDeltaTime() {
    void* mgr = detail::readGlobalPtr(0x1047c258u);
    u32 idx = botw::abi::call<u32>(0x020077c4u);
    u32 slot = detail::readGlobal<u32>(0x1054aba0u + idx * 4u);
    u32 offset = 0xc0u + (slot < 3u ? slot * 4u : 0u);
    void* dt_ptr = detail::readPtr(mgr, static_cast<s32>(offset));
    return detail::readField<f32>(dt_ptr, 0);
}

} // namespace

void AnmToRagdollDie::calc_() {
    if (detail::readGlobal<u32>(0x10485ce0u) == 0) {
        detail::writeGlobal<u32>(0x10485ce0u, 1u);
        detail::writeGlobal<u32>(0x10485ce4u, 0x10019dc8u);
    }

    void* actor = detail::ptrOf(mActor);
    if (!actor || !detail::vcallAt<bool>(actor, 0xe8, 0x0c, detail::globalPtr(0x10485ce4u))) {
        detail::setFailed(this);
        return;
    }

    void* cur_actor = detail::ptrOf(mActor);
    f32 fx = detail::readField<f32>(cur_actor, 0x200);
    f32 fy = detail::readField<f32>(cur_actor, 0x210);
    f32 fz = detail::readField<f32>(cur_actor, 0x220);
    void* as_list = detail::readPtr(actor, 0x394);

    f32 xz_sq = std::fmaf(fx, fx, fz * fz);
    f32 xz_len = (xz_sq > 0.0f) ? std::sqrt(xz_sq) : (0.0f * xz_sq);
    f32 pitch_deg = botw::abi::call<f32>(0x02022574u, fy, xz_len) * 57.2957763671875f;
    botw::abi::call<void>(0x03713060u, detail::readPtr(actor, 0x394), 9u, 0u, pitch_deg);

    botw::GuestLocal<AsEventArg> ev;
    ev->lo = detail::readGlobal<u32>(0x10019d80u);
    ev->hi = detail::readGlobal<u32>(0x10019d84u);
    if (botw::abi::call<bool>(0x0370f324u, as_list, 35u, 0u, 0u, 0u, ev.ptr(), 1u)) {
        detail::writeField<u8>(this, 0x39, 0);
        if (detail::readField<u8>(this, 0x38) != 0) {
            void* ragdoll_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x3a0);
            s32 cur_idx =
                static_cast<s32>(static_cast<s8>(detail::readField<u8>(ragdoll_ctrl, 0x9a)));
            botw::GuestLocal<SafeStringRaw> key_name;
            key_name->cstr = 0x10019e18u;
            key_name->vtbl = 0x10263910u;
            if (cur_idx == botw::abi::call<s32>(0x034c3a18u, ragdoll_ctrl, key_name.ptr())) {
                s32 target_idx =
                    botw::abi::call<s32>(0x034c3a18u, ragdoll_ctrl, &mRagdollControllerName_s);
                if (target_idx < 0)
                    target_idx = 1;
                botw::abi::call<void>(0x034c1ca8u, ragdoll_ctrl, target_idx);
                s32 new_idx =
                    static_cast<s32>(static_cast<s8>(detail::readField<u8>(ragdoll_ctrl, 0x9a)));
                botw::abi::call<void>(0x034c3c64u, ragdoll_ctrl, new_idx,
                                      detail::readField<f32>(this, 0x2c));
            }
        } else {
            void* ragdoll_mgr = detail::readPtr(actor, 0x550);
            void* ragdoll_ctrl = detail::readPtr(actor, 0x3a0);
            if (ragdoll_mgr != nullptr)
                botw::abi::call<void>(0x02b0b674u, ragdoll_mgr);

            const u8* name_cstr = detail::readPtr<const u8>(this, 0x24);
            if (*name_cstr != detail::readGlobal<u8>(0x10263a00u)) {
                s32 idx =
                    botw::abi::call<s32>(0x034c3a18u, ragdoll_ctrl, &mRagdollControllerName_s);
                botw::abi::call<void>(0x034c1ca8u, ragdoll_ctrl, idx);
            }

            void* sub_obj = botw::abi::call<void*>(0x03798d08u, actor);
            detail::writeField<f32>(this, 0x30, 1.0f);
            detail::writeField<f32>(this, 0x34, 1.0f);
            botw::abi::call<void>(0x0380f834u, sub_obj, -1, 1.0f);

            s32 new_idx =
                static_cast<s32>(static_cast<s8>(detail::readField<u8>(ragdoll_ctrl, 0x9a)));
            botw::abi::call<void>(0x034c3c64u, ragdoll_ctrl, new_idx, 1.0f);
            detail::writeField<f32>(this, 0x2c, 1.0f);

            void* ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
            if (ctrl != nullptr) {
                botw::GuestLocal<be<u32>> mode;
                *mode = 3u;
                botw::abi::call<void>(0x0344a898u, ctrl, mode.ptr());
                botw::abi::call<void>(0x0344bac4u, ctrl);
            }
            detail::writeField<u8>(this, 0x38, 1);
        }
    }

    if (detail::readField<u8>(this, 0x39) != 0) {
        if (detail::readField<u8>(this, 0x38) != 0) {
            void* ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
            void* ragdoll_mgr = detail::readPtr(actor, 0x550);
            botw::GuestLocal<Matrix34Raw> mtx;
            if (ragdoll_mgr != nullptr)
                botw::abi::call<void>(0x02b0cdfcu, ragdoll_mgr, mtx.ptr(),
                                      &mPosBaseRagdollRbName_s);
            if (ctrl != nullptr)
                botw::abi::call<void>(0x0344b07cu, ctrl, mtx.ptr());

            f32 dt1 = getDeltaTime();
            botw::abi::call<void>(0x02034490u, detail::fieldPtr(this, 0x30), 1.0f,
                                  0.10000000149011612f * dt1);
            void* sub_obj = botw::abi::call<void*>(0x03798d08u, detail::ptrOf(mActor));
            botw::abi::call<void>(0x0380f834u, sub_obj, -1, detail::readField<f32>(this, 0x30));
            detail::writeField<f32>(this, 0x34, detail::readField<f32>(this, 0x30));

            f32 dt2 = getDeltaTime();
            botw::abi::call<void>(0x02034490u, detail::fieldPtr(this, 0x2c), -0.25f,
                                  0.10000000149011612f * dt2);
            void* ragdoll_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x3a0);
            s32 idx = static_cast<s32>(static_cast<s8>(detail::readField<u8>(ragdoll_ctrl, 0x9a)));
            botw::abi::call<void>(0x034c3c64u, ragdoll_ctrl, idx,
                                  detail::readField<f32>(this, 0x2c));
        } else {
            const auto* up = detail::globalPtr<sead::Vector3f>(0x10549de8u);
            botw::GuestLocal<sead::Vector3f> down;
            down->x = -static_cast<f32>(up->x);
            down->y = -static_cast<f32>(up->y);
            down->z = -static_cast<f32>(up->z);
            constexpr f32 kRate = 0.14000000059604645f;
            botw::abi::call<void>(0x02b74230u, detail::ptrOf(mActor), down.ptr(), kRate);
            botw::abi::call<void>(0x02b746c0u, detail::ptrOf(mActor), kRate);
        }

        if (botw::abi::call<bool>(0x03794838u, this, 0u, 0u))
            detail::setFinished(this);
        return;
    }

    void* ragdoll_mgr = detail::readPtr(actor, 0x550);
    if (!ragdoll_mgr) {
        detail::setFailed(this);
        return;
    }

    void* ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    botw::GuestLocal<Matrix34Raw> mtx;
    botw::abi::call<void>(0x02b0cdfcu, ragdoll_mgr, mtx.ptr(), &mPosBaseRagdollRbName_s);
    if (ctrl != nullptr && !(detail::readField<f32>(this, 0x2c) > 0.009999999776482582f))
        botw::abi::call<void>(0x0344b07cu, ctrl, mtx.ptr());

    f32 frames = static_cast<f32>(static_cast<s32>(*detail::ptrOf(mChangeRagdollFrame_s)));
    if (detail::readField<f32>(this, 0x30) > 0.0f) {
        f32 step = detail::readField<f32>(this, 0x34) / frames;
        if (step > 1.0f)
            step = 1.0f;
        f32 dt = getDeltaTime();
        botw::abi::call<void>(0x02034490u, detail::fieldPtr(this, 0x30), 0.0f, step * dt);
        void* sub_obj = botw::abi::call<void*>(0x03798d08u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x0380f834u, sub_obj, -1, detail::readField<f32>(this, 0x30));
    } else {
        f32 step = 1.0f / frames;
        if (step > 1.0f)
            step = 1.0f;
        f32 dt = getDeltaTime();
        botw::abi::call<void>(0x02034490u, detail::fieldPtr(this, 0x2c), 0.0f, step * dt);
        void* ragdoll_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x3a0);
        s32 idx = static_cast<s32>(static_cast<s8>(detail::readField<u8>(ragdoll_ctrl, 0x9a)));
        botw::abi::call<void>(0x034c3c64u, ragdoll_ctrl, idx, detail::readField<f32>(this, 0x2c));
    }

    if (botw::abi::call<bool>(0x03794838u, this, 0u, 0u))
        detail::setFinished(this);
}

void AnmToRagdollDie::loadParams_() {
    getStaticParam(&mChangeRagdollFrame_s, "ChangeRagdollFrame");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mPosBaseRagdollRbName_s, "PosBaseRagdollRbName");
    getStaticParam(&mRagdollControllerName_s, "RagdollControllerName");
}

bool AnmToRagdollDie::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void AnmToRagdollDie::leave_() {}

bool AnmToRagdollDie::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048759cu, 0x10487598u, 0x10019da8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10019d98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10019d88u>>(type);
}

BOTW_EXPORT(0x020d2dac, &AnmToRagdollDie::calc_);
BOTW_EXPORT(0x020d34b4, &AnmToRagdollDie::loadParams_);

BOTW_EXPORT(0x020d2abc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020d2b10, &AnmToRagdollDie::init_);
BOTW_EXPORT(0x020d34b0, &AnmToRagdollDie::leave_);
BOTW_EXPORT(0x020d365c, &AnmToRagdollDie::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
