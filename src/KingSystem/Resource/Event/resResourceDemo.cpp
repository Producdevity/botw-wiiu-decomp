// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Event/resResourceDemo.h"

#include <cstring>

namespace ksys::res {

namespace {

[[maybe_unused]] sead::FixedSafeString<32>* constructDemoFixedStr32(sead::FixedSafeString<32>* self,
                                                                    const sead::SafeString* src) {
    if (!self) {
        self = botw::abi::call<sead::FixedSafeString<32>*>(
            agl::utl::kOperatorNew, static_cast<u32>(sizeof(sead::FixedSafeString<32>)));
        if (!self)
            return nullptr;
    }
#if BOTW_GUEST_LAYOUT
    self->mStringTop = self->mBuffer;
    self->mVtable = gptr<const void>::from_raw(0x10263950u);
    self->mBufferSize = 32;
    botw::abi::call<void>(0x030b0fbcu, self);
    self->mVtable = gptr<const void>::from_raw(0x1032c560u);
    u32 assure_fn = *botw::guest_to_host<be<u32>>(src->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(assure_fn, src);
    const char* src_top = src->cstr();
    char* dst_top = const_cast<char*>(self->cstr());
    if (dst_top != src_top) {
        u32 assure_fn2 = *botw::guest_to_host<be<u32>>(src->mVtable.raw() + 0x1cu);
        botw::abi::call<void>(assure_fn2, src);
        const char* s = src->cstr();
        const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
        s32 len = 0;
        if (static_cast<u8>(*s) != nul) {
            while (true) {
                ++len;
                if (len > 0x80000) {
                    len = 0;
                    break;
                }
                ++s;
                if (static_cast<u8>(*s) == nul)
                    break;
            }
        }
        const s32 buf_size = static_cast<s32>(self->mBufferSize);
        if (len >= buf_size)
            len = buf_size - 1;
        botw::abi::call<void>(0x04004fd0u, dst_top, src_top, static_cast<u32>(len), 0u);
        *botw::guest_to_host<char>(self->mStringTop.raw() + static_cast<u32>(len)) =
            static_cast<char>(nul);
    }
    self->mVtable = gptr<const void>::from_raw(0x1032c590u);
#else
    (void)src;
#endif
    return self;
}

[[maybe_unused]] sead::FixedSafeString<128>*
constructDemoFormatFixedStr128(sead::FixedSafeString<128>* self, const char* fmt) {
    if (!self) {
        self = botw::abi::call<sead::FixedSafeString<128>*>(
            agl::utl::kOperatorNew, static_cast<u32>(sizeof(sead::FixedSafeString<128>)));
        if (!self)
            return nullptr;
    }
#if BOTW_GUEST_LAYOUT
    self->mStringTop = self->mBuffer;
    self->mVtable = gptr<const void>::from_raw(0x10263950u);
    self->mBufferSize = 128;
    botw::abi::call<void>(0x030b0fbcu, self);
    self->mVtable = gptr<const void>::from_raw(0x1032c608u);
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    *const_cast<char*>(self->cstr()) = static_cast<char>(nul);
    self->mVtable = gptr<const void>::from_raw(0x1032c670u);
    struct VaList {
        u8 gpr;
        u8 fpr;
        u8 pad[2];
        be<u32> overflow_arg_area;
        be<u32> reg_save_area;
    };
    botw::GuestLocal<VaList> va_list;
    va_list->gpr = 2;
    va_list->fpr = 0;
    botw::abi::call<void>(0x030b0df8u, self, fmt, va_list.ptr());
#else
    (void)fmt;
#endif
    return self;
}

template <typename T>
void initDemoScalarParam(agl::utl::Parameter<T>* self, const be<T>* value,
                         const sead::SafeString* name, const sead::SafeString* label,
                         agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> meta(botw::guest_rodata_cstr(""));
    self->initializeListNode(*name, *label, *meta, obj);
    if constexpr (std::is_same_v<T, bool>) {
        u8 raw{};
        std::memcpy(&raw, value, 1);
        std::memcpy(&self->mValue, &raw, 1);
    } else if constexpr (std::is_same_v<T, f32>) {
        self->mValue = static_cast<f32>(static_cast<f64>(static_cast<f32>(*value)));
    } else {
        self->mValue = static_cast<T>(*value);
    }
}

[[maybe_unused]] void initDemoVec3Param(agl::utl::Parameter<sead::Vector3f>* self,
                                        const sead::Vector3f* value, const sead::SafeString* name,
                                        const sead::SafeString* label,
                                        agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> meta(botw::guest_rodata_cstr(""));
    self->initializeListNode(*name, *label, *meta, obj);
    self->mValue.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(value->x)));
    self->mValue.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(value->y)));
    self->mValue.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(value->z)));
}

[[maybe_unused]] void initDemoFixedStr32Param(agl::utl::Parameter<sead::FixedSafeString<32>>* self,
                                              const sead::FixedSafeString<32>* value,
                                              const sead::SafeString* name,
                                              const sead::SafeString* label,
                                              agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> meta(botw::guest_rodata_cstr(""));
    self->initializeListNode(*name, *label, *meta, obj);
#if BOTW_GUEST_LAYOUT
    u32 assure_fn = *botw::guest_to_host<be<u32>>(value->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(assure_fn, value);
    const char* src_top = value->cstr();
    char* dst_top = const_cast<char*>(self->mValue.cstr());
    if (dst_top == src_top)
        return;
    u32 assure_fn2 = *botw::guest_to_host<be<u32>>(value->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(assure_fn2, value);
    const char* s = value->cstr();
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    s32 len = 0;
    if (static_cast<u8>(*s) != nul) {
        while (true) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
            ++s;
            if (static_cast<u8>(*s) == nul)
                break;
        }
    }
    const s32 buf_size = static_cast<s32>(self->mValue.mBufferSize);
    if (len >= buf_size)
        len = buf_size - 1;
    botw::abi::call<void>(0x04004fd0u, dst_top, src_top, static_cast<u32>(len), 0u);
    *botw::guest_to_host<char>(self->mValue.mStringTop.raw() + static_cast<u32>(len)) =
        static_cast<char>(nul);
#else
    (void)value;
#endif
}

[[maybe_unused]] void initDemoSafeStringParam(agl::utl::Parameter<sead::SafeString>* self,
                                              const sead::SafeString* value,
                                              const sead::SafeString* name,
                                              const sead::SafeString* label,
                                              agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> meta(botw::guest_rodata_cstr(""));
    self->initializeListNode(*name, *label, *meta, obj);
    self->mValue.mStringTop = value->mStringTop;
}

} // namespace

void Demo::doCreate_(u8* buffer, u32, void*) {
    auto make_fmt = [](botw::GuestLocal<sead::FixedSafeString<128>>& out, const char* fmt) {
        constructDemoFormatFixedStr128(out.ptr(), botw::guest_rodata_cstr(fmt));
    };

    auto init_vec3 = [&](agl::utl::Parameter<sead::Vector3f>& p, const char* name,
                         agl::utl::IParameterObj* obj) {
        botw::GuestLocal<sead::FixedSafeString<128>> ss_name;
        make_fmt(ss_name, name);
        botw::GuestLocal<sead::SafeString> empty(botw::guest_rodata_cstr(""));
        botw::GuestLocal<sead::Vector3f> val(sead::Vector3f::zero());
        initDemoVec3Param(&p, val.ptr(), ss_name.ptr(), empty.ptr(), obj);
    };

    auto init_f32 = [&](agl::utl::Parameter<f32>& p, f32 v, const char* name,
                        agl::utl::IParameterObj* obj) {
        botw::GuestLocal<sead::FixedSafeString<128>> ss_name;
        make_fmt(ss_name, name);
        botw::GuestLocal<sead::SafeString> empty(botw::guest_rodata_cstr(""));
        be<f32> bv = v;
        initDemoScalarParam<f32>(&p, &bv, ss_name.ptr(), empty.ptr(), obj);
    };

    auto init_s32 = [&](agl::utl::Parameter<s32>& p, s32 v, const char* name,
                        agl::utl::IParameterObj* obj) {
        botw::GuestLocal<sead::FixedSafeString<128>> ss_name;
        make_fmt(ss_name, name);
        botw::GuestLocal<sead::SafeString> empty(botw::guest_rodata_cstr(""));
        be<s32> bv = v;
        initDemoScalarParam<s32>(&p, &bv, ss_name.ptr(), empty.ptr(), obj);
    };

    auto init_bool = [&](agl::utl::Parameter<bool>& p, bool v, const char* name,
                         agl::utl::IParameterObj* obj) {
        botw::GuestLocal<sead::FixedSafeString<128>> ss_name;
        make_fmt(ss_name, name);
        botw::GuestLocal<sead::SafeString> empty(botw::guest_rodata_cstr(""));
        be<bool> bv = v;
        initDemoScalarParam<bool>(&p, &bv, ss_name.ptr(), empty.ptr(), obj);
    };

    auto init_fstr32 = [&](agl::utl::Parameter<sead::FixedSafeString<32>>& p, const char* val_fmt,
                           const char* name, agl::utl::IParameterObj* obj) {
        botw::GuestLocal<sead::FixedSafeString<128>> ss_val;
        make_fmt(ss_val, val_fmt);
        botw::GuestLocal<sead::FixedSafeString<32>> tmp;
        constructDemoFixedStr32(tmp.ptr(), ss_val.ptr());
        botw::GuestLocal<sead::FixedSafeString<128>> ss_name;
        make_fmt(ss_name, name);
        botw::GuestLocal<sead::SafeString> empty(botw::guest_rodata_cstr(""));
        initDemoFixedStr32Param(&p, tmp.ptr(), ss_name.ptr(), empty.ptr(), obj);
    };

    auto init_str = [&](agl::utl::Parameter<sead::SafeString>& p, const char* val, const char* name,
                        agl::utl::IParameterObj* obj) {
        botw::GuestLocal<sead::FixedSafeString<128>> ss_name;
        make_fmt(ss_name, name);
        botw::GuestLocal<sead::SafeString> ss_val(botw::guest_rodata_cstr(val));
        botw::GuestLocal<sead::SafeString> empty(botw::guest_rodata_cstr(""));
        initDemoSafeStringParam(&p, ss_val.ptr(), ss_name.ptr(), empty.ptr(), obj);
    };

    init_vec3(mLocation, "Location", &mDemoSettingObj);
    init_fstr32(mWeather, "none", "Weather", &mDemoSettingObj);
    init_f32(mTime, -1.0f, "Time", &mDemoSettingObj);
    init_fstr32(mStartType, "Load", "StartType", &mDemoSettingObj);
    init_fstr32(mNoEntryActors, "none", "NoEntryActors", &mDemoSettingObj);
    init_fstr32(mSaveType, "none", "SaveType", &mDemoSettingObj);
    init_fstr32(mExtension, "evfl", "Extension", &mDemoSettingObj);
    init_bool(mIsFlashbackDemo, false, "IsFlashbackDemo", &mDemoSettingObj);

    init_vec3(mOverwritePlayerPos, "OverwritePlayerPos", &mDemoSettingObj);
    init_bool(mIsOverwritePlayerPos, false, "IsOverwritePlayerPos", &mDemoSettingObj);

    init_str(mMapProjectName, "", "MapProjectName", &mDemoSettingObj);
    init_str(mMapResourceName, "", "MapResourceName", &mDemoSettingObj);
    init_bool(mIsStartupDemo, false, "IsStartupDemo", &mDemoSettingObj);
    init_str(mProgress, "", "Progress", &mDemoSettingObj);
    init_str(mProductFormat, "", "ProductFormat", &mDemoSettingObj);
    init_str(mNextDemo, "", "NextDemo", &mDemoSettingObj);
    init_bool(mIsStopChemical, true, "IsStopChemical", &mDemoSettingObj);

    init_vec3(mPlayerEndPos, "PlayerEndPos", &mDemoSettingObj);
    init_bool(mIsMovePlayerEndPos, false, "IsMovePlayerEndPos", &mDemoSettingObj);

    init_fstr32(mStartLocationType, "Starter", "StartLocationType", &mDemoSettingObj);
    init_fstr32(mEventMode, "Seamless", "EventMode", &mDemoSettingObj);
    init_bool(mWithTransAnimation, false, "WithTransAnimation", &mDemoSettingObj);

    init_f32(mOverwritePlayerRotY, 0.0f, "OverwritePlayerRotY", &mDemoSettingObj);
    init_f32(mPlayerEndRotY, 0.0f, "PlayerEndRotY", &mDemoSettingObj);
    init_f32(mStartLocationRotY, 0.0f, "StartLocationRotY", &mDemoSettingObj);
    init_str(mStartPosName, "", "StartPosName", &mDemoSettingObj);
    init_str(mEndPosName, "", "EndPosName", &mDemoSettingObj);

    init_str(mSkipPolicy, "Auto", "SkipPolicy", &mDemoSettingObj);
    init_str(mDispName, "", "DispName", &mDemoSettingObj);
    init_f32(mTraverseLimit, 0.0f, "TraverseLimit", &mDemoSettingObj);

    init_bool(mForceEnableIK, false, "ForceEnableIK", &mDemoSettingObj);

    init_bool(mIsUseNakedSound, false, "IsUseNakedSound", &mDemoSettingObj);
    init_str(mWorldMuteType, "Thru_ShakeNoise", "WorldMuteType", &mDemoSettingObj);
    init_str(mBgmStopType, "StopWithFade", "BgmStopType", &mDemoSettingObj);

    init_str(mTraverseType, "", "TraverseType", &mDemoSettingObj);
    init_vec3(mTraversePos, "TraversePos", &mDemoSettingObj);

    init_bool(mVoiceComplete, false, "VoiceComplete", &mProgressObj);
    init_bool(mSeComplete, false, "SEComplete", &mProgressObj);
    init_bool(mBgmComplete, false, "BgmComplete", &mProgressObj);
    init_bool(mEffectComplete, false, "EffectComplete", &mProgressObj);
    init_bool(mEnvComplete, false, "EnvComplete", &mProgressObj);
    init_bool(mFinalComplete, false, "FinalComplete", &mProgressObj);

    init_str(mWaitLoadActorNames, "", "WaitLoadActorNames", &mDemoSettingObj);
    init_str(mHideActors, "", "HideActors", &mDemoSettingObj);
    init_str(mDisableFarActors, "", "DisableFarActors", &mDemoSettingObj);
    init_str(mTraverseMergePolicy, "default", "TraverseMergePolicy", &mDemoSettingObj);
    init_str(mHighPriorityActors, "", "HighPriorityActors", &mDemoSettingObj);
    init_vec3(mTraverseCutPos, "TraverseCutPos", &mDemoSettingObj);
    init_f32(mTraverseCutRadius, 0.0f, "TraverseCutRadius", &mDemoSettingObj);
    init_vec3(mTraverseInnerCutPos1, "TraverseInnerCutPos1", &mDemoSettingObj);
    init_f32(mTraverseInnerCutRadius1, 0.0f, "TraverseInnerCutRadius1", &mDemoSettingObj);
    init_vec3(mTraverseInnerCutPos2, "TraverseInnerCutPos2", &mDemoSettingObj);
    init_f32(mTraverseInnerCutRadius2, 0.0f, "TraverseInnerCutRadius2", &mDemoSettingObj);
    init_s32(mDisableTraverseTime, -1, "DisableTraverseTime", &mDemoSettingObj);

    {
        botw::GuestLocal<sead::FixedSafeString<128>> ss;
        make_fmt(ss, "DemoSetting");
        mParamIO.addObj(&mDemoSettingObj, *ss);
    }
    {
        botw::GuestLocal<sead::FixedSafeString<128>> ss;
        make_fmt(ss, "Progress");
        mParamIO.addObj(&mProgressObj, *ss);
    }

    if (buffer) {
        botw::GuestLocal<agl::utl::ResParameterArchive> archive;
        auto* arc_ret = botw::abi::call<agl::utl::ResParameterArchive*>(
            agl::utl::kResParameterArchiveCtor, archive.ptr(), buffer);
        struct ArchiveArg {
            agl::utl::ResParameterArchive arc;
            be<u32> pad;
        };
        botw::GuestLocal<ArchiveArg> archive_copy;
        archive_copy->arc.mData = arc_ret->mData;
        archive_copy->pad = 0;
        mParamIO.applyResParameterArchiveVirtual(archive_copy->arc);
    }
}

BOTW_EXPORT(0x038852f4, &Demo::doCreate_);
BOTW_EXPORT(0x038883ac, &constructDemoFixedStr32);
BOTW_EXPORT(0x038887dc, &constructDemoFormatFixedStr128);
BOTW_EXPORT(0x0388896c, &initDemoScalarParam<bool>);
BOTW_EXPORT(0x03888a00, &initDemoScalarParam<s32>);
BOTW_EXPORT(0x03888a94, &initDemoScalarParam<f32>);
BOTW_EXPORT(0x03888b28, &initDemoVec3Param);
BOTW_EXPORT(0x03888bcc, &initDemoFixedStr32Param);
BOTW_EXPORT(0x03888d64, &initDemoSafeStringParam);

} // namespace ksys::res
