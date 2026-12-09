// Adapted from open-ead/agl (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "math/seadQuat.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"

namespace agl::utl {

static constexpr u32 kOperatorNew = 0x0308e578u;
static constexpr u32 kOperatorDelete = 0x0308e6d0u;
static constexpr u32 kIParameterObjCtor = 0x03ad4ed0u;
static constexpr u32 kParameterBaseCtor = 0x03acfe58u;
static constexpr u32 kParameterBaseInitListNode = 0x03acfdfcu;

class IParameterObj {
  public:
    static constexpr u32 kParameterObjVtable = 0x1030f0b8u;

    void constructBase() {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(kIParameterObjCtor, this);
        mVtable = gptr<const void>::from_raw(kParameterObjVtable);
#endif
    }

    be<u32> mUnknown0;
    gptr<void> mUnknown4;
    gptr<void> mUnknown8;
    be<u32> mUnknownC;
    gptr<void> mUnknown10;
    gptr<void> mUnknown14;
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};
BOTW_CHECK_SIZE(IParameterObj, 0x1c);

class ParameterObj : public IParameterObj {
  public:
    ParameterObj() { constructBase(); }
};
BOTW_CHECK_SIZE(ParameterObj, 0x1c);

class ParameterBase {
  public:
    static constexpr u32 kBaseVtable = 0x1036c510u;
    static constexpr u32 kCalcHash = 0x03acfdbcu;
    static constexpr u32 kPushBackListNode = 0x03ad4f2cu;

    void constructBase(u32 vtbl_addr) {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(kParameterBaseCtor, this);
        mVtable = gptr<const void>::from_raw(vtbl_addr);
#else
        (void)vtbl_addr;
#endif
    }

    void initializeListNode(const sead::SafeString& name, const sead::SafeString& label,
                            const sead::SafeString& meta, IParameterObj* obj) {
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(kParameterBaseInitListNode, this, &name, &label, &meta, obj);
#else
        (void)name;
        (void)label;
        (void)meta;
        (void)obj;
#endif
    }

    void initializeListNodeImpl(const sead::SafeString* name, const sead::SafeString* label,
                                const sead::SafeString* meta, IParameterObj* obj);

    be<u32> mNameHash;
    gptr<ParameterBase> mNext;
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};
BOTW_CHECK_SIZE(ParameterBase, 0x0c);

template <typename T> struct ParameterTraits;

template <> struct ParameterTraits<bool> {
    static constexpr u32 kVtable = 0x1030ede8u;
    using Storage = be<bool>;
};

template <> struct ParameterTraits<s32> {
    static constexpr u32 kVtable = 0x1030ee78u;
    using Storage = be<s32>;
};

template <> struct ParameterTraits<u32> {
    static constexpr u32 kVtable = 0x102dbb7cu;
    using Storage = be<u32>;
};

template <> struct ParameterTraits<f32> {
    static constexpr u32 kVtable = 0x1030ef08u;
    using Storage = be<f32>;
};

template <> struct ParameterTraits<sead::Vector3f> {
    static constexpr u32 kVtable = 0x1030ef98u;
    using Storage = sead::Vector3f;
};

template <> struct ParameterTraits<sead::Quatf> {
    static constexpr u32 kVtable = 0x10340278u;
    using Storage = sead::Quatf;
};

template <> struct ParameterTraits<sead::SafeString> {
    static constexpr u32 kVtable = 0x1030f028u;
    using Storage = sead::SafeString;
};

template <typename T> class Parameter : public ParameterBase {
  public:
    using Storage = typename ParameterTraits<T>::Storage;

    Parameter() { constructBase(ParameterTraits<T>::kVtable); }

    explicit Parameter(u32 vtbl_addr) { constructBase(vtbl_addr); }

    Parameter(const T& value, const char* name, const char* label, const char* meta,
              IParameterObj* obj, u32 vtbl_addr = ParameterTraits<T>::kVtable) {
        constructBase(vtbl_addr);
        init(value, name, label, meta, obj);
    }

    void init(const T& value, const char* name, const char* label, IParameterObj* obj) {
        botw::GuestLocal<sead::SafeString> ss_name(botw::guest_rodata_cstr(name));
        botw::GuestLocal<sead::SafeString> ss_label(botw::guest_rodata_cstr(label));
        botw::GuestLocal<sead::SafeString> ss_meta(botw::guest_rodata_cstr(""));
        initializeListNode(*ss_name, *ss_label, *ss_meta, obj);
        mValue = value;
    }

    void init(const T& value, const char* name, const char* label, const char* meta,
              IParameterObj* obj) {
        botw::GuestLocal<sead::SafeString> ss_name(botw::guest_rodata_cstr(name));
        botw::GuestLocal<sead::SafeString> ss_label(botw::guest_rodata_cstr(label));
        botw::GuestLocal<sead::SafeString> ss_meta(botw::guest_rodata_cstr(meta));
        initializeListNode(*ss_name, *ss_label, *ss_meta, obj);
        mValue = value;
    }

    const T& ref() const { return mValue; }

    Storage mValue;
};

template <> class Parameter<sead::SafeString> : public ParameterBase {
  public:
    Parameter() { constructBase(ParameterTraits<sead::SafeString>::kVtable); }

    Parameter(const char* value, const char* name, const char* label, const char* meta,
              IParameterObj* obj, u32 vtbl_addr = ParameterTraits<sead::SafeString>::kVtable) {
        constructBase(vtbl_addr);
        init(value, name, label, meta, obj);
    }

    void init(const char* value, const char* name, const char* label, IParameterObj* obj) {
        botw::GuestLocal<sead::SafeString> ss_name(botw::guest_rodata_cstr(name));
        botw::GuestLocal<sead::SafeString> ss_label(botw::guest_rodata_cstr(label));
        botw::GuestLocal<sead::SafeString> ss_meta(botw::guest_rodata_cstr(""));
        initializeListNode(*ss_name, *ss_label, *ss_meta, obj);
        mValue.mStringTop = botw::guest_rodata_cstr(value);
    }

    void init(const char* value, const char* name, const char* label, const char* meta,
              IParameterObj* obj) {
        botw::GuestLocal<sead::SafeString> ss_name(botw::guest_rodata_cstr(name));
        botw::GuestLocal<sead::SafeString> ss_label(botw::guest_rodata_cstr(label));
        botw::GuestLocal<sead::SafeString> ss_meta(botw::guest_rodata_cstr(meta));
        initializeListNode(*ss_name, *ss_label, *ss_meta, obj);
        mValue.mStringTop = botw::guest_rodata_cstr(value);
    }

    sead::SafeString mValue;
};

template <s32 N> class Parameter<sead::FixedSafeString<N>> : public ParameterBase {
  public:
    Parameter() = default;

    void init(const sead::SafeString& value, const char* name, const char* label,
              IParameterObj* obj) {
        botw::GuestLocal<sead::SafeString> ss_name(botw::guest_rodata_cstr(name));
        botw::GuestLocal<sead::SafeString> ss_label(botw::guest_rodata_cstr(label));
        botw::GuestLocal<sead::SafeString> ss_meta(botw::guest_rodata_cstr(""));
        initializeListNode(*ss_name, *ss_label, *ss_meta, obj);
#if BOTW_GUEST_LAYOUT
        u32 assure_fn = *botw::guest_to_host<be<u32>>(value.mVtable.raw() + 0x1cu);
        botw::abi::call<void>(assure_fn, &value);
        const char* src_top = value.cstr();
        char* dst_top = const_cast<char*>(mValue.cstr());
        if (dst_top == src_top)
            return;
        u32 assure_fn2 = *botw::guest_to_host<be<u32>>(value.mVtable.raw() + 0x1cu);
        botw::abi::call<void>(assure_fn2, &value);
        const char* s = value.cstr();
        u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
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
        const s32 buf_size = static_cast<s32>(mValue.mBufferSize);
        if (len >= buf_size)
            len = buf_size - 1;
        botw::abi::call<void>(0x04004fd0u, dst_top, src_top, static_cast<u32>(len), 0u);
        *botw::guest_to_host<char>(mValue.mStringTop.raw() + static_cast<u32>(len)) =
            static_cast<char>(nul);
#else
        (void)value;
#endif
    }

    sead::FixedSafeString<N> mValue;
};

BOTW_CHECK_SIZE(Parameter<bool>, 0x10);
BOTW_CHECK_SIZE(Parameter<s32>, 0x10);
BOTW_CHECK_SIZE(Parameter<f32>, 0x10);
BOTW_CHECK_SIZE(Parameter<sead::Vector3f>, 0x18);
BOTW_CHECK_SIZE(Parameter<sead::SafeString>, 0x14);

} // namespace agl::utl
