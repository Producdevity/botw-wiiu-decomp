// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "gsys/gsysParticleConfig.h"

namespace gsys {

namespace {

#if BOTW_GUEST_LAYOUT
static constexpr u32 kSafeStringVtable = 0x10263910u;
static constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
static constexpr u32 kBufferedSafeStringCtor = 0x030b0fbcu;
static constexpr u32 kMemcpy = 0x04004fd0u;
static constexpr u32 kSafeStringCtor = 0x039faa18u;
static constexpr u32 kSafeStringDtor = 0x039faa04u;
static constexpr u32 kFixedStr64Dtor = 0x039fa9b4u;
static constexpr u32 kFixedStr64CopyCtor = 0x039fadf4u;
static constexpr u32 kParamFixedStr64Ctor = 0x039faad4u;
static constexpr u32 kIParameterListAddObj = 0x03ad425cu;

void initFixedStr64(sead::FixedSafeString<64>* dst) {
    dst->mStringTop = gptr<const char>::from_raw(botw::host_to_guest(dst->mBuffer));
    dst->mVtable = gptr<const void>::from_raw(kBufferedSafeStringVtable);
    dst->mBufferSize = 64;
    botw::abi::call<void>(kBufferedSafeStringCtor, dst);
    dst->mVtable = gptr<const void>::from_raw(ParticleConfig::kFixedStr64BaseVtable);
    *botw::guest_to_host<char>(dst->mStringTop.raw()) = *botw::guest_to_host<char>(0x10263a00u);
    dst->mVtable = gptr<const void>::from_raw(ParticleConfig::kFixedStr64Vtable);
}

void copySafeStringToFixed64(sead::FixedSafeString<64>* dst, const sead::SafeString* src) {
    const u32 assure_fn = *botw::guest_to_host<be<u32>>(src->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(assure_fn, src);
    const char* src_top = src->cstr();
    char* dst_top = const_cast<char*>(dst->cstr());
    if (dst_top == src_top)
        return;

    const u32 assure_fn2 = *botw::guest_to_host<be<u32>>(src->mVtable.raw() + 0x1cu);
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
    const s32 buf_size = static_cast<s32>(dst->mBufferSize);
    if (len >= buf_size)
        len = buf_size - 1;
    botw::abi::call<void>(kMemcpy, dst_top, src_top, static_cast<u32>(len), 0u);
    *botw::guest_to_host<char>(dst->mStringTop.raw() + static_cast<u32>(len)) =
        static_cast<char>(nul);
}

void initDefaultFixedStr64(sead::FixedSafeString<64>* dst, u32 default_str_addr) {
    botw::GuestLocal<sead::SafeString> src_ss;
    src_ss->mStringTop = gptr<const char>::from_raw(default_str_addr);
    src_ss->mVtable = gptr<const void>::from_raw(kSafeStringVtable);

    dst->mStringTop = gptr<const char>::from_raw(botw::host_to_guest(dst->mBuffer));
    dst->mVtable = gptr<const void>::from_raw(kBufferedSafeStringVtable);
    dst->mBufferSize = 64;
    botw::abi::call<void>(kBufferedSafeStringCtor, dst);
    dst->mVtable = gptr<const void>::from_raw(ParticleConfig::kFixedStr64BaseVtable);
    copySafeStringToFixed64(dst, &*src_ss);
    dst->mVtable = gptr<const void>::from_raw(ParticleConfig::kFixedStr64Vtable);
}

void initInlinedLightMapParam(agl::utl::Parameter<sead::FixedSafeString<64>>* param,
                              const sead::FixedSafeString<64>* default_val, u32 name_addr,
                              u32 label_addr, u32 meta_addr, agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> ss_name;
    ss_name->mStringTop = gptr<const char>::from_raw(name_addr);
    ss_name->mVtable = gptr<const void>::from_raw(kSafeStringVtable);
    botw::GuestLocal<sead::SafeString> ss_label;
    ss_label->mStringTop = gptr<const char>::from_raw(label_addr);
    ss_label->mVtable = gptr<const void>::from_raw(kSafeStringVtable);
    botw::GuestLocal<sead::SafeString> ss_meta;
    ss_meta->mStringTop = gptr<const char>::from_raw(meta_addr);
    ss_meta->mVtable = gptr<const void>::from_raw(kSafeStringVtable);

    param->constructBase(ParticleConfig::kParamFixedStr64Vtable);
    initFixedStr64(&param->mValue);
    param->initializeListNode(*ss_name, *ss_label, *ss_meta, obj);
    copySafeStringToFixed64(&param->mValue, default_val);
}
#endif

} // namespace

ParticleConfig* ParticleConfig::construct() {
#if BOTW_GUEST_LAYOUT
    ParticleConfig* self = this;
    if (!self) {
        self = botw::abi::call<ParticleConfig*>(agl::utl::kOperatorNew,
                                                static_cast<u32>(sizeof(ParticleConfig)));
        if (!self)
            return nullptr;
    }

    self->mHostIONodeVtable = gptr<const void>::from_raw(kHostIONodeBaseVtable);
    {
        botw::GuestLocal<sead::SafeString> io_type;
        io_type->mStringTop = gptr<const char>::from_raw(0x10355390u);
        io_type->mVtable = gptr<const void>::from_raw(kSafeStringVtable);
        self->mParamIO.constructIO(*io_type, 0u);
    }
    self->mHostIONodeVtable = gptr<const void>::from_raw(kHostIONodeVtable);
    self->mParamIO.mVtable = gptr<const void>::from_raw(kParamIOVtable);

    botw::abi::call<void>(agl::utl::kIParameterObjCtor, &self->mUnusedObj);
    self->mUnusedFlag0 = 0u;
    self->mUnusedFlag1 = 0u;
    initFixedStr64(&self->mUnusedStr);

    botw::abi::call<void>(agl::utl::kIParameterObjCtor, &self->mData2);
    self->mData2.mVtable = gptr<const void>::from_raw(kData2Vtable);

    auto init_u32 = [&](agl::utl::Parameter<u32>* param, u32 val, u32 name_addr, u32 label_addr,
                        u32 meta_addr) {
        botw::GuestLocal<sead::SafeString> ss_name;
        ss_name->mStringTop = gptr<const char>::from_raw(name_addr);
        ss_name->mVtable = gptr<const void>::from_raw(kSafeStringVtable);
        botw::GuestLocal<sead::SafeString> ss_label;
        ss_label->mStringTop = gptr<const char>::from_raw(label_addr);
        ss_label->mVtable = gptr<const void>::from_raw(kSafeStringVtable);
        botw::GuestLocal<sead::SafeString> ss_meta;
        ss_meta->mStringTop = gptr<const char>::from_raw(meta_addr);
        ss_meta->mVtable = gptr<const void>::from_raw(kSafeStringVtable);
        param->constructBase(kParamU32Vtable);
        param->initializeListNode(*ss_name, *ss_label, *ss_meta, &self->mData2);
        param->mValue = val;
    };

    auto init_bool = [&](agl::utl::Parameter<bool>* param, bool val, u32 name_addr, u32 label_addr,
                         u32 meta_addr) {
        botw::GuestLocal<sead::SafeString> ss_name;
        ss_name->mStringTop = gptr<const char>::from_raw(name_addr);
        ss_name->mVtable = gptr<const void>::from_raw(kSafeStringVtable);
        botw::GuestLocal<sead::SafeString> ss_label;
        ss_label->mStringTop = gptr<const char>::from_raw(label_addr);
        ss_label->mVtable = gptr<const void>::from_raw(kSafeStringVtable);
        botw::GuestLocal<sead::SafeString> ss_meta;
        ss_meta->mStringTop = gptr<const char>::from_raw(meta_addr);
        ss_meta->mVtable = gptr<const void>::from_raw(kSafeStringVtable);
        param->constructBase(kParamBoolVtable);
        param->initializeListNode(*ss_name, *ss_label, *ss_meta, &self->mData2);
        param->mValue = val;
    };

    init_u32(&self->mGpuParticleHeapSize, 0x100000u, 0x1035539cu, 0x10355274u, 0x10354f69u);
    init_u32(&self->mEffectModelHeapSize, 0x20000u, 0x103553b4u, 0x10355288u, 0x10354f69u);
    init_u32(&self->mPtclEmitCallbackHeapSize, 0x10000u, 0x103553ccu, 0x103553ecu, 0x10354f69u);
    init_bool(&self->mEnableParticleLinearDepth, true, 0x1035529cu, 0x10355374u, 0x10354f68u);
    init_bool(&self->mEnableBatchProcessStreamOut, true, 0x10355408u, 0x103552b8u, 0x10354f68u);

    for (u32 i = 0u; i < 5u; ++i) {
        botw::GuestLocal<sead::FixedSafeString<64>> default_val;
        initDefaultFixedStr64(&*default_val, 0x1035526cu);
        initInlinedLightMapParam(&self->mLightMapNames[i], &*default_val, 0x10355428u + i * 0x14u,
                                 0x103552d4u + i * 0x14u, 0x10354f6au, &self->mData2);
    }

    {
        botw::GuestLocal<sead::FixedSafeString<64>> default_val;
        initDefaultFixedStr64(&*default_val, 0x1035526cu);
        botw::GuestLocal<sead::SafeString> ss_name;
        botw::GuestLocal<sead::SafeString> ss_label;
        auto* p_name = botw::abi::call<sead::SafeString*>(
            kSafeStringCtor, &*ss_name, botw::guest_to_host<const char>(0x1035548cu), 0u);
        auto* p_label = botw::abi::call<sead::SafeString*>(
            kSafeStringCtor, &*ss_label, botw::guest_to_host<const char>(0x10355338u), 0u);
        botw::abi::call<void>(kParamFixedStr64Ctor, &self->mLightMapNames[5], &*default_val, p_name,
                              p_label, &self->mData2);
        botw::abi::call<void>(kSafeStringDtor, &*ss_label, 2u);
        botw::abi::call<void>(kSafeStringDtor, &*ss_name, 2u);
        botw::abi::call<void>(kFixedStr64Dtor, &*default_val, 0u);
        botw::GuestLocal<sead::SafeString> tmp_ss;
        botw::abi::call<void>(kSafeStringDtor, &*tmp_ss, 2u);
    }

    for (u32 i = 6u; i < 8u; ++i) {
        botw::GuestLocal<sead::SafeString> default_ss;
        botw::GuestLocal<sead::FixedSafeString<64>> default_val;
        botw::GuestLocal<sead::SafeString> ss_name;
        botw::GuestLocal<sead::SafeString> ss_label;
        auto* p_def_ss = botw::abi::call<sead::SafeString*>(
            kSafeStringCtor, &*default_ss, botw::guest_to_host<const char>(0x1035526cu), 0u);
        auto* p_def_val = botw::abi::call<sead::FixedSafeString<64>*>(kFixedStr64CopyCtor,
                                                                      &*default_val, p_def_ss);
        auto* p_name = botw::abi::call<sead::SafeString*>(
            kSafeStringCtor, &*ss_name, botw::guest_to_host<const char>(0x10355428u + i * 0x14u),
            0u);
        auto* p_label = botw::abi::call<sead::SafeString*>(
            kSafeStringCtor, &*ss_label, botw::guest_to_host<const char>(0x103552d4u + i * 0x14u),
            0u);
        botw::abi::call<void>(kParamFixedStr64Ctor, &self->mLightMapNames[i], p_def_val, p_name,
                              p_label, &self->mData2);
        botw::abi::call<void>(kSafeStringDtor, &*ss_label, 2u);
        botw::abi::call<void>(kSafeStringDtor, &*ss_name, 2u);
        botw::abi::call<void>(kFixedStr64Dtor, &*default_val, 0u);
        botw::abi::call<void>(kSafeStringDtor, &*default_ss, 2u);
    }

    {
        botw::GuestLocal<sead::SafeString> obj_name;
        auto* p_obj_name = botw::abi::call<sead::SafeString*>(
            kSafeStringCtor, &*obj_name, botw::guest_to_host<const char>(0x103554c8u), 0u);
        botw::abi::call<void>(kIParameterListAddObj, &self->mParamIO, &self->mData2, p_obj_name);
        botw::abi::call<void>(kSafeStringDtor, &*obj_name, 2u);
    }

    return self;
#else
    return this;
#endif
}

void ParticleConfig::initialize(sead::Heap* heap, sead::Heap* hio_heap) {
    (void)heap;
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kSetNodeMetaIcon, this, 11u, hio_heap);
#else
    (void)hio_heap;
#endif
}

void ParticleConfig::applyResouce(const void* data) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<agl::utl::ResParameterArchive> archive;
    auto* res = botw::abi::call<agl::utl::ResParameterArchive*>(agl::utl::kResParameterArchiveCtor,
                                                                &*archive, data);
    botw::GuestLocal<agl::utl::ResParameterArchive> archive_copy;
    archive_copy->mData = res->mData;
    mParamIO.applyResParameterArchiveVirtual(*archive_copy);
#else
    (void)data;
#endif
}

BOTW_EXPORT(0x039f95e4, &ParticleConfig::construct);
BOTW_EXPORT(0x039fa760, &ParticleConfig::initialize);
BOTW_EXPORT(0x039fa768, &ParticleConfig::applyResouce);

} // namespace gsys
