#include "Game/Actor/AI/aiSiteBossSwordWeapon.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool SiteBossSwordWeapon::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0327a894u, this, heap);
}

void SiteBossSwordWeapon::leave_() { botw::abi::call<void>(0x0327d844u, this); }

void SiteBossSwordWeapon::loadParams_() { botw::abi::call<void>(0x0327d848u, this); }

bool SiteBossSwordWeapon::handleMessage_(const ksys::Message* message) {
    if (message != nullptr) {
        if (msgType(*message) == 0x08000059u) {
            mFlagB0 = 1u;
            return true;
        }
        if (msgType(*message) == 0x0800005au) {
            mFlagB0 = 0u;
            return true;
        }
    }
    return botw::abi::call<bool>(0x0327db68u, this, message);
}

BOTW_EXPORT(0x028e5420, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0253ddd4u>);
BOTW_EXPORT(0x028e5474, &SiteBossSwordWeapon::init_);
BOTW_EXPORT(0x028e54b0, &SiteBossSwordWeapon::leave_);
BOTW_EXPORT(0x028e54b8, &SiteBossSwordWeapon::handleMessage_);
BOTW_EXPORT(0x028e5618, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028e5654, &aiPostLeave);

BOTW_EXPORT(0x028e54b4, &SiteBossSwordWeapon::loadParams_);

} // namespace uking::ai
