// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCapturedActKnockBack.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool CapturedActKnockBack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b58u, 0x10487b5cu, 0x10029268u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487528u, 0x1048752cu, 0x10029258u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x10029248u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10029238u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10029228u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10029218u>>(type);
}

void CapturedActKnockBack::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022c539cu, this, params);
}
void CapturedActKnockBack::calc_() { botw::abi::tail_call<void>(0x022c53a0u, this); }
void CapturedActKnockBack::loadParams_() { botw::abi::tail_call<void>(0x022c4d7cu, this); }

BOTW_EXPORT(0x0213261c, &CapturedActKnockBack::enter_);
BOTW_EXPORT(0x02132620, &CapturedActKnockBack::calc_);
BOTW_EXPORT(0x02132628, &CapturedActKnockBack::loadParams_);
BOTW_EXPORT(0x02132720, &CapturedActKnockBack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02132554,
            &constructActionWithPad<CapturedActKnockBack, 0x10029280u, 0x022c5338u, 0x4cu>);

} // namespace uking::action
