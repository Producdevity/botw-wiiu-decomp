// Adapted from open-ead/agl (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "gfx/seadColor.h"
#include "math/seadQuat.h"
#include "math/seadVector.h"
#include "prim/seadSafeString.h"
#include "utility/aglResParameter.h"

namespace agl::utl {

class IParameterList;
class ParameterBase;

enum class ParameterType : u32 {
    Bool = 0,
    F32 = 1,
    Int = 2,
    Vec2 = 3,
    Vec3 = 4,
    Vec4 = 5,
    Color = 6,
    String32 = 7,
    String64 = 8,
    Curve1 = 9,
    Curve2 = 10,
    Curve3 = 11,
    Curve4 = 12,
    BufferInt = 13,
    BufferF32 = 14,
    String256 = 15,
    Quat = 16,
    U32 = 17,
    BufferU32 = 18,
    BufferBinary = 19,
    StringRef = 20,
    Special = 21,
};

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

    void pushBackListNode(ParameterBase* node);
    void copy_(ParameterBase* first, ParameterBase* last, const ParameterBase* src_first,
               const ParameterBase* src_last);
    void copyLerp_(ParameterBase* first, ParameterBase* last, const ParameterBase* src1_first,
                   const ParameterBase* src1_last, const ParameterBase* src2_first,
                   const ParameterBase* src2_last, f32 t);
    ParameterBase* searchParameter_(u32 hash) const;
    void copy(const IParameterObj& obj);
    void copyLerp(const IParameterObj& obj1, const IParameterObj& obj2, f32 t);
    void applyResParameterObj(const ResParameterObj* obj1, const ResParameterObj* obj2, f32 t,
                              IParameterList* list);
    bool isApply_(const ResParameterObj* res) const;

    gptr<ParameterBase> mParamListHead;
    gptr<ParameterBase> mParamListTail;
    be<s32> mParamListSize;
    be<u32> mNameHash;
    gptr<IParameterObj> mNext;
    gptr<const char> mName;
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};
BOTW_CHECK_SIZE(IParameterObj, 0x1c);
BOTW_CHECK_OFFSET(IParameterObj, mParamListHead, 0x00);
BOTW_CHECK_OFFSET(IParameterObj, mParamListTail, 0x04);
BOTW_CHECK_OFFSET(IParameterObj, mParamListSize, 0x08);
BOTW_CHECK_OFFSET(IParameterObj, mNameHash, 0x0c);
BOTW_CHECK_OFFSET(IParameterObj, mNext, 0x10);
BOTW_CHECK_OFFSET(IParameterObj, mName, 0x14);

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
    bool copy(const ParameterBase& other);
    void copyUnsafe(const ParameterBase& other);
    bool makeZero();
    bool isInterpolatable() const;
    void applyResource(const ResParameter* res);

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

template <> struct ParameterTraits<sead::Vector2f> {
    static constexpr u32 kVtable = 0x1030ef68u;
    using Storage = sead::Vector2f;
};

template <> struct ParameterTraits<sead::Vector3f> {
    static constexpr u32 kVtable = 0x1030ef98u;
    using Storage = sead::Vector3f;
};

template <> struct ParameterTraits<sead::Quatf> {
    static constexpr u32 kVtable = 0x10340278u;
    using Storage = sead::Quatf;
};

template <> struct ParameterTraits<sead::Color4f> {
    static constexpr u32 kVtable = 0x1030f028u;
    using Storage = sead::Color4f;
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
