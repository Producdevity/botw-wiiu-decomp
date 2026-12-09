// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSellPictureBookUIDemo.h"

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

BOTW_EXPORT(0x0239a030, &SellPictureBookUIDemo::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02399850, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023998a4, &SellPictureBookUIDemo::init_);
BOTW_EXPORT(0x02399a28, &SellPictureBookUIDemo::leave_);
BOTW_EXPORT(0x02399a2c, &SellPictureBookUIDemo::loadParams_);

} // namespace uking::action
