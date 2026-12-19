// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiIceMakerBlock.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

IceMakerBlock* IceMakerBlock::construct(IceMakerBlock* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<IceMakerBlock*>(kOperatorNew, 0xf8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10112fb8u);

    for (u32 off = 0x20u; off <= 0x2cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x10112e08u;
    fieldAt<be<u32>>(self, 0x30u) = 0x10112f90u;
    fieldAt<be<u32>>(self, 0x34u) = 0u;
    fieldAt<be<u32>>(self, 0x38u) = 0u;
    fieldAt<be<u32>>(self, 0x3cu) = 0u;

    fieldAt<be<u32>>(self, 0x54u) = 0u;
    fieldAt<u8>(self, 0x58u) = 0u;
    fieldAt<u8>(self, 0x59u) = 1u;
    fieldAt<u8>(self, 0x5au) = 0u;
    fieldAt<u8>(self, 0x5bu) = 0u;
    fieldAt<u8>(self, 0x5cu) = 0u;

    botw::abi::call<void>(0x039886b4u, reinterpret_cast<u8*>(self) + 0x60u);
    botw::abi::call<void>(0x039886b4u, reinterpret_cast<u8*>(self) + 0x80u);

    const u32 v_a0 = static_cast<u32>(botw::global_at<be<u32>, 0x10112e70u>());
    const u32 v_a4 = static_cast<u32>(botw::global_at<be<u32>, 0x10112e74u>());
    fieldAt<be<u32>>(self, 0xa0u) = v_a0;
    fieldAt<be<u32>>(self, 0xa4u) = v_a4;
    fieldAt<be<u32>>(self, 0xa8u) = v_a0;

    const u32 v_ac = static_cast<u32>(botw::global_at<be<u32>, 0x10112e78u>());
    fieldAt<be<u32>>(self, 0xacu) = v_ac;
    fieldAt<be<u32>>(self, 0xb0u) = static_cast<u32>(botw::global_at<be<u32>, 0x10112e7cu>());
    fieldAt<be<u32>>(self, 0xb4u) = v_ac;
    fieldAt<be<u32>>(self, 0xb8u) = v_ac;
    fieldAt<be<u32>>(self, 0xbcu) = static_cast<u32>(botw::global_at<be<u32>, 0x10112e80u>());
    fieldAt<be<u32>>(self, 0xc0u) = v_ac;

    const u32 v_c4 = static_cast<u32>(botw::global_at<be<u32>, 0x10112e84u>());
    fieldAt<be<u32>>(self, 0xc4u) = v_c4;
    fieldAt<be<u32>>(self, 0xc8u) = v_c4;
    fieldAt<be<u32>>(self, 0xccu) = static_cast<u32>(botw::global_at<be<u32>, 0x10112e88u>());

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0xd0u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0xd4u) = 0x08000083u;
    fieldAt<u8>(self, 0xd8u) = 0u;
    fieldAt<be<u32>>(self, 0xdcu) = 0x10112dd8u;
    fieldAt<be<u32>>(self, 0xdcu) = 0x10112df0u;
    fieldAt<u8>(self, 0xe0u) = 1u;
    fieldAt<be<u32>>(self, 0xe4u) = 0xffffffffu;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xe8u);
    fieldAt<be<u32>>(self, 0xf4u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void IceMakerBlock::loadParams_() {
    getStaticParam(&mSubRigidStartOffset_s, "SubRigidStartOffset");
    getStaticParam(&mSubRigidEndOffset_s, "SubRigidEndOffset");
    getStaticParam(&mSubRigidExOffset_s, "SubRigidExOffset");
}

bool IceMakerBlock::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c6a8u, 0x1048c6a4u, 0x10112d50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10112d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10112d20u>>(type);
}

BOTW_EXPORT(0x026cc508, &IceMakerBlock::construct);
BOTW_EXPORT(0x026cf974, &IceMakerBlock::loadParams_);

BOTW_EXPORT(0x026cffc8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026d01d4, &IceMakerBlock::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
