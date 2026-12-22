// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerTurnAndLookToObjectNow.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct TurnProcLink {
    u8 mStorage[0x10]{};
};

} // namespace

PlayerTurnAndLookToObjectNow*
PlayerTurnAndLookToObjectNow::construct(PlayerTurnAndLookToObjectNow* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<PlayerTurnAndLookToObjectNow*>(detail::allocObject(0xd0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0235e100u, self, arg);
    self->mTurnReady = 0u;
    detail::writeGuestPtr(self, 0x0c, 0x1008f044u);

    void* str_obj = detail::fieldPtr(self, 0x84);
    detail::writeGuestPtr(str_obj, 0x00, detail::guestAddrOf(detail::fieldPtr(str_obj, 0x0c)));
    detail::writeField<s32>(str_obj, 0x08, 0x40);
    detail::writeGuestPtr(str_obj, 0x04, 0x10263950u);
    botw::abi::call<void>(0x030b0fbcu, str_obj);
    detail::writeGuestPtr(str_obj, 0x04, 0x1008ef4cu);

    botw::GuestLocal<sead::SafeString> default_str(sead::SafeString::fromGuestAddr(0x1008f004u));
    default_str->callAssureTermination();
    void* dst = detail::readPtr(str_obj, 0x00);
    const void* src = default_str->cstr();
    if (dst != nullptr && dst != src) {
        default_str->callAssureTermination();
        src = default_str->cstr();
        const u8 nul = detail::readGlobal<u8>(0x10263a00u);
        s32 len = 0;
        while (detail::readField<u8>(src, len) != nul) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
        }
        const s32 buf_size = detail::readField<s32>(str_obj, 0x08);
        if (len >= buf_size)
            len = buf_size - 1;
        botw::abi::call<void>(0x04004fd0u, dst, src, static_cast<u32>(len), 0u);
        detail::writeField<u8>(dst, len, nul);
    }
    detail::writeGuestPtr(str_obj, 0x04, 0x1008ef7cu);
    return self;
}

bool PlayerTurnAndLookToObjectNow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a0e0u, 0x1048a0dcu, 0x1008eff4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a0ccu, 0x1048a0d0u, 0x1008efe4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a0c4u, 0x1048a0c8u, 0x1008efd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104899a4u, 0x104899a8u, 0x1008efc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x1008efb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1008ef3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008ef2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008ef1cu>>(type);
}

bool PlayerTurnAndLookToObjectNow::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0235e214u, this, heap);
}
void PlayerTurnAndLookToObjectNow::loadParams_() { botw::abi::tail_call<void>(0x0235e218u, this); }

void PlayerTurnAndLookToObjectNow::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0243294cu, this, params);
    detail::vcallAt<void>(this, 0x0c, 0x10c);

    botw::GuestLocal<TurnProcLink> link;
    botw::abi::call<void>(0x0378dca0u, link.ptr());

    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = detail::readGlobal<f32>(0x10549dd0u);
    pos->y = detail::readGlobal<f32>(0x10549dd4u);
    pos->z = detail::readGlobal<f32>(0x10549dd8u);

    if (static_cast<u32>(mTurnState) == 0u) {
        if (detail::vcallAt<u32>(this, 0x0c, 0x114, link.ptr(), pos.ptr(), mField3c, mField44) ==
            0u) {
            mTurnReady = 1;
            mLookMode = 0u;
        }
    }

    void* zero_vec = detail::globalPtr(0x10549dd0u);
    if (botw::abi::call<u32>(0x0378da88u, link.ptr()) != 0u) {
        detail::vcallAt<void>(this, 0x0c, 0x124, link.ptr(), zero_vec);
    } else {
        detail::vcallAt<void>(this, 0x0c, 0x124, nullptr, pos.ptr());
    }

    const u32 mode = static_cast<u32>(mLookMode);
    if (mode == 0u) {
        botw::abi::call<void>(0x02d528c8u, detail::ptrOf(mActor),
                              static_cast<u32>(static_cast<u8>(mLookFlag39)));
    } else if (mode == 1u) {
        botw::abi::call<void>(0x02d52714u, detail::ptrOf(mActor),
                              static_cast<u32>(static_cast<u8>(mLookFlag39)), 0u, zero_vec, 0u,
                              zero_vec);
    }
    detail::vcallAt<void>(this, 0x0c, 0x144);
    botw::abi::call<void>(0x0378da14u, link.ptr());
}

void PlayerTurnAndLookToObjectNow::calc_() {
    botw::abi::call<void>(0x02432950u, this);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_2 != 0) {
        if (res_1 == 0) {
            return;
        }
        botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
        return;
    } else {
        u32 res_3 = detail::vcallAt<u32>(this, 0xc, 0x24);
        if (res_3 == 0) {
            if (res_1 == 0) {
                return;
            }
            detail::vcallAt<void>(this, 0xc, 0x14c, res_1);
            return;
        } else {
            if (res_1 == 0) {
                return;
            }
            botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
            return;
        }
    }
}

void PlayerTurnAndLookToObjectNow::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        detail::writeField<u8>(detail::ptrOf(mActor), 0x2434, static_cast<u8>(1u));
        return;
    }
    botw::abi::call<void>(0x0344a2b8u, res_1, 1.0f);
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
    detail::writeField<u8>(detail::ptrOf(mActor), 0x2434, static_cast<u8>(1u));
}

BOTW_EXPORT(0x0235ed04, &PlayerTurnAndLookToObjectNow::construct);
BOTW_EXPORT(0x0235ef1c, &PlayerTurnAndLookToObjectNow::enter_);
BOTW_EXPORT(0x0235f090, &PlayerTurnAndLookToObjectNow::calc_);
BOTW_EXPORT(0x0235f158, &PlayerTurnAndLookToObjectNow::leave_);
BOTW_EXPORT(0x0235ef18, &PlayerTurnAndLookToObjectNow::init_);
BOTW_EXPORT(0x0235f1c8, &PlayerTurnAndLookToObjectNow::loadParams_);
BOTW_EXPORT(0x0235eec4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0235e164u>);
BOTW_EXPORT(0x0235fbc0, &PlayerTurnAndLookToObjectNow::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
