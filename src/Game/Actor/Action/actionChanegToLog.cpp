// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChanegToLog.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ChanegToLog::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b78u, 0x10487b7cu, 0x10029948u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10029938u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10029928u>>(type);
}

void ChanegToLog::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x03394870u, detail::ptrOf(mActor), 0x23f59a2u);
    if (res_1 != 0) {
        mFlags.set(Flag_Changeable);
        detail::setFinished(this);
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x4fc);
        if (val_3 != 0) {
            return;
        }
        botw::abi::call<void>(0x031abb78u, detail::ptrOf(mActor), detail::globalPtr(0x10029958u));
        return;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x03394870u, detail::ptrOf(mActor), 0x170cf1e2u);
        if (res_4 == 0) {
            mFlags.set(Flag_Changeable);
            detail::setFinished(this);
            u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0x4fc);
            if (val_6 != 0) {
                return;
            }
            botw::abi::call<void>(0x031abb78u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x10029958u));
            return;
        } else {
            botw::abi::call<void>(0x02957184u, detail::ptrOf(mActor), 0x1u, 0x0u);
            mFlags.set(Flag_Changeable);
            detail::setFinished(this);
            u32 val_8 = detail::readField<u32>(detail::ptrOf(mActor), 0x4fc);
            if (val_8 != 0) {
                return;
            }
            botw::abi::call<void>(0x031abb78u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x10029958u));
            return;
        }
    }
}

BOTW_EXPORT(0x021354ac, &ChanegToLog::enter_);
BOTW_EXPORT(0x021353ec, &constructAction<ChanegToLog, 0x10029968u>);
BOTW_EXPORT(0x02135450, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02135650, &ChanegToLog::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
