// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantDoubleGroundPunch.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct GiantSub424View {
    BOTW_PAD(0x00, 0x08);
    u8 mSub08[0x04]{};
};
BOTW_CHECK_OFFSET(GiantSub424View, mSub08, 0x08);

struct PrintFormatterBuf {
    u8 mData[0x20]{};
};
BOTW_CHECK_SIZE(PrintFormatterBuf, 0x20);

struct PrintFormatterView {
    BOTW_PAD(0x00, 0x04);
    gptr<void> mOutput{};
};
BOTW_CHECK_OFFSET(PrintFormatterView, mOutput, 0x04);

struct FormatSpecBuf {
    char mData[0x20]{};
};
BOTW_CHECK_SIZE(FormatSpecBuf, 0x20);

void formatIndexedKey(void* dst_buffered_str, u32 fmt_guest_addr, s32 idx) {
    botw::GuestLocal<PrintFormatterBuf> fmt_buf{};
    botw::GuestLocal<FormatSpecBuf> spec_buf{};
    botw::GuestLocal<be<s32>> idx_val{};
    auto* fmt = botw::abi::call<void*>(0x030afd4cu, fmt_buf.ptr(), dst_buffered_str);
    auto* fmt_view =
        botw::abi::call<PrintFormatterView*>(0x030afc14u, fmt, detail::globalPtr(fmt_guest_addr));
    *idx_val = idx;
    if (botw::abi::call<s32>(0x030af5b4u, fmt_view, spec_buf.ptr()) != 0) {
        const char* spec = spec_buf->mData[0] != '\0' ? spec_buf->mData : nullptr;
        botw::abi::call<void>(0x030b06f8u, idx_val.ptr(), spec, detail::ptrOf(fmt_view->mOutput));
    }
    botw::abi::call<void>(0x030af868u, fmt_view);
    botw::abi::call<void>(0x030af204u, fmt_buf->mData + 0x14, 0);
}

} // namespace

GiantDoubleGroundPunch*
GiantDoubleGroundPunch::construct(GiantDoubleGroundPunch* self,
                                  const ksys::act::ai::ActionBase::InitArg& arg) {
    if (!self) {
        self =
            botw::abi::call<GiantDoubleGroundPunch*>(kOperatorNew, static_cast<u32>(sizeof(*self)));
        if (!self)
            return nullptr;
    }

    botw::abi::call<void>(0x0221c534u, self, &arg);
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x10064368u);
#endif

    self->mASName = sead::SafeString::fromGuestAddr(0x10263a00u);
    self->mASName2_s = sead::SafeString::fromGuestAddr(0x10263a00u);
    for (u32 i = 0; i < 3u; ++i) {
        self->mRotOffset_s[i] = nullptr;
        self->mPunchAimPosL_s[i] = nullptr;
        self->mPunchAimPosR_s[i] = nullptr;
    }
    self->mRotSpeedMax_s = nullptr;
    self->mTargetPos_d = nullptr;

    botw::abi::call<void>(0x0420cbd8u, self->mSlots, 4u, 0x10u, detail::globalPtr(0x0225cd00u));

    self->mFlagF1 = 0u;
    self->mFieldEc = 0u;
    self->mFlagF0 = 1u;
    self->mField118 = detail::readGlobal<f32>(0x100642d0u);
    return self;
}

void GiantDoubleGroundPunch::loadParams_() {
    botw::abi::call<void>(0x0221c7bcu, this);

    botw::GuestLocal<sead::FixedSafeString<64>> key{};
    key->mStringTop = key->mBuffer;
    key->mBufferSize = 64;
#if BOTW_GUEST_LAYOUT
    key->mVtable = gptr<const void>::from_raw(0x10263950u);
#endif
    botw::abi::call<void>(0x030b0fbcu, key.ptr());
    key->mBuffer[0] = '\0';
#if BOTW_GUEST_LAYOUT
    key->mVtable = gptr<const void>::from_raw(0x10064238u);
#endif

    for (s32 i = 0; i < 4; ++i) {
        formatIndexedKey(key.ptr(), 0x10064328u, i);
        botw::abi::call<bool>(kGetStaticParamString, this, &mSlots[i].mCoBodyName_s, key.ptr());
    }

    getStaticParam(&mRotSpeedMax_s, "RotSpeedMax");
    getStaticParam(&mASName, "ASName");
    getStaticParam(&mASName2_s, "ASName2");

    for (s32 i = 0; i < 3; ++i) {
        formatIndexedKey(key.ptr(), 0x10064338u, i);
        botw::abi::call<bool>(kGetStaticParamVec3, this, &mPunchAimPosL_s[i], key.ptr());
        formatIndexedKey(key.ptr(), 0x10064348u, i);
        botw::abi::call<bool>(kGetStaticParamVec3, this, &mPunchAimPosR_s[i], key.ptr());
    }

    for (s32 i = 0; i < 3; ++i) {
        formatIndexedKey(key.ptr(), 0x10064310u, i);
        botw::abi::call<bool>(kGetStaticParamFloat, this, &mRotOffset_s[i], key.ptr());
    }

    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void GiantDoubleGroundPunch::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0221c7a8u, this, params);
    mFlags.reset(Flag_Changeable);

    for (u32 i = 0; i < 4u; ++i) {
        mSlots[i].mActive = 0;
    }

    if (auto* sub = detail::vcallAt<GiantSub424View*>(detail::ptrOf(mActor), 0xe8, 0x424)) {
        botw::abi::call<void>(0x032fdfbcu, sub->mSub08, 0);
        botw::abi::call<void>(0x032ff5a8u, sub->mSub08, &mASName);
    } else {
        detail::vcallAt<void>(&mASName, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, mASName.cstr(), 0, 0, 0,
                              detail::readGlobal<f32>(0x100642d4u));
    }

    mFieldEc = 0u;
    mField118 = detail::readGlobal<f32>(0x100642d0u);
    mFlagF1 = 0;
    mFlagF0 = 1;
}

bool GiantDoubleGroundPunch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890fcu, 0x104890f8u, 0x100641f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488d84u, 0x10488d88u, 0x100641e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x100641d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100641c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100641b8u>>(type);
}

BOTW_EXPORT(0x0225a6f8, &GiantDoubleGroundPunch::construct);
BOTW_EXPORT(0x0225aac8, &GiantDoubleGroundPunch::enter_);
BOTW_EXPORT(0x0225bfa8, &GiantDoubleGroundPunch::loadParams_);
BOTW_EXPORT(0x0225cbc0, &GiantDoubleGroundPunch::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
