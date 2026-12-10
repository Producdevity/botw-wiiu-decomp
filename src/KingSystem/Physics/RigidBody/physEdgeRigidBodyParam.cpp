// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameter.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys::phys {

struct EdgeStringParam {
    BOTW_PAD(0x00, 0x08);
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
    sead::SafeString mValue;
};
BOTW_CHECK_SIZE(EdgeStringParam, 0x14);

class EdgeRigidBodyParam : public agl::utl::IParameterObj {
  public:
    static constexpr u32 kSafeStringAssign = 0x030b0cb8u;

    static EdgeRigidBodyParam* construct(EdgeRigidBodyParam* self);

    EdgeStringParam mName;
    EdgeStringParam mSetName;
    EdgeStringParam mBodyName;
};
BOTW_CHECK_SIZE(EdgeRigidBodyParam, 0x58);
BOTW_CHECK_OFFSET(EdgeRigidBodyParam, mName, 0x1c);
BOTW_CHECK_OFFSET(EdgeRigidBodyParam, mSetName, 0x30);
BOTW_CHECK_OFFSET(EdgeRigidBodyParam, mBodyName, 0x44);

EdgeRigidBodyParam* EdgeRigidBodyParam::construct(EdgeRigidBodyParam* self) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<EdgeRigidBodyParam*>(agl::utl::kOperatorNew, 0x58u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(agl::utl::kIParameterObjCtor, self);
    self->mVtable = gptr<const void>::from_raw(0x10333194u);

    auto init_str_param = [self](EdgeStringParam* p, u32 name_addr) {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(name_addr));
        botw::abi::call<void>(agl::utl::kParameterBaseCtor, p);
        p->mValue = sead::SafeString::fromGuestAddr(0x10263a00u);
        p->mVtable = gptr<const void>::from_raw(0x103330ccu);
        botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(0x10333028u));
        botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, p, name.ptr(), name.ptr(),
                              meta.ptr(), self);
        botw::abi::call<void>(kSafeStringAssign, &p->mValue,
                              botw::guest_to_host<const sead::SafeString>(0x10549fecu));
    };

    init_str_param(&self->mName, 0x10333174u);
    init_str_param(&self->mSetName, 0x1033315cu);
    init_str_param(&self->mBodyName, 0x10333168u);
    return self;
#else
    return self;
#endif
}

struct HeapVtableView {
    BOTW_PAD(0x00, 0x0c);
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};

class EdgeRigidBodySetParam {
  public:
    static constexpr u32 kHeapMgrGetCurrentHeap = 0x030aa1acu;
    static constexpr u32 kFormatFixedString = 0x038d5d30u;
    static constexpr u32 kAddObj = 0x03ad425cu;

    void parse(s32 count, sead::Heap* heap);

    BOTW_PAD(0x00, 0x24);
    be<s32> mCount;
    gptr<EdgeRigidBodyParam> mBuf;
};
BOTW_CHECK_OFFSET(EdgeRigidBodySetParam, mCount, 0x24);
BOTW_CHECK_OFFSET(EdgeRigidBodySetParam, mBuf, 0x28);

void EdgeRigidBodySetParam::parse(s32 count, sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    if (count <= 0)
        return;
    if (!heap) {
        void* heap_mgr = botw::global_at<gptr<void>, 0x1046c8b0u>();
        heap = botw::abi::call<sead::Heap*>(kHeapMgrGetCurrentHeap, heap_mgr);
    }
    auto* hv = reinterpret_cast<HeapVtableView*>(heap);
    const u32 alloc_fn = *botw::guest_to_host<be<u32>>(hv->mVtable.raw() + 0x34u);
    auto* buf =
        botw::abi::call<EdgeRigidBodyParam*>(alloc_fn, heap, static_cast<u32>(count * 88), 4u);
    if (buf) {
        for (s32 i = 0; i < count; ++i)
            EdgeRigidBodyParam::construct(&buf[i]);
        mBuf = buf;
        mCount = count;
    }
    for (s32 i = 0; i < count; ++i) {
        EdgeRigidBodyParam* elem =
            (static_cast<u32>(i) < static_cast<u32>(static_cast<s32>(mCount)))
                ? &mBuf[i]
                : static_cast<EdgeRigidBodyParam*>(mBuf);
        botw::GuestLocal<sead::FixedSafeString<32>> name;
        const auto* fmt_str = botw::abi::call<const sead::SafeString*>(
            kFormatFixedString, name.ptr(), botw::guest_to_host<const char>(0x10333180u), i);
        botw::abi::call<void>(kAddObj, this, elem, fmt_str);
    }
#else
    (void)count;
    (void)heap;
#endif
}

BOTW_EXPORT(0x038d5910, &EdgeRigidBodyParam::construct);
BOTW_EXPORT(0x038d5c2c, &EdgeRigidBodySetParam::parse);

} // namespace ksys::phys
