// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonAscendingCreateManage.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

ForkGanonAscendingCreateManage*
ForkGanonAscendingCreateManage::construct(ForkGanonAscendingCreateManage* self,
                                          const InitArg* arg) {
    if (!self) {
        self = static_cast<ForkGanonAscendingCreateManage*>(detail::allocObject(0x80u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10052fa0u);

    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeField<u32>(self, 0x1c, 0u);
    detail::writeField<u32>(self, 0x20, 0u);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x24));
    detail::writeField<u32>(self, 0x30, 0xffffffffu);
    detail::writeField<u32>(self, 0x34, 0xffffffffu);
    detail::writeField<u32>(self, 0x38, 0u);
    detail::writeField<u32>(self, 0x3c, 0u);
    detail::writeField<u8>(self, 0x40, 0u);
    detail::writeGuestPtr(self, 0x44, 0x101ad670u);

    for (u32 i = 0; i < 12u; ++i) {
        detail::writeField<u32>(self, 0x48 + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }
    detail::writeField<u32>(self, 0x78, 0u);
    detail::writeField<u32>(self, 0x7c, 0u);
    return self;
}

bool ForkGanonAscendingCreateManage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488af0u, 0x10488af4u, 0x10052f6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10052f3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10052f2cu>>(type);
}

void ForkGanonAscendingCreateManage::enter_(ksys::act::ai::InlineParamPack* params) {}

void ForkGanonAscendingCreateManage::loadParams_() {
    getStaticParam(&mMaxNum_s, "MaxNum");
    getStaticParam(&mCreateGrudgeName_s, "CreateGrudgeName");
}

bool ForkGanonAscendingCreateManage::hasUpdateForPreDeleteCb() { return true; }

bool ForkGanonAscendingCreateManage::updateForPreDelete() {
    botw::abi::call<void>(0x02b85c0cu, detail::fieldPtr(this, 0x1c));
    return true;
}

bool ForkGanonAscendingCreateManage::init_(sead::Heap* heap) {
    detail::vcallAt<void>(&mCreateGrudgeName_s, 0x4, 0x1c, heap);
    u32 val_1 = detail::readField<u32>(this, 0x14);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mMaxNum_s), 0x0);
    botw::abi::call<void>(0x02b85948u, detail::fieldPtr(this, 0x1c), heap, val_1, val_2);
    return true;
}

void ForkGanonAscendingCreateManage::calc_() {
    botw::abi::tail_call<void>(0x02b864d8u, detail::fieldPtr(this, 0x1c));
}

void ForkGanonAscendingCreateManage::leave_() {
#if BOTW_GUEST_LAYOUT
    u32 it = mGrudges.mBuffer.raw();
    while (it != mGrudges.mBuffer.raw() + static_cast<u32>(static_cast<s32>(mGrudges.mSize)) *
                                              static_cast<u32>(sizeof(Grudge))) {
        botw::abi::call<void>(0x02b86014u, botw::guest_to_host<Grudge>(it));
        it += static_cast<u32>(sizeof(Grudge));
    }
#else
    for (s32 i = 0; i < mGrudges.size(); ++i)
        botw::abi::call<void>(0x02b86014u, &mGrudges[static_cast<u32>(i)]);
#endif
}

BOTW_EXPORT(0x022070d8, &ForkGanonAscendingCreateManage::construct);
BOTW_EXPORT(0x02207330, &ForkGanonAscendingCreateManage::init_);
BOTW_EXPORT(0x02207398, &ForkGanonAscendingCreateManage::calc_);
BOTW_EXPORT(0x022075e4, &ForkGanonAscendingCreateManage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02207394, &ForkGanonAscendingCreateManage::enter_);
BOTW_EXPORT(0x022073a0, &ForkGanonAscendingCreateManage::leave_);
BOTW_EXPORT(0x0220740c, &ForkGanonAscendingCreateManage::loadParams_);

BOTW_EXPORT(0x022076a0, &ForkGanonAscendingCreateManage::updateForPreDelete);
BOTW_EXPORT(0x022076c8, &ForkGanonAscendingCreateManage::hasUpdateForPreDeleteCb);

} // namespace uking::action
