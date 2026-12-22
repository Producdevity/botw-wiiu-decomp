// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "gsys/gsysModelSceneConfig.h"
#include "botw/globals.h"

namespace gsys {

namespace {

#if BOTW_GUEST_LAYOUT
static constexpr u32 kSafeStringVtable = 0x10263910u;
static constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
static constexpr u32 kBufferedSafeStringCtor = 0x030b0fbcu;
static constexpr u32 kMemcpy = 0x04004fd0u;
static constexpr u32 kEnvObjSetTemplateListCtor = 0x039b9558u;
static constexpr u32 kVecCtor = 0x0420cbd8u;
static constexpr u32 kModelSceneConfigCtor = 0x039b4a64u;
static constexpr u32 kParamFixedStr32Ctor = 0x039bba78u;
static constexpr u32 kEnvObjSetTemplateCtor = 0x039b8f60u;
static constexpr u32 kHostIORegister = 0x03a1bd38u;
static constexpr u32 kFormatFixedStr32 = 0x039bb268u;
static constexpr u32 kSystemInstancePtr = 0x1047ed30u;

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

ModelSceneConfigList* ModelSceneConfigList::construct() {
#if BOTW_GUEST_LAYOUT
    ModelSceneConfigList* self = this;
    if (!self) {
        self = botw::abi::call<ModelSceneConfigList*>(
            agl::utl::kOperatorNew, static_cast<u32>(sizeof(ModelSceneConfigList)));
        if (!self)
            return nullptr;
    }

    self->mHostIONodeVtable = gptr<const void>::from_raw(kHostIONodeBaseVtable);
    {
        botw::GuestLocal<sead::SafeString> ss_type(botw::guest_rodata_cstr("gmsconf"));
        self->mParamIO.constructIO(*ss_type, 0u);
    }
    self->mHostIONodeVtable = gptr<const void>::from_raw(kHostIONodeVtable);
    self->mParamIO.mVtable = gptr<const void>::from_raw(kParamIOVtable);

    self->mNameArrayObj.constructBase();
    botw::abi::call<void>(kEnvObjSetTemplateListCtor, &self->mEnvObjSetTemplateList);
    botw::abi::call<void>(kVecCtor, &self->mConfigs[0], 32u,
                          static_cast<u32>(sizeof(ModelSceneConfig)), kModelSceneConfigCtor);
    botw::abi::call<void>(kVecCtor, &self->mConfigNames[0], 32u,
                          static_cast<u32>(sizeof(agl::utl::Parameter<sead::FixedSafeString<32>>)),
                          kParamFixedStr32Ctor);
    botw::abi::call<void>(kVecCtor, &self->mEnvObjSetTemplates[0], 8u,
                          static_cast<u32>(sizeof(ModelSceneConfig::EnvObjSetTemplate)),
                          kEnvObjSetTemplateCtor);

    self->mCurrentConfigIndex = -1;
    self->mResource = nullptr;
    self->mNeedReload = true;

    const gptr<const u8> sys_inst = botw::global_at<gptr<const u8>, kSystemInstancePtr>();
    const u32 sys_param = static_cast<u32>(
        *reinterpret_cast<const be<u32>*>(static_cast<const u8*>(sys_inst) + 0x3cu));
    botw::abi::call<void>(kHostIORegister, self, 0u, 2u, sys_param);

    {
        botw::GuestLocal<sead::SafeString> ss_name_array(botw::guest_rodata_cstr("name_array"));
        self->mParamIO.addObj(&self->mNameArrayObj, *ss_name_array);
    }
    {
        botw::GuestLocal<sead::SafeString> ss_tpl_list(
            botw::guest_rodata_cstr("env_obj_set_template"));
        self->mParamIO.addList(&self->mEnvObjSetTemplateList, *ss_tpl_list);
    }

    for (u32 i = 0; i < 8u; ++i) {
        botw::GuestLocal<sead::FixedSafeString<32>> tpl_name(sead::SafeString::NoInitTag{});
        botw::abi::call<void>(kFormatFixedStr32, tpl_name.ptr(),
                              botw::guest_rodata_cstr("env_obj_set_template_%02d"), i);
        self->mEnvObjSetTemplateList.addObj(&self->mEnvObjSetTemplates[i], *tpl_name);
    }

    self->mEnvObjSetTemplates[0].enable.mValue = true;

    for (u32 i = 0; i < static_cast<u32>(ModelSceneConfig::cConfig_Max); ++i) {
        botw::GuestLocal<sead::FixedSafeString<32>> cfg_name(sead::SafeString::NoInitTag{});
        botw::abi::call<void>(kFormatFixedStr32, cfg_name.ptr(),
                              botw::guest_rodata_cstr("config_%02d"), i);

        botw::GuestLocal<sead::SafeString> default_src(botw::guest_rodata_cstr(""));
        botw::GuestLocal<sead::FixedSafeString<32>> default_val;
        default_val->mStringTop = default_val->mBuffer;
        default_val->mVtable = gptr<const void>::from_raw(kBufferedSafeStringVtable);
        default_val->mBufferSize = 32;
        botw::abi::call<void>(kBufferedSafeStringCtor, default_val.ptr());
        default_val->mVtable =
            gptr<const void>::from_raw(ModelSceneConfig::EnvObjSetTemplate::kFixedStr32BaseVtable);
        copySafeStringToFixed32(default_val.ptr(), default_src.ptr());
        default_val->mVtable =
            gptr<const void>::from_raw(ModelSceneConfig::EnvObjSetTemplate::kFixedStr32Vtable);

        botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::fromGuestAddr(0x10350080u));
        botw::GuestLocal<sead::SafeString> ss_meta(botw::guest_rodata_cstr(""));
        self->mConfigNames[i].initializeListNode(*cfg_name, *ss_label, *ss_meta,
                                                 &self->mNameArrayObj);
        copySafeStringToFixed32(&self->mConfigNames[i].mValue, default_val.ptr());
        self->mConfigs[i].mpConfigList = self;
    }

    return self;
#else
    mCurrentConfigIndex = -1;
    mResource = nullptr;
    mNeedReload = true;
    mEnvObjSetTemplates[0].enable.mValue = true;
    for (u32 i = 0; i < static_cast<u32>(ModelSceneConfig::cConfig_Max); ++i)
        mConfigs[i].mpConfigList = this;
    return this;
#endif
}

BOTW_EXPORT(0x039b95b4, &ModelSceneConfigList::construct);

} // namespace gsys
