// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpToAnchor.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

WarpToAnchor* WarpToAnchor::construct(WarpToAnchor* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<WarpToAnchor*>(detail::allocObject(0x5cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100ba010u);
    void* params_ptr = detail::addOffset(self, 0x10);
    if (!params_ptr)
        params_ptr = detail::allocObject(0x10u);
    if (params_ptr) {
        detail::writeField<u32>(params_ptr, 0x0c, 0u);
        detail::writeField<u32>(params_ptr, 0x00, 0u);
        detail::writeField<u32>(params_ptr, 0x08, 0u);
        detail::writeField<u32>(params_ptr, 0x04, 0u);
    }
    for (s32 i = 0; i < 12; ++i) {
        detail::writeField<u32>(self, 0x20 + i * 4,
                                detail::readGlobal<u32>(0x10549864u + static_cast<u32>(i) * 4u));
    }
    detail::writeField<u32>(self, 0x50, detail::readGlobal<u32>(0x10549e00u));
    detail::writeField<u32>(self, 0x54, detail::readGlobal<u32>(0x10549e04u));
    detail::writeField<u32>(self, 0x58, detail::readGlobal<u32>(0x10549e08u));
    return self;
}

void WarpToAnchor::loadParams_() {
    getDynamicParam(&mDirectionY_d, "DirectionY");
    getDynamicParam(&mDestinationY_d, "DestinationY");
    getDynamicParam(&mDestinationZ_d, "DestinationZ");
    getDynamicParam(&mDestinationX_d, "DestinationX");
}

bool WarpToAnchor::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aef4u, 0x1048aef8u, 0x100b9f84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b9f74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b9f64u>>(type);
}

BOTW_EXPORT(0x02456538, &WarpToAnchor::construct);
BOTW_EXPORT(0x0245661c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02456790, &WarpToAnchor::loadParams_);
BOTW_EXPORT(0x02456f50, &WarpToAnchor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
