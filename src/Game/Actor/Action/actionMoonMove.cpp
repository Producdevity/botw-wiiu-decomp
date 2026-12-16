// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoonMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct MoonEffectNode {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mGen{};
    gptr<void> mEmitter{};
    gptr<const be<u32>> mIndexPtr{};
};
BOTW_CHECK_OFFSET(MoonEffectNode, mGen, 0x0c);
BOTW_CHECK_OFFSET(MoonEffectNode, mEmitter, 0x10);
BOTW_CHECK_OFFSET(MoonEffectNode, mIndexPtr, 0x14);

} // namespace

void MoonMove::leave_() {
    if (auto* eff = reinterpret_cast<MoonEffectNode*>(detail::ptrOf(mEffectHandle1));
        eff != nullptr && static_cast<u32>(eff->mGen) == static_cast<u32>(mEffectGen1)) {
        void* emitter = detail::ptrOf(eff->mEmitter);
        const void* fmt = detail::globalPtr(0x1007c980u);
        botw::abi::call<void>(0x03b9f470u, emitter, fmt,
                              static_cast<u32>(*detail::ptrOf(eff->mIndexPtr)));
        auto* eff2 = reinterpret_cast<MoonEffectNode*>(detail::ptrOf(mEffectHandle1));
        botw::abi::call<void>(0x03ba12a8u, emitter, eff2, fmt,
                              static_cast<u32>(*detail::ptrOf(eff2->mIndexPtr)));
        botw::abi::call<void>(0x03b95524u, detail::ptrOf(mEffectHandle1));
    }

    if (auto* eff = reinterpret_cast<MoonEffectNode*>(detail::ptrOf(mEffectHandle2));
        eff != nullptr && static_cast<u32>(eff->mGen) == static_cast<u32>(mEffectGen2)) {
        void* emitter = detail::ptrOf(eff->mEmitter);
        const void* fmt = detail::globalPtr(0x1007c998u);
        botw::abi::call<void>(0x03b9f470u, emitter, fmt,
                              static_cast<u32>(*detail::ptrOf(eff->mIndexPtr)));
        auto* eff2 = reinterpret_cast<MoonEffectNode*>(detail::ptrOf(mEffectHandle2));
        botw::abi::call<void>(0x03ba12a8u, emitter, eff2, fmt,
                              static_cast<u32>(*detail::ptrOf(eff2->mIndexPtr)));
        botw::abi::call<void>(0x03b95ad8u, detail::ptrOf(mEffectHandle2), -1);
    }
}

bool MoonMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ad4u, 0x10489ad8u, 0x1007c970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007c960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007c950u>>(type);
}

BOTW_EXPORT(0x022f7fa8, &MoonMove::leave_);
BOTW_EXPORT(0x022f781c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022f819c, &MoonMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
