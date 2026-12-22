#include "Game/Actor/AI/aiEnemyDemoSumonRecgTgt.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

EnemyDemoSumonRecgTgt* EnemyDemoSumonRecgTgt::construct(EnemyDemoSumonRecgTgt* self,
                                                        const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<EnemyDemoSumonRecgTgt*>(kOperatorNew, 0xf8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025defb0u, self, arg);
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x100e9ec4u);
    fieldAt<be<u32>>(self, 0xc0u) = 0u;
    fieldAt<be<u32>>(self, 0xc4u) = 0u;
    fieldAt<be<u32>>(self, 0xc8u) = 0x10263a00u;
    fieldAt<be<u32>>(self, 0xccu) = 0x10263910u;
    fieldAt<be<u32>>(self, 0xd0u) = 0x10263a00u;
    fieldAt<be<u32>>(self, 0xd4u) = 0x10263910u;

    const u32 actor = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0xd8u) = actor + 0x3d4u;
    fieldAt<be<u32>>(self, 0xdcu) = 0x08000044u;
    fieldAt<u8>(self, 0xe0u) = 0u;
    fieldAt<be<u32>>(self, 0xe4u) = 0x100e9c34u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xe8u);
    fieldAt<be<u32>>(self, 0xf4u) = 0u;
#else
    (void)arg;
#endif
    return self;
}

bool EnemyDemoSumonRecgTgt::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025df300u, this, heap);
}

void EnemyDemoSumonRecgTgt::leave_() { botw::abi::call<void>(0x025e0accu, this); }

bool EnemyDemoSumonRecgTgt::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyDemoSumonRecgTgt::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc90u, 0x1048bc94u, 0x100e9c4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bc88u, 0x1048bc8cu, 0x100e9bfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e9becu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e9bdcu>>(type);
}

BOTW_EXPORT(0x025a28c0, &EnemyDemoSumonRecgTgt::construct);
BOTW_EXPORT(0x025a2aa0, &EnemyDemoSumonRecgTgt::init_);
BOTW_EXPORT(0x025a2bbc, &EnemyDemoSumonRecgTgt::leave_);
BOTW_EXPORT(0x025a3854, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025a3890, &aiPostLeave);
BOTW_EXPORT(0x025a38e4, &EnemyDemoSumonRecgTgt::isChangeable);
BOTW_EXPORT(0x025a3920, &EnemyDemoSumonRecgTgt::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
