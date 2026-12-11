// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCreateObjectsOfOwnedHorse.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

u8 firstChar(const sead::SafeString& str) {
    return *reinterpret_cast<const u8*>(
        detail::ptrOf(*reinterpret_cast<const gptr<const char>*>(&str)));
}

u32 readSpawnInfo() {
    auto* info =
        detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x10463f6cu)));
    return *reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(info) + 0x10);
}

} // namespace

void CreateObjectsOfOwnedHorse::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* mgr = detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046d780u)));
    if (!mgr || botw::abi::call<u32>(0x0378da88u, reinterpret_cast<u8*>(mgr) + 0x10) == 0) {
        detail::setFailed(this);
        return;
    }
    const u8 emptyChar = *reinterpret_cast<const u8*>(detail::globalPtr(0x10263a00u));
    const bool hasMane = firstChar(mHorseManeActorName_d) != emptyChar;
    if (hasMane)
        botw::abi::call<void>(0x0331671cu, mgr, &mHorseManeActorName_d, readSpawnInfo());
    const bool hasReins = firstChar(mHorseReinsActorName_d) != emptyChar;
    if (hasReins)
        botw::abi::call<void>(0x03316b30u, mgr, &mHorseReinsActorName_d, readSpawnInfo());
    if (firstChar(mHorseSaddleActorName_d) != emptyChar) {
        botw::abi::call<void>(0x03316dc4u, mgr, &mHorseSaddleActorName_d, readSpawnInfo());
        return;
    }
    if (!hasMane && !hasReins)
        detail::setFailed(this);
}

void CreateObjectsOfOwnedHorse::loadParams_() {
    getDynamicParam(&mHorseReinsActorName_d, "HorseReinsActorName");
    getDynamicParam(&mHorseSaddleActorName_d, "HorseSaddleActorName");
    getDynamicParam(&mHorseManeActorName_d, "HorseManeActorName");
}

bool CreateObjectsOfOwnedHorse::init_(sead::Heap* heap) { return true; }

bool CreateObjectsOfOwnedHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d68u, 0x10487d6cu, 0x1002e1f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002e1e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002e1d8u>>(type);
}

BOTW_EXPORT(0x0214d89c, &CreateObjectsOfOwnedHorse::enter_);
BOTW_EXPORT(0x0214dbcc, &CreateObjectsOfOwnedHorse::loadParams_);

BOTW_EXPORT(0x0214d840, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0214d894, &CreateObjectsOfOwnedHorse::init_);
BOTW_EXPORT(0x0214e238, &CreateObjectsOfOwnedHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
