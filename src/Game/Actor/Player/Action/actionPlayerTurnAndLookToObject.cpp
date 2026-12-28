// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerTurnAndLookToObject.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionHorseAnimalHelpers.h"

namespace uking::action {

PlayerTurnAndLookToObject* PlayerTurnAndLookToObject::construct(PlayerTurnAndLookToObject* self,
                                                                const InitArg* arg) {
    if (self == nullptr) {
        self = static_cast<PlayerTurnAndLookToObject*>(detail::allocObject(0xd8u));
        if (self == nullptr)
            return nullptr;
    }
    botw::abi::call<void>(0x02caeff8u, self, arg);
    detail::setVtable(self, 0x0cu, 0x101db610u);
    self->mIsUseSlowTurn_d = nullptr;
    self->mIsTurnToLookAtPos_d = nullptr;
    self->mTurnFlag = 0u;
    self->mLookFlag = 0u;

    void* str = self->mTempStr;
    const u32 buf_ea = detail::guestAddrOf(detail::fieldPtr(str, 0x0c));
    detail::writeGuestPtr(str, 0x00, buf_ea);
    detail::writeGuestPtr(str, 0x04, 0x10263950u);
    detail::writeField<s32>(str, 0x08, 64);
    botw::abi::call<void>(0x030b0fbcu, str);
    detail::setVtable(str, 0x04, 0x101db4e4u);

    botw::GuestLocal<sead::SafeString> empty;
    detail::writeGuestPtr(empty.ptr(), 0x00, 0x101db58cu);
    detail::writeGuestPtr(empty.ptr(), 0x04, horse_detail::kSafeStringVtblAddr);
    empty->callAssureTermination();
    const char* dst = detail::readPtr<char>(str, 0x00);
    const char* src = empty->cstr();
    if (dst != src) {
        const u8 nul = horse_detail::nullByte();
        s32 len = 0;
        const s32 cap = detail::readField<s32>(str, 0x08);
        if (static_cast<u8>(src[0]) != nul) {
            for (len = 0; len < cap; ++len) {
                if (static_cast<u8>(src[len]) == nul)
                    break;
            }
            if (len >= cap)
                len = 0;
        }
        if (len >= cap)
            len = cap - 1;
        botw::abi::call<void>(0x04004fd0u, const_cast<char*>(dst), src, static_cast<u32>(len));
        const_cast<char*>(dst)[len] = static_cast<char>(nul);
    }
    detail::setVtable(str, 0x04, 0x101db514u);
    return self;
}

void PlayerTurnAndLookToObject::enter_(ksys::act::ai::InlineParamPack* params) {
    void* actor = detail::ptrOf(mActor);
    void* sub = detail::vcallAt<void*>(actor, 0xe8, 0x5e4);
    botw::abi::call<void>(0x0243294cu, this, params);
    if (sub != nullptr) {
        const u32 flags = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, flags | 0x400u);
    }

    detail::vcallAt<void>(this, 0x0c, 0x10c);

    botw::GuestLocal<detail::LocalStorage<12>> proc_link;
    botw::abi::call<void>(0x0378dca0u, proc_link.ptr());

    botw::GuestLocal<sead::Vector3f> target_pos;
    target_pos->x = detail::readGlobal<f32>(0x10549dd0u);
    target_pos->y = detail::readGlobal<f32>(0x10549dd4u);
    target_pos->z = detail::readGlobal<f32>(0x10549dd8u);

    if (detail::readBool(*detail::ptrOf(mIsTurnToLookAtPos_d))) {
        detail::writeField<u8>(this, 0x38, 1u);
    }

    if (detail::readField<u32>(this, 0x24) == 0u) {
        const u32 found =
            detail::vcallAt<u32>(this, 0x0c, 0x114, proc_link.ptr(), target_pos.ptr(),
                                 detail::fieldPtr(this, 0x3c), detail::fieldPtr(this, 0x44));
        if (found == 0u) {
            mTurnFlag = 1u;
            detail::writeField<u32>(this, 0x28, 0u);
        }
    }

    if (botw::abi::call<u32>(0x0378da88u, proc_link.ptr()) != 0u) {
        detail::vcallAt<void>(this, 0x0c, 0x124, proc_link.ptr(), detail::globalPtr(0x10549dd0u));
    } else {
        detail::vcallAt<void>(this, 0x0c, 0x124, 0u, target_pos.ptr());
    }

    const u32 mode = detail::readField<u32>(this, 0x28);
    if (mode == 0u) {
        botw::abi::call<void>(0x02d528c8u, detail::ptrOf(mActor),
                              detail::readField<u8>(this, 0x39));
    } else if (mode == 1u) {
        void* zero_vec = detail::globalPtr(0x10549dd0u);
        botw::abi::call<void>(0x02d52714u, detail::ptrOf(mActor), detail::readField<u8>(this, 0x39),
                              0u, zero_vec, 0u, zero_vec);
    }

    detail::vcallAt<void>(this, 0x0c, 0x144);
    botw::abi::call<void>(0x0378da14u, proc_link.ptr());
}

void PlayerTurnAndLookToObject::loadParams_() {
    botw::abi::call<void>(0x02caf1f8u, this); // base::loadParams_
    getDynamicParam(&mIsUseSlowTurn_d, "IsUseSlowTurn");
    getDynamicParam(&mIsTurnToLookAtPos_d, "IsTurnToLookAtPos");
}

bool PlayerTurnAndLookToObject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049008cu, 0x10491130u, 0x101db57cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a0c4u, 0x1048a0c8u, 0x101db56cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104899a4u, 0x104899a8u, 0x101db55cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101db54cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101db4d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101db4c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101db4b4u>>(type);
}

bool PlayerTurnAndLookToObject::isChangeable() const { return false; }

bool PlayerTurnAndLookToObject::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02caf1f4u, this, heap);
}

void PlayerTurnAndLookToObject::calc_() {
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

void PlayerTurnAndLookToObject::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344a2b8u, res_1, 1.0f);
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x02cea864, &PlayerTurnAndLookToObject::construct);
BOTW_EXPORT(0x02ceaa88, &PlayerTurnAndLookToObject::enter_);
BOTW_EXPORT(0x02ceac5c, &PlayerTurnAndLookToObject::calc_);
BOTW_EXPORT(0x02cead24, &PlayerTurnAndLookToObject::leave_);
BOTW_EXPORT(0x02ceaa84, &PlayerTurnAndLookToObject::init_);
BOTW_EXPORT(0x02cead7c, &PlayerTurnAndLookToObject::loadParams_);

BOTW_EXPORT(0x02ceaa30, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02caf05cu>);
BOTW_EXPORT(0x02cec0fc, &PlayerTurnAndLookToObject::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cec2c0, &PlayerTurnAndLookToObject::isChangeable);

} // namespace uking::action
