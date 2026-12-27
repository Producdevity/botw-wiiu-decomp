// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCarried.h"

#include "Game/Actor/Action/actionCommon.h"

#include <cstring>

namespace uking::action {

namespace {

struct CarriedActorView {
    BOTW_PAD(0x00, 0x1f8);
    be<u32> mMtxWords[12];
    BOTW_PAD(0x228, 0x13c);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(CarriedActorView, mMtxWords, 0x1f8);
BOTW_CHECK_OFFSET(CarriedActorView, mFlags, 0x364);

struct CarriedSubView {
    BOTW_PAD(0x00, 0x9c);
    sead::Vector3f mOffset;
    BOTW_PAD(0xa8, 0x64);
    be<f32> mScale;
};
BOTW_CHECK_OFFSET(CarriedSubView, mOffset, 0x9c);
BOTW_CHECK_OFFSET(CarriedSubView, mScale, 0x10c);

struct RawMatrix34 {
    be<u32> m[12];
};

void* dynamicCastCarriedParent(void* obj) {
    if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
        detail::writeGlobal<u32>(0x10485cdcu, 0x100293d0u);
        detail::writeGlobal<u32>(0x10485cd8u, 1u);
    }
    if (obj == nullptr ||
        detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr<void>(0x10485cdcu)) == 0u) {
        return nullptr;
    }
    return obj;
}

} // namespace

void Carried::loadParams_() {
    getStaticParam(&mBindType_s, "BindType");
    getStaticParam(&mFailDistance_s, "FailDistance");
    getStaticParam(&mIsCreateItem_s, "IsCreateItem");
    getStaticParam(&mIsRecoverCharCtrlAxis_s, "IsRecoverCharCtrlAxis");
    getStaticParam(&mIsUseConstraint_s, "IsUseConstraint");
    getStaticParam(&mIsOnBaseLink_s, "IsOnBaseLink");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mHoldOnXLinkKey_s, "HoldOnXLinkKey");
}

bool Carried::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b60u, 0x10487b64u, 0x100293e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100293c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100293b0u>>(type);
}

bool Carried::hasUpdateForPreDeleteCb() { return true; }

bool Carried::init_(sead::Heap* heap) {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsUseConstraint_s), 0x0);
    if (val_1 == 0) {
        return true;
    }
    u32 res_2 = botw::abi::call<u32>(0x02b1b0a0u, detail::fieldPtr(this, 0xa8), heap);
    if (res_2 != 0) {
        return true;
    }
    return false;
}

void Carried::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<CarriedActorView*>(detail::ptrOf(mActor));
    void* parent_actor = dynamicCastCarriedParent(botw::abi::call<void*>(0x0378af6cu, actor));

    actor->mFlags = static_cast<u32>(actor->mFlags) | 0x4000u;
    detail::writeField<u32>(this, 0x34, 0u);
    if (detail::readBool(*mIsOnBaseLink_s)) {
        botw::abi::call<void>(0x0339a080u, actor);
    }
    botw::abi::call<void>(0x02b1ba18u, mConstraint);
    botw::abi::call<void>(0x02b1b11cu, mConstraint);

    void* sub_29 = detail::vcallAt<void*>(this, 0x0c, 0x114);
    void* checked_parent = dynamicCastCarriedParent(botw::abi::call<void*>(0x0378af6cu, actor));
    botw::abi::call<void>(0x0378dce8u, sub_29, checked_parent, 0u);
    detail::vcallAt<void>(sub_29, 0x14, 0x54, sub_29);
    detail::vcallAt<void>(this, 0x0c, 0x11c);
    detail::writeField<u8>(sub_29, 0x0c, static_cast<u8>(1u));

    auto* sub_324 = detail::vcallAt<CarriedSubView*>(actor, 0xe8, 0x324);
    if (sub_324 != nullptr) {
        botw::abi::call<void>(0x032c6210u, sub_324, parent_actor);
        sub_324->mScale = botw::abi::call<f32>(0x02b665a4u, actor);

        botw::GuestLocal<RawMatrix34> mtx_buf;
        const u32 actor_arg = botw::abi::call<u32>(0x02951ce0u, actor);
        const u32 has_mtx = detail::vcallAt<u32>(this, 0x0c, 0x10c, mtx_buf.ptr(), actor_arg);
        const f32 blend = detail::readGlobal<f32>(0x100293f0u);
        if (has_mtx == 0u) {
            botw::abi::call<void>(0x032c4ef8u, sub_324, detail::fieldPtr(actor, 0x1f8), blend);
        } else {
            botw::GuestLocal<RawMatrix34> mtx_out;
            botw::abi::call<void>(0x02b1520cu, mtx_out.ptr(), mConstraint, mtx_buf.ptr());
            botw::abi::call<void>(0x032c4ef8u, sub_324, mtx_out.ptr(), blend);
            botw::GuestLocal<RawMatrix34> mtx_arg;
            std::memcpy(mtx_arg.ptr(), mtx_buf.ptr(), sizeof(RawMatrix34));
            botw::abi::call<void>(0x02b16670u, mConstraint, mtx_arg.ptr());
        }

        const f32 trail_off = botw::abi::call<f32>(0x032c5f38u, sub_324);
        if (auto* gparam = getGParamList(); gparam != nullptr) {
            const u32 count = detail::readField<u32>(gparam, 0x240);
            const gptr<void>* entries = detail::readPtr<const gptr<void>>(gparam, 0x244);
            if (count > 0x1eu) {
                entries += 0x1eu;
            }
            if (detail::ptrOf(*entries) != nullptr) {
                auto* gparam2 = getGParamList();
                const u32 count2 = detail::readField<u32>(gparam2, 0x240);
                const gptr<void>* entries2 = detail::readPtr<const gptr<void>>(gparam2, 0x244);
                if (count2 > 0x1eu) {
                    entries2 += 0x1eu;
                }
                const void* entry2 = detail::ptrOf(*entries2);
                const f32 param_val = static_cast<f32>(detail::readField<s32>(entry2, 0x98));
                botw::abi::call<void>(0x02b15428u, mConstraint, trail_off, param_val);
            }
        }

        const u32 info_val = botw::abi::call<u32>(0x02951ca0u, actor);
        detail::vcallAt<void>(this, 0x0c, 0x124, info_val);
    }

    botw::abi::call<void>(0x03798804u, actor, sub_29);
    if (void* parent3 = dynamicCastCarriedParent(botw::abi::call<void*>(0x0378af6cu, actor));
        parent3 != nullptr) {
        botw::abi::call<void>(0x02b749d8u, actor, parent3);
        botw::abi::call<void>(0x02b74a50u, actor, parent3);
    }
    botw::abi::call<void>(0x03799990u, actor, botw::global_ptr_at<u8, 0x10549dd0u>(),
                          botw::global_ptr_at<u8, 0x10549dd0u>());

    if (detail::readBool(*mIsCreateItem_s) && detail::readPtr<void>(actor, 0x4fc) != nullptr) {
        botw::abi::call<void>(0x02b16b9cu, mConstraint);
        botw::abi::call<void>(0x033a01f0u, actor, 0u, 0u);
    }
    botw::abi::call<void>(0x02b15538u, mConstraint);
    botw::abi::call<void>(0x02b16a54u, mConstraint);

    if (static_cast<u8>(*mHoldOnXLinkKey_s.cstr()) != detail::readGlobal<u8>(0x10263a00u)) {
        mHoldOnXLinkKey_s.callAssureTermination();
    }
    botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor), mHoldOnXLinkKey_s.cstr(), 1u, 0u);

    if (detail::readBool(*mIsChangeable_s)) {
        mFlags.set(Flag_Changeable);
    }
}

void Carried::leave_() {
    auto* actor = reinterpret_cast<CarriedActorView*>(detail::ptrOf(mActor));
    actor->mFlags = static_cast<u32>(actor->mFlags) & ~0x4000u;

    const u8 use_constraint = *reinterpret_cast<const u8*>(detail::ptrOf(mIsUseConstraint_s));
    if (use_constraint != 0) {
        botw::abi::call<void>(0x02b1b658u, mConstraint);
        botw::abi::call<void>(0x02b1b4c4u, mConstraint);
    }
    botw::abi::call<void>(0x02b16ab8u, mConstraint);

    botw::GuestLocal<RawMatrix34> mtx_copy;
    std::memcpy(mtx_copy.ptr(), actor->mMtxWords, sizeof(RawMatrix34));

    botw::GuestLocal<sead::Vector3f> pos;
    botw::abi::call<void>(0x02b75228u, actor, pos.ptr());

    const u32 bind_arg = detail::vcallAt<u32>(this, 0x0c, 0x114);
    botw::abi::call<void>(0x0379884cu, actor, bind_arg);

    botw::GuestLocal<RawMatrix34> mtx_arg;
    std::memcpy(mtx_arg.ptr(), mtx_copy.ptr(), sizeof(RawMatrix34));
    botw::GuestLocal<sead::Vector3f> pos_arg;
    std::memcpy(pos_arg.ptr(), pos.ptr(), sizeof(sead::Vector3f));

    const u8 recover_axis = *reinterpret_cast<const u8*>(detail::ptrOf(mIsRecoverCharCtrlAxis_s));
    botw::abi::call<void>(0x02b15a74u, mConstraint, mtx_arg.ptr(), pos_arg.ptr(),
                          static_cast<u32>(recover_axis));

    botw::abi::call<void>(0x02b74ac8u, actor);
    botw::abi::call<void>(0x02b74adcu, actor);

    auto* sub = detail::vcallAt<CarriedSubView*>(actor, 0xe8, 0x324);
    if (sub != nullptr) {
        const f32 saved_scale = static_cast<f32>(sub->mScale);
        sub->mOffset.x = 0.0f;
        sub->mOffset.y = 0.0f;
        sub->mOffset.z = 0.0f;
        botw::abi::call<void>(0x02b665f8u, actor, saved_scale);
        sub->mScale = 1.0f;
    }
}

BOTW_EXPORT(0x02132984, &Carried::init_);
BOTW_EXPORT(0x02132a6c, &Carried::enter_);
BOTW_EXPORT(0x021333d0, &Carried::leave_);
BOTW_EXPORT(0x02133554, &Carried::loadParams_);

BOTW_EXPORT(0x02133c50, &Carried::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02133d14, &Carried::hasUpdateForPreDeleteCb);

} // namespace uking::action
