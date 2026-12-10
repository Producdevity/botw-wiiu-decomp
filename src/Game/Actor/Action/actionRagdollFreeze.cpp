// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRagdollFreeze.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool RagdollFreeze::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a1b4u, 0x1048a1b0u, 0x10090d80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b40u, 0x10487b44u, 0x10090d70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10090d50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10090d40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10090d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10090d20u>>(type);
}

bool RagdollFreeze::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02231b00u, this, heap);
}
void RagdollFreeze::leave_() { botw::abi::tail_call<void>(0x022321ecu, this); }

void RagdollFreeze::loadParams_() {
    botw::abi::call<void>(0x02232514u, this);
    getStaticParam(&mDownFrontCtrlOffset_s, "DownFrontCtrlOffset");
    getStaticParam(&mDownBackCtrlOffset_s, "DownBackCtrlOffset");
}

void RagdollFreeze::calc_() {
    botw::abi::call<void>(0x02232060u, this);
    auto* gval_1 = detail::readGlobalPtr(0x10486330u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            detail::setFinished(this);
            return;
        } else {
            u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10486334u));
            if (res_2 == 0) {
                detail::setFinished(this);
                return;
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    detail::setFinished(this);
                    return;
                } else {
                    u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x4bc, 3u);
                    if (res_3 != 0) {
                        return;
                    }
                    detail::setFinished(this);
                    return;
                }
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10486330u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486334u, static_cast<u32>(0x10090da0u));
        if (detail::ptrOf(mActor) == nullptr) {
            detail::setFinished(this);
            return;
        } else {
            u32 res_4 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10486334u));
            if (res_4 == 0) {
                detail::setFinished(this);
                return;
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    detail::setFinished(this);
                    return;
                } else {
                    u32 res_5 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x4bc, 3u);
                    if (res_5 != 0) {
                        return;
                    }
                    detail::setFinished(this);
                    return;
                }
            }
        }
    }
}

BOTW_EXPORT(0x0236a4b0, &RagdollFreeze::calc_);
BOTW_EXPORT(0x0236a568, &RagdollFreeze::loadParams_);
BOTW_EXPORT(0x0236a258, &RagdollFreeze::init_);
BOTW_EXPORT(0x0236a564, &RagdollFreeze::leave_);
BOTW_EXPORT(0x0236a204, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022319d8u>);
BOTW_EXPORT(0x0236a8cc, &RagdollFreeze::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0236a194, &constructActionWithPad<RagdollFreeze, 0x10090e18u, 0x02231908u, 0x30u>);

} // namespace uking::action
