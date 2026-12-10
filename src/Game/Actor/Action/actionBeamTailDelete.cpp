// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBeamTailDelete.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BeamTailDelete::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487988u, 0x1048798cu, 0x100249b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100249a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10024998u>>(type);
}

void BeamTailDelete::calc_() {
    auto* gval_1 = detail::readGlobalPtr(0x10486470u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            detail::setFinished(this);
            return;
        } else {
            u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10486474u));
            if (res_2 == 0) {
                detail::setFinished(this);
                return;
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    detail::setFinished(this);
                    return;
                } else {
                    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x85c);
                    if (val_3 == 0) {
                        detail::setFinished(this);
                        return;
                    } else {
                        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0xc);
                        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x860);
                        if (val_4 == val_5) {
                            return;
                        }
                        detail::setFinished(this);
                        return;
                    }
                }
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10486470u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486474u, static_cast<u32>(0x100249f8u));
        if (detail::ptrOf(mActor) == nullptr) {
            detail::setFinished(this);
            return;
        } else {
            u32 res_6 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10486474u));
            if (res_6 == 0) {
                detail::setFinished(this);
                return;
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    detail::setFinished(this);
                    return;
                } else {
                    u32 val_7 = detail::readField<u32>(detail::ptrOf(mActor), 0x85c);
                    if (val_7 == 0) {
                        detail::setFinished(this);
                        return;
                    } else {
                        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0xc);
                        u32 val_9 = detail::readField<u32>(detail::ptrOf(mActor), 0x860);
                        if (val_8 == val_9) {
                            return;
                        }
                        detail::setFinished(this);
                        return;
                    }
                }
            }
        }
    }
}

BOTW_EXPORT(0x02113448, &BeamTailDelete::calc_);
BOTW_EXPORT(0x02113304, &constructAction<BeamTailDelete, 0x10024a10u>);
BOTW_EXPORT(0x02113368, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021135e0, &BeamTailDelete::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
