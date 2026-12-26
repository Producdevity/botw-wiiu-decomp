// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetUpLinear.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool GetUpLinear::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048909cu, 0x10489098u, 0x10062f1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048908cu, 0x10489088u, 0x10062f0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10062efcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10062eecu>>(type);
}

bool GetUpLinear::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02254d80u, this, heap);
}
void GetUpLinear::calc_() { botw::abi::tail_call<void>(0x02255324u, this); }

void GetUpLinear::loadParams_() {
    botw::abi::call<void>(0x02255ebcu, this);
    getStaticParam(&mRotCenterPos_s, "RotCenterPos");
}

void GetUpLinear::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02255064u, this);
    detail::writeField<f32>(this, 0xf4, 0.0f);
}

bool GetUpLinear::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

BOTW_EXPORT(0x022565b0, &GetUpLinear::enter_);
BOTW_EXPORT(0x02256e04, &GetUpLinear::isFinished);
BOTW_EXPORT(0x022566f0, &GetUpLinear::loadParams_);
BOTW_EXPORT(0x022565ac, &GetUpLinear::init_);
BOTW_EXPORT(0x022565e8, &GetUpLinear::calc_);
BOTW_EXPORT(0x02256558, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02254c50u>);
BOTW_EXPORT(0x02256e1c, &GetUpLinear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
