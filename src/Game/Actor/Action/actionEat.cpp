// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEat.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void Eat::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mIsHeal_s, "IsHeal");
}

bool Eat::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104880f8u, 0x104880fcu, 0x100370b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100370a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10037098u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10037088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10037078u>>(type);
}

void Eat::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023fe95cu, this);
    detail::vcallAt<void>(this, 0xc, 0x104);
}

void Eat::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
    auto* gval_2 = detail::readGlobalPtr(0x10485cd8u);
    if (gval_2 != nullptr) {
        if (res_1 == 0) {
            botw::abi::call<void>(0x023fec98u, this, detail::globalPtr(0x10485cdcu));
            return;
        }
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xe8, 0xc,
                                         detail::globalPtr(0x10485cdcu));
        if (res_3 == 0) {
            botw::abi::call<void>(0x023fec98u, this);
            return;
        }
        if (res_1 == 0) {
            botw::abi::call<void>(0x023fec98u, this);
            return;
        }
        botw::abi::call<void>(0x0378a374u, res_1, 0u);
        botw::abi::call<void>(0x023fec98u, this);
        return;
    } else {
        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x100370c8u));
        if (res_1 == 0) {
            botw::abi::call<void>(0x023fec98u, this, detail::globalPtr(0x10485cdcu));
            return;
        }
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xe8, 0xc,
                                         detail::globalPtr(0x10485cdcu));
        if (res_4 == 0) {
            botw::abi::call<void>(0x023fec98u, this);
            return;
        }
        if (res_1 == 0) {
            botw::abi::call<void>(0x023fec98u, this);
            return;
        }
        botw::abi::call<void>(0x0378a374u, res_1, 0u);
        botw::abi::call<void>(0x023fec98u, this);
        return;
    }
}

BOTW_EXPORT(0x0217c024, &Eat::enter_);
BOTW_EXPORT(0x0217c1d0, &Eat::leave_);
BOTW_EXPORT(0x0217c274, &Eat::loadParams_);

BOTW_EXPORT(0x0217bfd0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0217c3d0, &Eat::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0217bf64, &constructActionWithPad<Eat, 0x100370f0u, 0x023fe8ecu, 0x8u>);

} // namespace uking::action
