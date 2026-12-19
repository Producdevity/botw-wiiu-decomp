// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalPartNormal.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

StalPartNormal* StalPartNormal::construct(StalPartNormal* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<StalPartNormal*>(kOperatorNew, 0xa0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1015edc4u);

    auto* base = reinterpret_cast<u8*>(self);
    for (u32 off = 0x20u; off <= 0x2cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    botw::abi::call<void>(0x0378dca0u, base + 0x30u);

    botw::abi::call<void>(0x0378dca0u, base + 0x3cu);
    fieldAt<be<u32>>(self, 0x48u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x4cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x50u) = 0u;
    fieldAt<be<u32>>(self, 0x54u) = 0u;
    fieldAt<u8>(self, 0x58u) = 0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x101acf38u;
    botw::abi::call<void>(0x0378dca0u, base + 0x60u);
    fieldAt<be<u32>>(self, 0x6cu) = 0u;

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x70u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x74u) = 0x0800001fu;
    fieldAt<u8>(self, 0x78u) = 0u;
    fieldAt<be<u32>>(self, 0x7cu) = 0x1015ec24u;
    botw::abi::call<void>(0x0378dca0u, base + 0x80u);
    fieldAt<be<u32>>(self, 0x8cu) = 0u;

    const u32 f_val = static_cast<u32>(botw::global_at<be<u32>, 0x1015ec6cu>());
    fieldAt<be<u32>>(self, 0x90u) = f_val;
    fieldAt<be<u32>>(self, 0x94u) = f_val;
    fieldAt<be<u32>>(self, 0x98u) = f_val;
    fieldAt<u8>(self, 0x9cu) = 1u;
    fieldAt<u8>(self, 0x9du) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool StalPartNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc84u, 0x1048dc88u, 0x1015ebccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015ebbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015ebacu>>(type);
}

bool StalPartNormal::init_(sead::Heap* heap) { return true; }

void StalPartNormal::loadParams_() {
    getStaticParam(&mTerritoryArea_s, "TerritoryArea");
    getStaticParam(&mCatchArea_s, "CatchArea");
    getStaticParam(&mWaitTimer_s, "WaitTimer");
    getStaticParam(&mTgtOffset_s, "TgtOffset");
}

BOTW_EXPORT(0x028fc854, &StalPartNormal::construct);
BOTW_EXPORT(0x028fe9f0, &StalPartNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028fcb88, &StalPartNormal::init_);
BOTW_EXPORT(0x028fe2ac, &StalPartNormal::loadParams_);

} // namespace uking::ai
