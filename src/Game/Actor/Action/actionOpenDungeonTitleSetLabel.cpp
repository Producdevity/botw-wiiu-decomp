// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenDungeonTitleSetLabel.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

OpenDungeonTitleSetLabel* OpenDungeonTitleSetLabel::construct(OpenDungeonTitleSetLabel* self,
                                                              const InitArg* arg) {
    if (!self) {
        self = static_cast<OpenDungeonTitleSetLabel*>(detail::allocObject(0x28u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1008bc04u);
    for (s32 off = 0x10; off <= 0x20; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    return self;
}

void OpenDungeonTitleSetLabel::loadParams_() {
    getStaticParam(&mMstxt_s, "Mstxt");
    getDynamicParam(&mSubMstxt_d, "SubMstxt");
    getDynamicParam(&mLabelName_d, "LabelName");
}

bool OpenDungeonTitleSetLabel::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fdcu, 0x10489fe0u, 0x1008bb58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008bb48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008bb38u>>(type);
}

void OpenDungeonTitleSetLabel::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    auto* gval_3 = detail::readGlobalPtr(0x1047b054u);
    if (gval_3 == nullptr) {
        detail::setFailed(this);
        return;
    }
    u32 res_4 = botw::abi::call<u32>(0x035fda60u, gval_3);
    if (res_4 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02349cec, &OpenDungeonTitleSetLabel::construct);
BOTW_EXPORT(0x0234a064, &OpenDungeonTitleSetLabel::calc_);
BOTW_EXPORT(0x02349de8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0234a104, &OpenDungeonTitleSetLabel::loadParams_);
BOTW_EXPORT(0x0234a9f8, &OpenDungeonTitleSetLabel::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
