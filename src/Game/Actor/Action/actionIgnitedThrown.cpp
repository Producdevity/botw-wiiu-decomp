// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIgnitedThrown.h"

#include <cmath>
#include <limits>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ActorTagInfoBuf {
    u8 mFlag0{};
    BOTW_PAD(0x01, 0x03);
    be<u32> mField4{};
    u8 mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(ActorTagInfoBuf, 0x0c);

[[maybe_unused]] s32 floatToS32TruncSat(f32 v) {
    if (std::isnan(v) || v <= -2147483648.0f) {
        return std::numeric_limits<s32>::min();
    }
    if (v >= 2147483648.0f) {
        return std::numeric_limits<s32>::max();
    }
    return static_cast<s32>(v);
}

} // namespace

bool IgnitedThrown::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489620u, 0x10489624u, 0x10070ca0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10070c90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10070c80u>>(type);
}

bool IgnitedThrown::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void IgnitedThrown::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlag38 = 1;
    const f32 neg_one = detail::readGlobal<f32>(0x10070cdcu);
    const u8 null_ch = detail::readGlobal<u8>(0x10263a00u);
    void* actor = detail::ptrOf(mActor);
    if (static_cast<u8>(detail::ptrOf(mAS_s.mStringTop)[0]) != null_ch) {
        detail::vcallAt<void>(&mAS_s, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, detail::ptrOf(mAS_s.mStringTop), 1, 0, 0, neg_one);
    }

    const u16 f4a6 = detail::readField<u16>(actor, 0x4a6);
    detail::writeField<u16>(actor, 0x4a6, static_cast<u16>(f4a6 | 1u));
    if (void* rigid = detail::readPtr(actor, 0xf4)) {
        botw::abi::call<void>(0x03489294u, rigid, 0u);
    }

    void* p1 = detail::readPtr(actor, 0x39c);
    void* p2 = detail::readPtr(p1, 0x78);
    const u32 cnt = detail::readField<u32>(p2, 0x240);
    void* arr = detail::readPtr(p2, 0x244);
    void* item = detail::readPtr(arr, (cnt > 8u) ? 0x20 : 0);
    const f32 base_dmg = static_cast<f32>(detail::readField<s32>(item, 0x2c));
    const f32 scaled_dmg = base_dmg * static_cast<f32>(*detail::ptrOf(mDamageScale_s));
    const u32 reaction_flag = botw::abi::call<u32>(0x022a270cu, this, scaled_dmg) & 0xffu;
    const u32 able_guard = detail::readField<u8>(detail::ptrOf(mIsAbleGuard_s), 0);
    const u32 force_only = detail::readField<u8>(detail::ptrOf(mIsForceOnly_s), 0);
    botw::abi::call<void>(0x02951370u, actor, floatToS32TruncSat(scaled_dmg), reaction_flag,
                          able_guard, 0u, force_only, 0u);

    if (void* atk = detail::vcallAt<void*>(actor, 0xe8, 0x30c)) {
        const u32 flags = detail::readField<u32>(atk, 0x08);
        mFlag3a = static_cast<u8>((flags >> 6) & 1u);
        botw::abi::call<void>(0x031983c8u, atk, 1u);
    }

    mFlag39 = 0;
    void* comp = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x324);
    if (comp != nullptr && botw::abi::call<u32>(0x032c6648u, comp, detail::ptrOf(mActor)) != 0u) {
        mFlag39 = 1;
    } else if (botw::abi::call<void*>(0x0378af6cu, detail::ptrOf(mActor)) != nullptr) {
        void* parent = botw::abi::call<void*>(0x0378af6cu, detail::ptrOf(mActor));
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x10070cb0u);
        }
        if (!parent ||
            detail::vcallAt<u32>(parent, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
            parent = nullptr;
        }
        botw::abi::call<void>(0x02b749d8u, actor, parent);
        mFlag39 = 1;
    } else if (botw::abi::call<u32>(0x0378da88u, detail::fieldPtr(detail::ptrOf(mActor), 0x4b4)) !=
               0u) {
        botw::abi::call<void>(0x02b74a10u, actor, detail::fieldPtr(detail::ptrOf(mActor), 0x4b4));
        mFlag39 = 1;
    }

    const f32 ten = detail::readGlobal<f32>(0x10070ce8u);
    mTimer = ten;
    mMaxTimer = ten;
    mField44 = neg_one;

    if (detail::readBool(*detail::ptrOf(mIsScaling_s))) {
        void* cur_actor = detail::ptrOf(mActor);
        void* sub390 = detail::readPtr(cur_actor, 0x390);
        if (detail::readField<s32>(sub390, 0xac) != 5) {
            const f32 scale = detail::readGlobal<f32>(0x10070cecu);
            detail::writeField<f32>(cur_actor, 0x278, scale);
            detail::writeField<f32>(cur_actor, 0x27c, scale);
            detail::writeField<f32>(cur_actor, 0x274, scale);
        }
    }

    if (!detail::readBool(*detail::ptrOf(mIsFadeIn_s))) {
        botw::abi::call<void>(0x0379a7a8u, detail::ptrOf(mActor));
    }

    mFlag5e = 0;
    if (comp != nullptr) {
        botw::GuestLocal<ActorTagInfoBuf> info;
        info->mFlag0 = 0;
        info->mField4 = 0u;
        info->mFlag8 = 0;
        if (botw::abi::call<u32>(0x032c651cu, comp, info.ptr()) != 0u) {
            if (botw::abi::call<u32>(0x030e0790u, info.ptr(), 0x5f20e8b5u) != 0u) {
                mFlag5e = 1;
            }
        }
        botw::abi::call<void>(0x031f9d70u, info.ptr(), 2u);
    }

    const auto* vec_zero = detail::globalPtr<sead::Vector3f>(0x10549dd0u);
    mVec50.x = vec_zero->x;
    mVec50.y = vec_zero->y;
    mVec50.z = vec_zero->z;
    mFlag5c = 0;
    mFlag5d = 1;
}

void IgnitedThrown::calc_() {
    if (mFlag38 != 0u) {
        mFlag38 = 0u;
    } else if (detail::readBool(*detail::ptrOf(mIsScaling_s))) {
        void* actor = detail::ptrOf(mActor);
        const f32 c_cec = detail::readGlobal<f32>(0x10070cecu);
        const f32 c_cf0 = detail::readGlobal<f32>(0x10070cf0u);
        for (s32 i = 0; i < 3; ++i) {
            const u32 mgr = detail::readGlobal<u32>(0x1047c258u);
            const u32 core = botw::abi::call<u32>(0x020077c4u);
            const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core * 4u);
            const u32 entry_addr = mgr + 0xc0u + (slot < 3u ? slot * 4u : 0u);
            const u32 val_ptr = detail::readGlobal<u32>(entry_addr);
            const f32 dt = detail::readGlobal<f32>(val_ptr);
            botw::abi::call<void>(0x02034490u, detail::fieldPtr(actor, 0x274 + i * 4), c_cf0,
                                  c_cec * dt);
        }
    }

    if (mFlag39 != 0u) {
        if (static_cast<f32>(mTimer) > detail::readGlobal<f32>(0x10070cfcu)) {
            botw::abi::call<void>(0x037924b4u, &mTimer);
        } else {
            botw::abi::call<void>(0x02b74ac8u, detail::ptrOf(mActor));
        }
    }

    botw::abi::call<void>(0x022a2b4cu, this);
}

void IgnitedThrown::leave_() {
    void* actor = detail::ptrOf(mActor);
    botw::abi::call<void>(0x0295163cu, actor);
    if (void* atk = detail::vcallAt<void*>(actor, 0xe8, 0x30c)) {
        botw::abi::call<void>(0x031983c8u, atk, static_cast<u32>(mFlag3a));
    }
    if (mFlag39 != 0u) {
        botw::abi::call<void>(0x02b74ac8u, actor);
    }
    void* handle = detail::readPtr(this, 0x48);
    if (handle != nullptr &&
        detail::readField<u32>(handle, 0x0c) == detail::readField<u32>(this, 0x4c)) {
        void* mgr = detail::readPtr(handle, 0x10);
        void* arg_obj = detail::readPtr(detail::readPtr(handle, 0x14), 0);
        botw::abi::call<void>(0x03b9f470u, mgr, detail::globalPtr(0x10070cc0u), arg_obj);
        void* cur_handle = detail::readPtr(this, 0x48);
        void* cur_arg_obj = detail::readPtr(detail::readPtr(cur_handle, 0x14), 0);
        botw::abi::call<void>(0x03ba12a8u, mgr, cur_handle, detail::globalPtr(0x10070cc0u),
                              cur_arg_obj);
        botw::abi::call<void>(0x03b95ad8u, detail::readPtr(this, 0x48), -1);
    }
}

void IgnitedThrown::loadParams_() {
    getStaticParam(&mReactionLevel_s, "ReactionLevel");
    getStaticParam(&mDamageScale_s, "DamageScale");
    getStaticParam(&mFinishWaterDepth_s, "FinishWaterDepth");
    getStaticParam(&mIsScaling_s, "IsScaling");
    getStaticParam(&mIsFinishedByOneHit_s, "IsFinishedByOneHit");
    getStaticParam(&mIsFadeIn_s, "IsFadeIn");
    getStaticParam(&mIsAbleGuard_s, "IsAbleGuard");
    getStaticParam(&mIsForceOnly_s, "IsForceOnly");
    getStaticParam(&mAS_s, "AS");
}

bool IgnitedThrown::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u8 val_2 = detail::readField<u8>(this, 0x38);
    if (val_2 != 0) {
        return ((0u & 0xffu)) != 0;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x022a2578u, this);
        if (res_3 != 0) {
            return ((1u & 0xffu)) != 0;
        }
        u32 res_4 = botw::abi::call<u32>(0x022a25dcu, this);
        if (res_4 != 0) {
            return ((1u & 0xffu)) != 0;
        }
        u32 res_5 = botw::abi::call<u32>(0x022a2630u, this);
        if (res_5 != 0) {
            return ((1u & 0xffu)) != 0;
        }
        return ((0u & 0xffu)) != 0;
    }
}

BOTW_EXPORT(0x022a2680, &IgnitedThrown::isFinished);
BOTW_EXPORT(0x022a3258, &IgnitedThrown::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022a2524, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022a2704, &IgnitedThrown::init_);
BOTW_EXPORT(0x022a27fc, &IgnitedThrown::enter_);
BOTW_EXPORT(0x022a2d80, &IgnitedThrown::calc_);
BOTW_EXPORT(0x022a2f3c, &IgnitedThrown::leave_);
BOTW_EXPORT(0x022a301c, &IgnitedThrown::loadParams_);

} // namespace uking::action
