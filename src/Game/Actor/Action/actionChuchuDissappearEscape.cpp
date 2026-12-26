// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChuchuDissappearEscape.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ChuchuDissappearEscape::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c98u, 0x10487c9cu, 0x1002c224u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c90u, 0x10487c94u, 0x1002c214u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1002c204u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1002c1f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1002c1e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002c1d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002c1c4u>>(type);
}

bool ChuchuDissappearEscape::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02161e98u, this, heap);
}
void ChuchuDissappearEscape::loadParams_() { botw::abi::tail_call<void>(0x02161ef8u, this); }

void ChuchuDissappearEscape::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02161ea0u, this);
    auto* gval_1 = detail::readGlobalPtr(0x10486b28u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486b24u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u8 val_3 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8, static_cast<u8>((val_3 | 1u)));
        botw::abi::call<void>(0x020338e0u, detail::ptrOf(mActor));
        u8 val_4 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8, static_cast<u8>((val_4 | 2u)));
        return;
    } else {
        detail::writeGlobal<u32>(0x10486b28u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486b24u, static_cast<u32>(0x1002c274u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_5 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486b24u));
        if (res_5 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u8 val_6 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8, static_cast<u8>((val_6 | 1u)));
        botw::abi::call<void>(0x020338e0u, detail::ptrOf(mActor));
        u8 val_7 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8, static_cast<u8>((val_7 | 2u)));
        return;
    }
}

void ChuchuDissappearEscape::calc_() {
    botw::abi::call<void>(0x02161ef0u, this);
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);
}

void ChuchuDissappearEscape::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10486b28u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x02161ef4u, this, detail::globalPtr(0x10486b24u));
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486b24u));
        if (res_2 == 0) {
            botw::abi::call<void>(0x02161ef4u, this);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x02161ef4u, this);
            return;
        }
        u8 val_3 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                               static_cast<u8>((val_3 & 0xfffffffeu)));
        botw::abi::call<void>(0x02033940u, detail::ptrOf(mActor));
        u8 val_4 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                               static_cast<u8>((val_4 & 0xfffffffdu)));
        botw::abi::call<void>(0x02161ef4u, this);
        return;
    } else {
        detail::writeGlobal<u32>(0x10486b28u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486b24u, static_cast<u32>(0x1002c274u));
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x02161ef4u, this, detail::globalPtr(0x10486b24u));
            return;
        }
        u32 res_5 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486b24u));
        if (res_5 == 0) {
            botw::abi::call<void>(0x02161ef4u, this);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x02161ef4u, this);
            return;
        }
        u8 val_6 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                               static_cast<u8>((val_6 & 0xfffffffeu)));
        botw::abi::call<void>(0x02033940u, detail::ptrOf(mActor));
        u8 val_7 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                               static_cast<u8>((val_7 & 0xfffffffdu)));
        botw::abi::call<void>(0x02161ef4u, this);
        return;
    }
}

BOTW_EXPORT(0x02144434, &ChuchuDissappearEscape::enter_);
BOTW_EXPORT(0x021444dc, &ChuchuDissappearEscape::calc_);
BOTW_EXPORT(0x0214452c, &ChuchuDissappearEscape::leave_);
BOTW_EXPORT(0x02144430, &ChuchuDissappearEscape::init_);
BOTW_EXPORT(0x021445e0, &ChuchuDissappearEscape::loadParams_);
BOTW_EXPORT(0x021443dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02161e44u>);
BOTW_EXPORT(0x02144894, &ChuchuDissappearEscape::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02144378,
            &constructActionWithPad<ChuchuDissappearEscape, 0x1002c298u, 0x02161de0u, 0x8u>);

} // namespace uking::action
