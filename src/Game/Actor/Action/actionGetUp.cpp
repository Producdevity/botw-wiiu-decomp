// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetUp.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool GetUp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489094u, 0x10489090u, 0x10062b54u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048908cu, 0x10489088u, 0x10062b44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10062b34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10062b24u>>(type);
}

bool GetUp::init_(sead::Heap* heap) { return botw::abi::tail_call<bool>(0x02254d80u, this, heap); }
void GetUp::calc_() { botw::abi::tail_call<void>(0x02255324u, this); }
void GetUp::leave_() { botw::abi::tail_call<void>(0x02255df4u, this); }

void GetUp::loadParams_() {
    botw::abi::call<void>(0x02255ebcu, this);
    getStaticParam(&mRotRatio_s, "RotRatio");
}

void GetUp::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02255064u, this);
    detail::writeField<f32>(this, 0xf4, 0.0f);
    detail::writeField<f32>(this, 0xf8, 0.0f);
}

bool GetUp::isFinished() const { return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u); }

BOTW_EXPORT(0x022544d0, &GetUp::enter_);
BOTW_EXPORT(0x022549ec, &GetUp::isFinished);
BOTW_EXPORT(0x02254514, &GetUp::loadParams_);
BOTW_EXPORT(0x022544cc, &GetUp::init_);
BOTW_EXPORT(0x0225450c, &GetUp::calc_);
BOTW_EXPORT(0x02254510, &GetUp::leave_);
BOTW_EXPORT(0x02254478, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02254c50u>);
BOTW_EXPORT(0x022549f8, &GetUp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
