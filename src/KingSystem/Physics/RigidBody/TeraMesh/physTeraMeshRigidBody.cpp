// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys::phys {

class TeraMeshRigidBody {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kRigidBodyCtor = 0x0348f18cu;
    static constexpr u32 kInitTeraMesh = 0x0396b254u;

    static TeraMeshRigidBody* construct(TeraMeshRigidBody* self, void* instance_param,
                                        sead::Heap* heap);

    BOTW_PAD(0x00, 0x0c);
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
    gptr<const void> mVtable2;
#endif
    BOTW_PAD(0x14, 0x78);
};
BOTW_CHECK_SIZE(TeraMeshRigidBody, 0x8c);
BOTW_CHECK_OFFSET(TeraMeshRigidBody, mVtable, 0x0c);
BOTW_CHECK_OFFSET(TeraMeshRigidBody, mVtable2, 0x10);

TeraMeshRigidBody* TeraMeshRigidBody::construct(TeraMeshRigidBody* self, void* instance_param,
                                                sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<TeraMeshRigidBody*>(kOperatorNew, 0x8cu);
        if (!self)
            return nullptr;
    }
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x10346364u));
    botw::abi::call<void>(kRigidBodyCtor, self, 6u, 0u, instance_param, name.ptr(), heap, 1u);
    self->mVtable = gptr<const void>::from_raw(0x10346370u);
    self->mVtable2 = gptr<const void>::from_raw(0x103463e8u);
    botw::abi::call<void>(kInitTeraMesh, self, heap);
    return self;
#else
    (void)instance_param;
    (void)heap;
    return self;
#endif
}

BOTW_EXPORT(0x0396b384, &TeraMeshRigidBody::construct);

} // namespace ksys::phys
