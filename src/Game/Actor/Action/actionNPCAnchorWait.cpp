// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCAnchorWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct NPCAnchorSub404View {
    BOTW_PAD(0x00, 0x60);
    gptr<const char> mName60{};
    BOTW_PAD(0x64, 0x160 - 0x64);
    gptr<const char> mWaitAS{};
    BOTW_PAD(0x164, 0x04);
    gptr<const char> mRainAS{};
};
BOTW_CHECK_OFFSET(NPCAnchorSub404View, mName60, 0x60);
BOTW_CHECK_OFFSET(NPCAnchorSub404View, mWaitAS, 0x160);
BOTW_CHECK_OFFSET(NPCAnchorSub404View, mRainAS, 0x168);

struct NPCAnchorActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x404 - 0x398);
    gptr<NPCAnchorSub404View> mSub404{};
    BOTW_PAD(0x408, 0x591 - 0x408);
    be<u8> mRainFlag{};
};
BOTW_CHECK_OFFSET(NPCAnchorActorView, mSub394, 0x394);
BOTW_CHECK_OFFSET(NPCAnchorActorView, mSub404, 0x404);
BOTW_CHECK_OFFSET(NPCAnchorActorView, mRainFlag, 0x591);

bool safeStringsEqual(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    const char* a = detail::ptrOf(lhs->mStringTop);
    detail::vcallAt<void>(rhs, 0x04, 0x1c);
    const char* b = detail::ptrOf(rhs->mStringTop);
    if (a == b)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

} // namespace

void NPCAnchorWait::loadParams_() {
    getDynamicParam(&mIsRainAnchor_d, "IsRainAnchor");
    getDynamicParam(&mIsStartSameAS_d, "IsStartSameAS");
    getDynamicParam(&mASName_d, "ASName");
}

bool NPCAnchorWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c70u, 0x10489c74u, 0x10081908u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100818c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100818b8u>>(type);
}

bool NPCAnchorWait::init_(sead::Heap* heap) {
    (void)heap;
    auto* gval_1 = detail::readGlobalPtr(0x104868f4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u32>(this, 0x20, static_cast<u32>(0u));
            return true;
        } else {
            u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x104868f8u));
            if (res_2 != 0) {
                detail::writePtr(this, 0x20, detail::ptrOf(mActor));
                return true;
            }
            detail::writeField<u32>(this, 0x20, static_cast<u32>(0u));
            return true;
        }
    } else {
        detail::writeGlobal<u32>(0x104868f4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104868f8u, static_cast<u32>(0x100818f8u));
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u32>(this, 0x20, static_cast<u32>(0u));
            return true;
        } else {
            u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x104868f8u));
            if (res_3 != 0) {
                detail::writePtr(this, 0x20, detail::ptrOf(mActor));
                return true;
            }
            detail::writeField<u32>(this, 0x20, static_cast<u32>(0u));
            return true;
        }
    }
}

void NPCAnchorWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (auto* npc = reinterpret_cast<NPCAnchorActorView*>(detail::ptrOf(mNpcActor));
        npc != nullptr && detail::readBool(*detail::ptrOf(mIsRainAnchor_d))) {
        npc->mRainFlag = 1;
    }

    mIsWaiting = false;
    auto* actor = reinterpret_cast<NPCAnchorActorView*>(detail::ptrOf(mActor));
    u8 start_same = detail::readField<u8>(detail::ptrOf(mIsStartSameAS_d), 0);

    if (auto* sub404 = detail::ptrOf(actor->mSub404); sub404 != nullptr) {
        const char* cur_str =
            botw::abi::call<const char*>(0x03712fd0u, detail::ptrOf(actor->mSub394), 55u, 1u);
        botw::GuestLocal<sead::SafeString> cur_as(cur_str);
        const char* expected_str = detail::readBool(*detail::ptrOf(mIsRainAnchor_d))
                                       ? detail::ptrOf(sub404->mRainAS)
                                       : detail::ptrOf(sub404->mWaitAS);
        botw::GuestLocal<sead::SafeString> expected_as(expected_str);
        const u8 nul = detail::readGlobal<u8>(0x10263a00u);
        if (static_cast<u8>(cur_str[0]) != nul &&
            !safeStringsEqual(cur_as.ptr(), expected_as.ptr())) {
            start_same = 1u;
        }
    }

    const char* as_name = detail::vcallAt<const char*>(this, 0x0c, 0x104);
    botw::abi::call<void>(0x037946f0u, this, as_name, static_cast<u32>(start_same ^ 1u), 0u, 0u,
                          detail::readGlobal<f32>(0x10081918u));
    if (void* ctrl = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c); ctrl != nullptr)
        botw::abi::call<void>(0x03467dbcu, ctrl);
}

void NPCAnchorWait::leave_() {
    mIsWaiting = false;
    if (auto* ctrl = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c))
        botw::abi::call<void>(0x03467dd8u, ctrl);
}

BOTW_EXPORT(0x0230c0d8, &NPCAnchorWait::init_);
BOTW_EXPORT(0x0230c168, &NPCAnchorWait::enter_);
BOTW_EXPORT(0x0230c72c, &NPCAnchorWait::leave_);
BOTW_EXPORT(0x0230c774, &NPCAnchorWait::loadParams_);
BOTW_EXPORT(0x0230cf8c, &NPCAnchorWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
