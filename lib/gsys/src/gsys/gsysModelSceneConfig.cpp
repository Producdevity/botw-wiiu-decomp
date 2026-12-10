// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "gsys/gsysModelSceneConfig.h"

namespace gsys {

namespace {

#if BOTW_GUEST_LAYOUT
static constexpr u32 kSafeStringVtable = 0x10263910u;
static constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
static constexpr u32 kBufferedSafeStringCtor = 0x030b0fbcu;
static constexpr u32 kMemcpy = 0x04004fd0u;

void initFixedStr32(sead::FixedSafeString<32>* dst) {
    dst->mStringTop = gptr<const char>::from_raw(botw::host_to_guest(dst->mBuffer));
    dst->mVtable = gptr<const void>::from_raw(kBufferedSafeStringVtable);
    dst->mBufferSize = 32;
    botw::abi::call<void>(kBufferedSafeStringCtor, dst);
    dst->mVtable =
        gptr<const void>::from_raw(ModelSceneConfig::EnvObjSetTemplate::kFixedStr32BaseVtable);
    *botw::guest_to_host<char>(dst->mStringTop.raw()) = *botw::guest_to_host<char>(0x10263a00u);
    dst->mVtable =
        gptr<const void>::from_raw(ModelSceneConfig::EnvObjSetTemplate::kFixedStr32Vtable);
}

void copySafeStringToFixed32(sead::FixedSafeString<32>* dst, const sead::SafeString* src) {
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
#endif

} // namespace

ModelSceneConfig::EnvObjSetTemplate* ModelSceneConfig::EnvObjSetTemplate::construct() {
#if BOTW_GUEST_LAYOUT
    EnvObjSetTemplate* self = this;
    if (!self) {
        self = botw::abi::call<EnvObjSetTemplate*>(agl::utl::kOperatorNew,
                                                   static_cast<u32>(sizeof(EnvObjSetTemplate)));
        if (!self)
            return nullptr;
    }

    botw::abi::call<void>(agl::utl::kIParameterObjCtor, self);
    self->mVtable = gptr<const void>::from_raw(kVtable);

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
        param->initializeListNode(*ss_name, *ss_label, *ss_meta, self);
        param->mValue = val;
    };

    auto init_int = [&](agl::utl::Parameter<s32>* param, s32 val, u32 name_addr, u32 label_addr,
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
        param->constructBase(kParamIntVtable);
        param->initializeListNode(*ss_name, *ss_label, *ss_meta, self);
        param->mValue = val;
    };

    init_bool(&self->enable, false, 0x1034fec4u, 0x1034feccu, 0x1034c8e0u);
    init_int(&self->num, 8, 0x1034febcu, 0x1034fec0u, 0x1034ffccu);
    init_int(&self->ambient_light_num, 1, 0x1034ff1cu, 0x1034ff30u, 0x1034fed4u);
    init_int(&self->directional_light_num, 1, 0x1034ff44u, 0x1034ff5cu, 0x1034fed4u);
    init_int(&self->hemisphere_light_num, 1, 0x1034ffdcu, 0x1034fff4u, 0x1034fed4u);
    init_int(&self->fog_num, 1, 0x1034feacu, 0x1034feb4u, 0x1034fed4u);
    init_int(&self->light_map_obj_num, 1, 0x1034ff74u, 0x1034ff88u, 0x1034fed4u);

    botw::GuestLocal<sead::SafeString> default_src;
    default_src->mStringTop = gptr<const char>::from_raw(0x1034ff9cu);
    default_src->mVtable = gptr<const void>::from_raw(kSafeStringVtable);

    botw::GuestLocal<sead::FixedSafeString<32>> default_val;
    default_val->mStringTop = gptr<const char>::from_raw(botw::host_to_guest(default_val->mBuffer));
    default_val->mVtable = gptr<const void>::from_raw(kBufferedSafeStringVtable);
    default_val->mBufferSize = 32;
    botw::abi::call<void>(kBufferedSafeStringCtor, &*default_val);
    default_val->mVtable = gptr<const void>::from_raw(kFixedStr32BaseVtable);
    copySafeStringToFixed32(&*default_val, &*default_src);
    default_val->mVtable = gptr<const void>::from_raw(kFixedStr32Vtable);

    botw::GuestLocal<sead::SafeString> ss_name;
    ss_name->mStringTop = gptr<const char>::from_raw(0x1034ffacu);
    ss_name->mVtable = gptr<const void>::from_raw(kSafeStringVtable);
    botw::GuestLocal<sead::SafeString> ss_label;
    ss_label->mStringTop = gptr<const char>::from_raw(0x1034ffbcu);
    ss_label->mVtable = gptr<const void>::from_raw(kSafeStringVtable);
    botw::GuestLocal<sead::SafeString> ss_meta;
    ss_meta->mStringTop = gptr<const char>::from_raw(0x1034fee0u);
    ss_meta->mVtable = gptr<const void>::from_raw(kSafeStringVtable);

    self->template_name.constructBase(kParamFixedStr32Vtable);
    initFixedStr32(&self->template_name.mValue);
    self->template_name.initializeListNode(*ss_name, *ss_label, *ss_meta, self);
    copySafeStringToFixed32(&self->template_name.mValue, &*default_val);

    return self;
#else
    return this;
#endif
}

BOTW_EXPORT(0x039b8f60, &ModelSceneConfig::EnvObjSetTemplate::construct);

} // namespace gsys
