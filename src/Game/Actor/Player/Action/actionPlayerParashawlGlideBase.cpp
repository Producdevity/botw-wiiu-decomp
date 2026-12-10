// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerParashawlGlideBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerParashawlGlideBase::loadParams_() {
    getStaticParam(&mGlideSpeedMax_s, "GlideSpeedMax");
    getStaticParam(&mLv2GlideSpeedMax_s, "Lv2GlideSpeedMax");
    getStaticParam(&mGlideBodyFrontX_s, "GlideBodyFrontX");
    getStaticParam(&mGlideBodyBackX_s, "GlideBodyBackX");
    getStaticParam(&mGlideBodySideZ_s, "GlideBodySideZ");
    getStaticParam(&mGlideRotMax_s, "GlideRotMax");
    getStaticParam(&mGlideRotMin_s, "GlideRotMin");
    getStaticParam(&mGlideRotRate_s, "GlideRotRate");
    getStaticParam(&mWindScale_s, "WindScale");
    getStaticParam(&mOverSpeedDec_s, "OverSpeedDec");
    getStaticParam(&mGlideRotSpeed_s, "GlideRotSpeed");
    getStaticParam(&mGlideNoSideAngle_s, "GlideNoSideAngle");
}

bool PlayerParashawlGlideBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff70u, 0x10491010u, 0x101d5038u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d5028u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d5018u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d5008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d4ff8u>>(type);
}

bool PlayerParashawlGlideBase::isChangeable() const { return true; }

bool PlayerParashawlGlideBase::isFinished() const {
    return botw::abi::tail_call<bool>(0x02d82148u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02cb7aa4, &PlayerParashawlGlideBase::isFinished);
BOTW_EXPORT(0x02cb8a48, &PlayerParashawlGlideBase::loadParams_);

BOTW_EXPORT(0x02cb8eb4, &PlayerParashawlGlideBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cb8ff4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cb9048, &PlayerParashawlGlideBase::isChangeable);

} // namespace uking::action
