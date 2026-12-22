// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonThrowMultiIce.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

GanonThrowMultiIce* GanonThrowMultiIce::construct(GanonThrowMultiIce* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<GanonThrowMultiIce*>(detail::allocObject(0xd8u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02246f5cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10060914u);

    detail::writeField<u32>(self, 0x88, 0u);
    for (s32 off = 0x8c; off < 0xcc; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    detail::writeField<u32>(self, 0xd0, 0u);
    detail::writeField<u32>(self, 0xcc, 0u);
    detail::writeField<u8>(self, 0xd4, 0u);
    return self;
}

bool GanonThrowMultiIce::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488fccu, 0x10488fd0u, 0x10060864u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488fc0u, 0x10488fc4u, 0x10060854u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10060844u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10060834u>>(type);
}

bool GanonThrowMultiIce::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022471a8u, this, heap);
}
void GanonThrowMultiIce::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02247508u, this, params);
    mIcePhase = 1;
    mIceCount = 0;
    mIsThrowing = true;
}
void GanonThrowMultiIce::leave_() { botw::abi::tail_call<void>(0x0224781cu, this); }

void GanonThrowMultiIce::loadParams_() {
    botw::abi::call<void>(0x02247820u, this);
    getStaticParam(&mThrowNumAtSameTiming_s, "ThrowNumAtSameTiming");
    getDynamicParam(&mThrowPartsName1_d, "ThrowPartsName1");
    getDynamicParam(&mThrowPartsName2_d, "ThrowPartsName2");
    getDynamicParam(&mThrowPartsName3_d, "ThrowPartsName3");
    getDynamicParam(&mThrowPartsName4_d, "ThrowPartsName4");
    getDynamicParam(&mThrowPartsName5_d, "ThrowPartsName5");
    getDynamicParam(&mThrowPartsName6_d, "ThrowPartsName6");
    getDynamicParam(&mThrowPartsName7_d, "ThrowPartsName7");
    getDynamicParam(&mThrowPartsName8_d, "ThrowPartsName8");
}

BOTW_EXPORT(0x02248718, &GanonThrowMultiIce::construct);
BOTW_EXPORT(0x02248904, &GanonThrowMultiIce::init_);
BOTW_EXPORT(0x02248908, &GanonThrowMultiIce::enter_);
BOTW_EXPORT(0x02248a50, &GanonThrowMultiIce::leave_);
BOTW_EXPORT(0x02248a54, &GanonThrowMultiIce::loadParams_);
BOTW_EXPORT(0x022488b0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02247144u>);
BOTW_EXPORT(0x0224978c, &GanonThrowMultiIce::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
