// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpToPos.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

WarpToPos* WarpToPos::construct(WarpToPos* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<WarpToPos*>(detail::allocObject(0x54u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100ba4a8u);
    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeField<u32>(self, 0x14, 0u);
    for (s32 off = 0x18; off < 0x48; off += 4) {
        const u32 word = detail::readGlobal<u32>(0x10549860u + static_cast<u32>(off - 0x14));
        detail::writeField<u32>(self, off, word);
    }
    detail::writeField<u32>(self, 0x48, detail::readGlobal<u32>(0x10549e00u));
    detail::writeField<u32>(self, 0x4c, detail::readGlobal<u32>(0x10549e04u));
    detail::writeField<u32>(self, 0x50, detail::readGlobal<u32>(0x10549e08u));
    return self;
}

void WarpToPos::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetRot_d, "TargetRot");
}

bool WarpToPos::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af0cu, 0x1048af10u, 0x100ba474u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ba464u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ba454u>>(type);
}

BOTW_EXPORT(0x02458c90, &WarpToPos::construct);
BOTW_EXPORT(0x02458d54, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02458eb8, &WarpToPos::loadParams_);
BOTW_EXPORT(0x024593d4, &WarpToPos::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
