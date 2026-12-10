// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSellPictureBookUIDemo.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SellPictureBookUIDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a414u, 0x1048a418u, 0x10098970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10098960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10098950u>>(type);
}

bool SellPictureBookUIDemo::init_(sead::Heap* heap) { return true; }

void SellPictureBookUIDemo::leave_() {}

void SellPictureBookUIDemo::loadParams_() {
    getDynamicParam(&mSellPicturePack_d, "SellPicturePack");
}

void SellPictureBookUIDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (detail::ptrOf(mSellPicturePack_d) == nullptr) {
        detail::writeField<u32>(this, 0x14, static_cast<u32>(0u));
        return;
    }
    botw::abi::call<void>(0x03080a14u, 0x21u);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mSellPicturePack_d), 0x0);
    botw::abi::call<void>(0x0307d8d4u, val_1);
    detail::writeField<u32>(this, 0x14, static_cast<u32>(0u));
}

BOTW_EXPORT(0x023998ac, &SellPictureBookUIDemo::enter_);
BOTW_EXPORT(0x0239a030, &SellPictureBookUIDemo::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02399850, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023998a4, &SellPictureBookUIDemo::init_);
BOTW_EXPORT(0x02399a28, &SellPictureBookUIDemo::leave_);
BOTW_EXPORT(0x02399a2c, &SellPictureBookUIDemo::loadParams_);

} // namespace uking::action
