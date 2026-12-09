// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWizzrobeSummon.h"

namespace uking::action {

void WizzrobeSummon::loadParams_() {
    botw::abi::call<void>(0x0243a438u, this); // base::loadParams_
    getStaticParam(&mSummonBufferSize_s, "SummonBufferSize");
    getStaticParam(&mWeaponIndex_s, "WeaponIndex");
    getStaticParam(&mSummonBufferKey_s, "SummonBufferKey");
    getAITreeVariable(&mSummonCount_a, "SummonCount");
}

bool WizzrobeSummon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b044u, 0x1048b040u, 0x100bdc28u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ad60u, 0x1048ad5cu, 0x100bdc18u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a98cu, 0x1048a988u, 0x100bdc08u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100bdbf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100bdbe8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100bdbd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100bdbc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bdbb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bdba8u>>(type);
}

void WizzrobeSummon::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02439d64u, this, params);
}
void WizzrobeSummon::calc_() { botw::abi::tail_call<void>(0x0243a148u, this); }
void WizzrobeSummon::leave_() { botw::abi::tail_call<void>(0x0243a434u, this); }

BOTW_EXPORT(0x0246b2d8, &WizzrobeSummon::enter_);
BOTW_EXPORT(0x0246b2dc, &WizzrobeSummon::calc_);
BOTW_EXPORT(0x0246b2e0, &WizzrobeSummon::leave_);
BOTW_EXPORT(0x0246b2e4, &WizzrobeSummon::loadParams_);

BOTW_EXPORT(0x0246bea0, &WizzrobeSummon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
