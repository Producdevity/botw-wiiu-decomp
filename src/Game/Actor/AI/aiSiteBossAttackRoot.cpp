// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossAttackRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void SiteBossAttackRoot::calc_() {
    void* proc = botw::abi::call<void*>(0x0378de50u, reinterpret_cast<u8*>(this) + 0x34, 0u, 0u);
    if (botw::global_at<be<u32>, 0x10485cd8u>() == 0u) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x10154948u;
    }
    if (!proc || virtualCall<u32>(proc, 0xe8u, 0u, botw::global_ptr_at<u8, 0x10485cdcu>()) == 0u) {
        botw::abi::call<void>(0x028aa60cu, this, static_cast<u32>(*rawPtr(mEquipWeapon_s)), 0u);
    }

    if (botw::abi::call<s32>(0x029511c0u, rawPtr(mActor), 0u) == -1) {
        botw::abi::call<void>(0x028aa898u, this, static_cast<u32>(*rawPtr(mEquipWeapon_s)));
    }

    const u32 equip_type = static_cast<u32>(*rawPtr(mEquipWeapon_s));
    if (equip_type == 0u) {
        botw::abi::call<void>(0x028aa474u, this);
    } else if (equip_type == 1u) {
        botw::abi::call<void>(0x028aaa4cu, this);
    } else if (equip_type < 3u) {
        botw::abi::call<void>(0x028aab8cu, this);
    } else if (equip_type == 3u) {
        botw::abi::call<void>(0x028aacccu, this);
    }
}

bool SiteBossAttackRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dab8u, 0x1048dabcu, 0x10154938u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10154928u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10154918u>>(type);
}

bool SiteBossAttackRoot::init_(sead::Heap* heap) { return true; }

void SiteBossAttackRoot::enter_(ksys::act::ai::InlineParamPack* params) {}

void SiteBossAttackRoot::leave_() {}

void SiteBossAttackRoot::loadParams_() { getStaticParam(&mEquipWeapon_s, "EquipWeapon"); }

BOTW_EXPORT(0x028ab474, &SiteBossAttackRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028aa468, &SiteBossAttackRoot::init_);
BOTW_EXPORT(0x028aa470, &SiteBossAttackRoot::enter_);
BOTW_EXPORT(0x028aae0c, &SiteBossAttackRoot::calc_);
BOTW_EXPORT(0x028aaf80, &SiteBossAttackRoot::leave_);
BOTW_EXPORT(0x028aaf84, &SiteBossAttackRoot::loadParams_);

} // namespace uking::ai
