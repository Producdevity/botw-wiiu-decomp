// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDamage.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PlayerDamage::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048feb0u, 0x10490f2cu, 0x101cb7b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cb7a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cb798u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cb788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cb778u>>(type);
}

void PlayerDamage::loadParams_() {
    getStaticParam(&mBaseInitSpeedNSword_s, "BaseInitSpeedNSword");
    getStaticParam(&mBaseInitSpeedLSword_s, "BaseInitSpeedLSword");
    getStaticParam(&mBaseInitSpeedSpear_s, "BaseInitSpeedSpear");
    getStaticParam(&mBaseInitSpeedOther_s, "BaseInitSpeedOther");
    getStaticParam(&mAddSpeedNSword_s, "AddSpeedNSword");
    getStaticParam(&mAddSpeedLSword_s, "AddSpeedLSword");
    getStaticParam(&mAddSpeedSpear_s, "AddSpeedSpear");
    getStaticParam(&mAddSpeedOther_s, "AddSpeedOther");
    getStaticParam(&mMaxSpeedNSword_s, "MaxSpeedNSword");
    getStaticParam(&mMaxSpeedLSword_s, "MaxSpeedLSword");
    getStaticParam(&mMaxSpeedSpear_s, "MaxSpeedSpear");
    getStaticParam(&mMaxSpeedOther_s, "MaxSpeedOther");
    getStaticParam(&mDecSpeedNSword_s, "DecSpeedNSword");
    getStaticParam(&mDecSpeedLSword_s, "DecSpeedLSword");
    getStaticParam(&mDecSpeedSpear_s, "DecSpeedSpear");
    getStaticParam(&mDecSpeedOther_s, "DecSpeedOther");
}

void PlayerDamage::leave_() {
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
}

bool PlayerDamage::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c77420, &PlayerDamage::leave_);
BOTW_EXPORT(0x02c78248, &PlayerDamage::isChangeable);
BOTW_EXPORT(0x02c77438, &PlayerDamage::loadParams_);
BOTW_EXPORT(0x02c780b4, &PlayerDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c781f4, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
