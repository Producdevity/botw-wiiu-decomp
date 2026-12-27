// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRestLifeSelect.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool RestLifeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d7c0u, 0x1048d7c4u, 0x1014ac18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014ac08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014abf8u>>(type);
}

bool RestLifeSelect::init_(sead::Heap* heap) { return true; }

void RestLifeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const bool is_enter = detail::readBool(*detail::ptrOf(mIsEnter_s));
    if (!is_enter && detail::readBool(*detail::ptrOf(mIsTrgOnly_s)) &&
        botw::abi::call<u32>(0x0287314cu, this) != 0u) {
        botw::abi::call<void>(0x037b8284u, this, detail::globalPtr<const char>(0x1014ac44u),
                              params);
    } else {
        botw::abi::call<void>(0x028731c4u, this, params);
    }
    detail::writeField<u8>(this, 0x30, 0u);
    const auto* life_ptr = detail::vcallAt<const be<s32>*>(detail::ptrOf(mActor), 0xe8, 0x2bc);
    const s32 life = life_ptr != nullptr ? static_cast<s32>(*life_ptr) : 1;
    detail::writeField<s32>(this, 0x2c, life);
}

void RestLifeSelect::leave_() {}

void RestLifeSelect::loadParams_() {
    getStaticParam(&mLifeRatio_s, "LifeRatio");
    getStaticParam(&mIsTrgOnly_s, "IsTrgOnly");
    getStaticParam(&mIsEnter_s, "IsEnter");
}

BOTW_EXPORT(0x02873684, &RestLifeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02873034, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02873088, &RestLifeSelect::init_);
BOTW_EXPORT(0x02873288, &RestLifeSelect::enter_);
BOTW_EXPORT(0x02873518, &RestLifeSelect::leave_);
BOTW_EXPORT(0x0287351c, &RestLifeSelect::loadParams_);

} // namespace uking::ai
