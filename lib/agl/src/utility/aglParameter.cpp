// Adapted from open-ead/agl and open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "utility/aglParameter.h"

#include <new>

namespace agl::utl {

namespace {

[[maybe_unused]] void safeStringAssign(sead::SafeString* self, const sead::SafeString* other) {
    self->mStringTop = other->mStringTop;
}

[[maybe_unused]] sead::SafeString* safeStringCtor(sead::SafeString* self, const char* str) {
    if (!self) {
        self = botw::abi::call<sead::SafeString*>(kOperatorNew,
                                                  static_cast<u32>(sizeof(sead::SafeString)));
        if (!self)
            return nullptr;
    }
    self->mStringTop = str;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#endif
    return self;
}

[[maybe_unused]] void safeStringDtor(sead::SafeString* self, u32 flags) {
    if (self && (flags & 1u) != 0)
        botw::abi::tail_call<void>(kOperatorDelete, self);
}

[[maybe_unused]] sead::Vector3f* vec3Ctor(sead::Vector3f* self, f32 x, f32 y, f32 z) {
    if (!self) {
        self = botw::abi::call<sead::Vector3f*>(kOperatorNew,
                                                static_cast<u32>(sizeof(sead::Vector3f)));
        if (!self)
            return nullptr;
    }
    self->y = y;
    self->x = x;
    self->z = z;
    return self;
}

template <typename T> Parameter<T>* parameterCtor(Parameter<T>* self) {
    if (!self) {
        self = botw::abi::call<Parameter<T>*>(kOperatorNew, static_cast<u32>(sizeof(Parameter<T>)));
        if (!self)
            return nullptr;
    }
    self->constructBase(ParameterTraits<T>::kVtable);
    return self;
}

inline f32 quietFloat(f32 v) { return static_cast<f32>(static_cast<f64>(v)); }

template <typename T>
void parameterInitScalar(Parameter<T>* self, const be<T>* value, const sead::SafeString* name,
                         const sead::SafeString* label, IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> meta(botw::guest_rodata_cstr(""));
    self->initializeListNode(*name, *label, *meta, obj);
    if constexpr (std::is_same_v<T, bool>) {
        u8 raw{};
        std::memcpy(&raw, value, 1);
        std::memcpy(&self->mValue, &raw, 1);
    } else if constexpr (std::is_same_v<T, f32>) {
        self->mValue = quietFloat(static_cast<f32>(*value));
    } else {
        self->mValue = static_cast<T>(*value);
    }
}

[[maybe_unused]] void parameterInitVec3(Parameter<sead::Vector3f>* self,
                                        const sead::Vector3f* value, const sead::SafeString* name,
                                        const sead::SafeString* label, IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> meta(botw::guest_rodata_cstr(""));
    self->initializeListNode(*name, *label, *meta, obj);
    self->mValue.x = quietFloat(static_cast<f32>(value->x));
    self->mValue.y = quietFloat(static_cast<f32>(value->y));
    self->mValue.z = quietFloat(static_cast<f32>(value->z));
}

[[maybe_unused]] void parameterInitString(Parameter<sead::SafeString>* self,
                                          const sead::SafeString* value,
                                          const sead::SafeString* name,
                                          const sead::SafeString* label, IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> meta(botw::guest_rodata_cstr(""));
    self->initializeListNode(*name, *label, *meta, obj);
    self->mValue.mStringTop = value->mStringTop;
}

} // namespace

void ParameterBase::initializeListNodeImpl(const sead::SafeString* name,
                                           const sead::SafeString* label,
                                           const sead::SafeString* meta, IParameterObj* obj) {
    (void)label;
    (void)meta;
    mNext = nullptr;
    mNameHash = botw::abi::call<u32>(kCalcHash, name);
    if (obj)
        botw::abi::call<void>(kPushBackListNode, obj, this);
}

namespace {

[[maybe_unused]] IParameterObj* iParameterObjCtor(IParameterObj* self) {
    if (!self) {
        self =
            botw::abi::call<IParameterObj*>(kOperatorNew, static_cast<u32>(sizeof(IParameterObj)));
        if (!self)
            return nullptr;
    }
    self->mParamListHead = nullptr;
    self->mParamListTail = nullptr;
    self->mParamListSize = 0;
    self->mNameHash = 0;
    self->mNext = nullptr;
    self->mName = nullptr;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x1036cb28u);
#endif
    return self;
}

[[maybe_unused]] ParameterBase* parameterBaseCtor(ParameterBase* self) {
    if (!self) {
        self =
            botw::abi::call<ParameterBase*>(kOperatorNew, static_cast<u32>(sizeof(ParameterBase)));
        if (!self)
            return nullptr;
    }
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(ParameterBase::kBaseVtable);
#endif
    botw::GuestLocal<sead::SafeString> ss_name(botw::guest_rodata_cstr("default"));
    botw::GuestLocal<sead::SafeString> ss_label(botw::guest_rodata_cstr("parameter"));
    botw::GuestLocal<sead::SafeString> ss_meta(botw::guest_rodata_cstr(""));
    self->initializeListNode(*ss_name, *ss_label, *ss_meta, nullptr);
    return self;
}

[[maybe_unused]] ParameterBase* parameterBaseCtorWithArgs(ParameterBase* self,
                                                          const sead::SafeString* name,
                                                          const sead::SafeString* label,
                                                          IParameterObj* obj) {
    if (!self) {
        self =
            botw::abi::call<ParameterBase*>(kOperatorNew, static_cast<u32>(sizeof(ParameterBase)));
        if (!self)
            return nullptr;
    }
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(ParameterBase::kBaseVtable);
    botw::GuestLocal<sead::SafeString> ss_meta(sead::SafeString::fromGuestAddr(0x1036c4a4u));
#else
    botw::GuestLocal<sead::SafeString> ss_meta(botw::guest_rodata_cstr(""));
#endif
    self->initializeListNode(*name, *label, *ss_meta, obj);
    return self;
}

} // namespace

bool ParameterBase::copy(const ParameterBase& other) {
#if BOTW_GUEST_LAYOUT
    const u32 self_vtable = mVtable.raw();
    const u32 other_vtable = other.mVtable.raw();
    const u32 self_get_type = *botw::guest_to_host<be<u32>>(self_vtable + 0x3Cu);
    const u32 self_type = botw::abi::call<u32>(self_get_type, this);
    const u32 other_get_type = *botw::guest_to_host<be<u32>>(other_vtable + 0x3Cu);
    const u32 other_type = botw::abi::call<u32>(other_get_type, &other);
    if (self_type != other_type)
        return false;
    if (static_cast<u32>(mNameHash) != static_cast<u32>(other.mNameHash))
        return false;
    const u32 cur_vtable = mVtable.raw();
    const u32 copy_unsafe = *botw::guest_to_host<be<u32>>(cur_vtable + 0x1Cu);
    botw::abi::call<void>(copy_unsafe, this, &other);
    return true;
#else
    if (mNameHash != other.mNameHash)
        return false;
    copyUnsafe(other);
    return true;
#endif
}

void ParameterBase::copyUnsafe(const ParameterBase& other) {
#if BOTW_GUEST_LAYOUT
    const u32 other_get_type = *botw::guest_to_host<be<u32>>(other.mVtable.raw() + 0x3Cu);
    if (static_cast<ParameterType>(botw::abi::call<u32>(other_get_type, &other)) ==
        ParameterType::StringRef) {
        const u32 self_type_ptr = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x5Cu);
        auto* dest = botw::abi::call<sead::SafeString*>(self_type_ptr, this);
        const u32 other_const_type_ptr = *botw::guest_to_host<be<u32>>(other.mVtable.raw() + 0x54u);
        const auto* src = botw::abi::call<const sead::SafeString*>(other_const_type_ptr, &other);
        const u32 assign_fn = *botw::guest_to_host<be<u32>>(dest->mVtable.raw() + 0x14u);
        botw::abi::call<void>(assign_fn, dest, src);
        return;
    }

    const u32 self_ptr_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x4Cu);
    auto* dest = botw::abi::call<u8*>(self_ptr_fn, this);
    const u32 other_ptr_fn = *botw::guest_to_host<be<u32>>(other.mVtable.raw() + 0x44u);
    const auto* src = botw::abi::call<const u8*>(other_ptr_fn, &other);
    const u32 size_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x64u);
    const s32 n = botw::abi::call<s32>(size_fn, this);
    for (s32 i = 0; i < n; ++i)
        dest[i] = src[i];
#else
    (void)other;
#endif
}

bool ParameterBase::makeZero() {
#if BOTW_GUEST_LAYOUT
    const u32 get_type_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x3Cu);
    const auto type = static_cast<ParameterType>(botw::abi::call<u32>(get_type_fn, this));
    switch (type) {
    case ParameterType::F32: {
        const u32 ptr_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x4Cu);
        *botw::abi::call<be<f32>*>(ptr_fn, this) = 0.0f;
        return true;
    }
    case ParameterType::Vec2: {
        const u32 ptr_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x4Cu);
        auto* v = botw::abi::call<be<f32>*>(ptr_fn, this);
        v[0] = 0.0f;
        v[1] = 0.0f;
        return true;
    }
    case ParameterType::Vec3: {
        const u32 ptr_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x4Cu);
        auto* v = botw::abi::call<sead::Vector3f*>(ptr_fn, this);
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
        return true;
    }
    case ParameterType::Vec4:
    case ParameterType::Color: {
        const u32 ptr_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x4Cu);
        auto* v = botw::abi::call<be<f32>*>(ptr_fn, this);
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 0.0f;
        return true;
    }
    case ParameterType::Quat: {
        const u32 ptr_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x4Cu);
        auto* q = botw::abi::call<sead::Quatf*>(ptr_fn, this);
        q->x = 0.0f;
        q->y = 0.0f;
        q->z = 0.0f;
        q->w = 1.0f;
        return true;
    }
    default:
        return false;
    }
#else
    return false;
#endif
}

bool ParameterBase::isInterpolatable() const {
#if BOTW_GUEST_LAYOUT
    const u32 get_type_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x3Cu);
    const auto type = static_cast<ParameterType>(botw::abi::call<u32>(get_type_fn, this));
    return type == ParameterType::F32 || type == ParameterType::Vec2 ||
           type == ParameterType::Vec3 || type == ParameterType::Vec4 ||
           type == ParameterType::Color || type == ParameterType::Quat;
#else
    return false;
#endif
}

void ParameterBase::applyResource(const ResParameter* res) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kResParameterGetDataSize = 0x03ade8c0u;
    constexpr u32 kOSBlockMove = 0x04004fd0u;

    botw::GuestLocal<ResParameter> local_res(*res);
    const u32 get_type_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x3Cu);
    const auto type = static_cast<ParameterType>(botw::abi::call<u32>(get_type_fn, this));
    if (type == ParameterType::Bool) {
        const u32 ptr_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x4Cu);
        ResParameterData* rdata = local_res->mPtr;
        const auto* src_u32 = reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(rdata) +
                                                               rdata->getOffset());
        auto* dst = botw::abi::call<be<bool>*>(ptr_fn, this);
        *dst = (static_cast<u32>(*src_u32) != 0u);
    } else {
        const u32 is_internal_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x8Cu);
        if (botw::abi::call<bool>(is_internal_fn, this)) {
            const u32 get_type_fn2 = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x3Cu);
            if (static_cast<ParameterType>(botw::abi::call<u32>(get_type_fn2, this)) ==
                ParameterType::StringRef) {
                const u32 type_ptr_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x5Cu);
                auto* dst = botw::abi::call<sead::SafeString*>(type_ptr_fn, this);
                ResParameterData* rdata = local_res->mPtr;
                const char* cstr = reinterpret_cast<const char*>(
                    reinterpret_cast<const u8*>(rdata) + rdata->getOffset());
                botw::GuestLocal<sead::SafeString> ss(cstr);
                const u32 assign_fn = *botw::guest_to_host<be<u32>>(dst->mVtable.raw() + 0x14u);
                botw::abi::call<void>(assign_fn, dst, ss.ptr());
            } else {
                const u32 ptr_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x4Cu);
                void* dst = botw::abi::call<void*>(ptr_fn, this);
                const u32 size_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x64u);
                ResParameterData* rdata = local_res->mPtr;
                const void* src = reinterpret_cast<const u8*>(rdata) + rdata->getOffset();
                const u32 data_size = botw::abi::call<u32>(size_fn, this);
                const u32 res_size =
                    botw::abi::call<u32>(kResParameterGetDataSize, local_res.ptr());
                const u32 copy_size = data_size < res_size ? data_size : res_size;
                botw::abi::call<void>(kOSBlockMove, dst, src, copy_size, 0u);
            }
        }
    }

    ResParameterData* rdata = local_res->mPtr;
    const void* data_ptr = reinterpret_cast<const u8*>(rdata) + rdata->getOffset();
    const u32 post_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x7Cu);
    const u32 res_size = botw::abi::call<u32>(kResParameterGetDataSize, local_res.ptr());
    botw::abi::call<void>(post_fn, this, data_ptr, res_size);
#else
    (void)res;
#endif
}

namespace {

[[maybe_unused]] u32 parameterBaseCalcHash(const sead::SafeString* name) {
#if BOTW_GUEST_LAYOUT
    u32 fn = *botw::guest_to_host<be<u32>>(name->mVtable.raw() + 0x1Cu); // assureTerminationImpl_
    botw::abi::call<void>(fn, name);
    return botw::abi::call<u32>(0x030c5d30u, name->cstr()); // sead::HashCRC32::calcStringHash
#else
    (void)name;
    return 0u;
#endif
}

} // namespace

BOTW_EXPORT(0x030b0cb8, &safeStringAssign);
BOTW_EXPORT(0x03acfdbc, &parameterBaseCalcHash);
BOTW_EXPORT(0x03acfdfc, &ParameterBase::initializeListNodeImpl);
BOTW_EXPORT(0x03acfe58, &parameterBaseCtor);
BOTW_EXPORT(0x03acfef4, &parameterBaseCtorWithArgs);
BOTW_EXPORT(0x03ad0620, &ParameterBase::isInterpolatable);
BOTW_EXPORT(0x03ad0684, &ParameterBase::applyResource);
BOTW_EXPORT(0x03ad4ed0, &iParameterObjCtor);
BOTW_EXPORT(0x0377190c, &parameterInitString);
BOTW_EXPORT(0x03771974, &safeStringCtor);
BOTW_EXPORT(0x037719c4, &safeStringDtor);
BOTW_EXPORT(0x037719d8, &parameterInitScalar<bool>);
BOTW_EXPORT(0x03771a3c, &parameterCtor<f32>);
BOTW_EXPORT(0x03771a90, &parameterCtor<s32>);
BOTW_EXPORT(0x03771ae4, &parameterInitScalar<f32>);
BOTW_EXPORT(0x03771b48, &parameterInitScalar<s32>);
BOTW_EXPORT(0x03771bac, &parameterInitVec3);
BOTW_EXPORT(0x03771c20, &vec3Ctor);

} // namespace agl::utl
