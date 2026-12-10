// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWindmill_WingWithAutoAnime.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Windmill_WingWithAutoAnime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b030u, 0x1048b034u, 0x100bd8e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b02cu, 0x1048b028u, 0x100bd8d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bd8c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bd8b4u>>(type);
}

bool Windmill_WingWithAutoAnime::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0246992cu, this, heap);
}
void Windmill_WingWithAutoAnime::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02469934u, this, params);
}
void Windmill_WingWithAutoAnime::calc_() { botw::abi::tail_call<void>(0x02469a00u, this); }
void Windmill_WingWithAutoAnime::leave_() { botw::abi::tail_call<void>(0x02469a68u, this); }
void Windmill_WingWithAutoAnime::loadParams_() { botw::abi::tail_call<void>(0x02469a6cu, this); }

BOTW_EXPORT(0x0246a600, &Windmill_WingWithAutoAnime::init_);
BOTW_EXPORT(0x0246a604, &Windmill_WingWithAutoAnime::enter_);
BOTW_EXPORT(0x0246a608, &Windmill_WingWithAutoAnime::calc_);
BOTW_EXPORT(0x0246a60c, &Windmill_WingWithAutoAnime::leave_);
BOTW_EXPORT(0x0246a610, &Windmill_WingWithAutoAnime::loadParams_);
BOTW_EXPORT(0x0246a5ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024698d8u>);
BOTW_EXPORT(0x0246a820, &Windmill_WingWithAutoAnime::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0246a548,
            &constructActionWithPad<Windmill_WingWithAutoAnime, 0x100bd904u, 0x0246982cu, 0x24u>);

} // namespace uking::action
