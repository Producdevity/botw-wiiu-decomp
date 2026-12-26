// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonBeastASPlayFromActiveWp.h"
#include "Game/Actor/actorHelpers.h"

#include <algorithm>

namespace uking::action {

namespace {

void copyString(sead::BufferedSafeString& to, const sead::SafeString& from) {
    constexpr u32 kMemMove = 0x0200bfccu;
    auto* buffer = const_cast<char*>(to.cstr());
    from.callAssureTermination();
    const char* text = from.cstr();
    if (buffer == text)
        return;
    const s32 length = std::min(from.calcLength(), to.mBufferSize - 1);
    botw::abi::call<void>(kMemMove, buffer, text, length, 0);
    detail::writeField<char>(buffer, length, '\0');
}

} // namespace

bool GanonBeastASPlayFromActiveWp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f64u, 0x10488f68u, 0x1005f014u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048888cu, 0x10488890u, 0x1005f004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005eff4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005efe4u>>(type);
}

bool GanonBeastASPlayFromActiveWp::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021eae40u, this, heap);
}
void GanonBeastASPlayFromActiveWp::calc_() { botw::abi::tail_call<void>(0x021eaf7cu, this); }
void GanonBeastASPlayFromActiveWp::leave_() { botw::abi::tail_call<void>(0x021eb0e4u, this); }

void GanonBeastASPlayFromActiveWp::loadParams_() {
    botw::abi::call<void>(0x021eb0e8u, this);
    getStaticParam(&mASName_s, "ASName");
    getAITreeVariable(&mWeakPointActiveFlag_a, "WeakPointActiveFlag");
}

void GanonBeastASPlayFromActiveWp::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr actor::RuntimeType kWeakPointFlagType{0x10488b20u, 0x10488b24u, 0x1005f08cu};
    constexpr u32 kFormat = 0x030b0e10u;
    constexpr u32 kFormatText = 0x1005f0acu;
    const char* weak_point = nullptr;
    if (auto* flag = actor::dynamicCast<void, kWeakPointFlagType, 0x00>(
            detail::ptrOf(*static_cast<gptr<void>*>(detail::ptrOf(mWeakPointActiveFlag_a))))) {
        weak_point = botw::abi::call<const char*>(0x02b2bab4u, detail::fieldPtr(flag, 4));
    }
    if (weak_point != nullptr) {
        mASName_s.callAssureTermination();
        botw::abi::call<void>(kFormat, &mFullASName, detail::globalPtr<const char>(kFormatText),
                              mASName_s.cstr(), weak_point);
    } else {
        copyString(mFullASName, mASName_s);
    }
    botw::abi::call<void>(0x021eae48u, this, params);
}

BOTW_EXPORT(0x0223d2c4, &GanonBeastASPlayFromActiveWp::loadParams_);
BOTW_EXPORT(0x0223d12c, &GanonBeastASPlayFromActiveWp::init_);
BOTW_EXPORT(0x0223d2bc, &GanonBeastASPlayFromActiveWp::calc_);
BOTW_EXPORT(0x0223d2c0, &GanonBeastASPlayFromActiveWp::leave_);
BOTW_EXPORT(0x0223d0d8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021eadecu>);
BOTW_EXPORT(0x0223d414, &GanonBeastASPlayFromActiveWp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0223d130, &GanonBeastASPlayFromActiveWp::enter_);

} // namespace uking::action
