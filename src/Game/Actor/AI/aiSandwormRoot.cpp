#include "Game/Actor/AI/aiSandwormRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

SandwormRoot* SandwormRoot::construct(SandwormRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<SandwormRoot*>(kOperatorNew, 0x1a0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025e6eb4u, self, arg);
    fieldAt<be<u32>>(self, 0x130u) = 0u;
    fieldAt<be<u32>>(self, 0x134u) = 0u;
    self->mVtable = gptr<const void>::from_raw(0x1014e2acu);

    fieldAt<be<u32>>(self, 0x158u) = 0x1014e0f0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x138u);
    fieldAt<be<u32>>(self, 0x144u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x148u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x14cu) = 0u;
    fieldAt<be<u32>>(self, 0x150u) = 0u;
    fieldAt<u8>(self, 0x154u) = 0u;
    fieldAt<be<u32>>(self, 0x158u) = 0x1014e1b8u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x15cu);
    fieldAt<be<u32>>(self, 0x168u) = 0u;

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const be<u32> val_e1ec = botw::global_at<be<u32>, 0x1014e1ecu>();
    fieldAt<be<u32>>(self, 0x16cu) = actor_raw;
    fieldAt<be<u32>>(self, 0x170u) = val_e1ec;
    fieldAt<be<u32>>(self, 0x174u) = val_e1ec;
    fieldAt<be<u32>>(self, 0x178u) = val_e1ec;

    for (u32 off = 0x17cu; off < 0x18cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0x18cu) = 0x1014e110u;
    fieldAt<be<u32>>(self, 0x18cu) = 0x1014e284u;
    fieldAt<be<u32>>(self, 0x190u) = botw::global_at<be<u32>, 0x1014e1f0u>();

    fieldAt<be<u32>>(self, 0x194u) = 0x101af4e8u;
    fieldAt<be<u32>>(self, 0x198u) = botw::global_at<be<u32>, 0x1014e1f4u>();
    fieldAt<be<u32>>(self, 0x19cu) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool SandwormRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d880u, 0x1048d884u, 0x1014e138u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x1014e0d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014e0c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014e0b0u>>(type);
}

BOTW_EXPORT(0x02888a28, &SandwormRoot::construct);
BOTW_EXPORT(0x0288a3cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0288a408, &aiPostLeave);
BOTW_EXPORT(0x0288a580, &SandwormRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
