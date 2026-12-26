// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwichDetectionAreaTag.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

SandwichDetectionAreaTag* SandwichDetectionAreaTag::construct(SandwichDetectionAreaTag* self,
                                                              const InitArg* arg) {
    if (!self) {
        self = static_cast<SandwichDetectionAreaTag*>(detail::allocObject(0x128u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0327ee50u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x10011b18u);
    detail::writeField<u32>(self, 0x18, 0x10011c48u);

    void* sub_1c = detail::addOffset(self, 0x1c);
    if (!sub_1c)
        sub_1c = detail::allocObject(0x08u);
    if (sub_1c) {
        detail::writeField<u32>(sub_1c, 0x04, 0u);
        detail::writeField<u32>(sub_1c, 0x00, 0u);
    }

    for (s32 off = 0x24; off < 0x124; off += 4)
        detail::writeField<u32>(self, off, 0xffffffffu);

    detail::writeField<u8>(self, 0x125, 0u);
    detail::writeField<u8>(self, 0x124, 0u);
    return self;
}

bool SandwichDetectionAreaTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048717cu, 0x10487180u, 0x10011af0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x10011ae0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10011ad0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10011ac0u>>(type);
}

void SandwichDetectionAreaTag::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0327eeccu, this, params);
}
void SandwichDetectionAreaTag::calc_() { botw::abi::tail_call<void>(0x0327eed4u, this); }

bool SandwichDetectionAreaTag::init_(sead::Heap* heap) {
    return initAreaActionParams<5>(mAreaParams, heap, {0x20, 0x21, 0x23, 0x29, 0x31});
}

BOTW_EXPORT(0x02090f90, &SandwichDetectionAreaTag::construct);
BOTW_EXPORT(0x02091180, &SandwichDetectionAreaTag::enter_);
BOTW_EXPORT(0x02091184, &SandwichDetectionAreaTag::calc_);
BOTW_EXPORT(0x02091270, &SandwichDetectionAreaTag::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02091044, &SandwichDetectionAreaTag::init_);

} // namespace uking::action
