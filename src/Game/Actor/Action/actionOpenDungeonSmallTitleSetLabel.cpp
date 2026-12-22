// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenDungeonSmallTitleSetLabel.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

OpenDungeonSmallTitleSetLabel*
OpenDungeonSmallTitleSetLabel::construct(OpenDungeonSmallTitleSetLabel* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<OpenDungeonSmallTitleSetLabel*>(detail::allocObject(0x28u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1008b878u);
    for (s32 off = 0x10; off < 0x28; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    return self;
}

void OpenDungeonSmallTitleSetLabel::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0)
        return;
    if (detail::vcallAt<u32>(this, 0x0c, 0x24) != 0)
        return;
    auto* ui = detail::readGlobalPtr<void>(0x1047b054u);
    if (!ui) {
        detail::setFailed(this);
        return;
    }
    if (botw::abi::call<u32>(0x035fdbe8u, ui) != 0) {
        detail::setFinished(this);
    }
}

void OpenDungeonSmallTitleSetLabel::loadParams_() {
    getStaticParam(&mMstxt_s, "Mstxt");
    getDynamicParam(&mSubMstxt_d, "SubMstxt");
    getDynamicParam(&mLabelName_d, "LabelName");
}

bool OpenDungeonSmallTitleSetLabel::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fccu, 0x10489fd0u, 0x1008b7ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008b7bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008b7acu>>(type);
}

BOTW_EXPORT(0x023482c8, &OpenDungeonSmallTitleSetLabel::construct);
BOTW_EXPORT(0x023483c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0234863c, &OpenDungeonSmallTitleSetLabel::calc_);
BOTW_EXPORT(0x023486dc, &OpenDungeonSmallTitleSetLabel::loadParams_);
BOTW_EXPORT(0x02348fd0, &OpenDungeonSmallTitleSetLabel::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
