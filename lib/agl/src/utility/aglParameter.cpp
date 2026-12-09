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
    self->mUnknown0 = 0;
    self->mUnknown4 = nullptr;
    self->mUnknown8 = nullptr;
    self->mUnknownC = 0;
    self->mUnknown10 = nullptr;
    self->mUnknown14 = nullptr;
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

[[maybe_unused]] bool parameterBaseCopy(ParameterBase* self, const ParameterBase* other) {
#if BOTW_GUEST_LAYOUT
    const u32 self_vtable = self->mVtable.raw();
    const u32 other_vtable = other->mVtable.raw();
    const u32 self_get_type = *botw::guest_to_host<be<u32>>(self_vtable + 0x3Cu);
    const u32 self_type = botw::abi::call<u32>(self_get_type, self);
    const u32 other_get_type = *botw::guest_to_host<be<u32>>(other_vtable + 0x3Cu);
    const u32 other_type = botw::abi::call<u32>(other_get_type, other);
    if (self_type != other_type)
        return false;
    if (static_cast<u32>(self->mNameHash) != static_cast<u32>(other->mNameHash))
        return false;
    const u32 cur_vtable = self->mVtable.raw();
    const u32 copy_unsafe = *botw::guest_to_host<be<u32>>(cur_vtable + 0x1Cu);
    botw::abi::call<void>(copy_unsafe, self, other);
    return true;
#else
    if (self->mNameHash != other->mNameHash)
        return false;
    return true;
#endif
}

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
