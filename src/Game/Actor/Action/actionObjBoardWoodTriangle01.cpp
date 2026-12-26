// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionObjBoardWoodTriangle01.h"
#include "Game/Actor/messageHelpers.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct ShowRequest {
    be<u32> mKind;
    BOTW_PAD(0x04, 0x04);
    u8 mIsShown;
};
BOTW_CHECK_OFFSET(ShowRequest, mIsShown, 0x08);

} // namespace

namespace {

void initFixedObjArray(void* self, s32 offset, u32 count, u32 node_stride) {
    void* arr = detail::addOffset(self, offset);
    for (s32 off = 0; off < 0x14; off += 4) {
        detail::writeField<u32>(arr, off, 0u);
    }
    const u32 nodes_addr = detail::guestAddrOf(detail::addOffset(arr, 0x14));
    detail::writeField<u32>(arr, 0x0c, nodes_addr);
    for (u32 i = 0; i + 1 < count; ++i) {
        const u32 cur_off = 0x14 + static_cast<s32>(i * node_stride);
        const u32 next_addr = nodes_addr + (i + 1) * node_stride;
        detail::writeField<u32>(arr, static_cast<s32>(cur_off), next_addr);
    }
    detail::writeField<u32>(arr, 0x14 + static_cast<s32>((count - 1) * node_stride), 0u);
    detail::writeField<u32>(arr, 0x10, nodes_addr);
    const s32 buf_off = 0x14 + static_cast<s32>(count * node_stride);
    botw::abi::call<void>(0x0308ea24u, arr, count, detail::addOffset(arr, buf_off));
}

void initActorMessageSlot(void* self, s32 offset, u32 actor_addr, u32 msg_id, u32 vtable,
                          bool has_extra_word) {
    void* slot = detail::addOffset(self, offset);
    detail::writeField<u32>(slot, 0x0, actor_addr + 0x3d4u);
    detail::writeField<u32>(slot, 0x4, msg_id);
    detail::writeField<u8>(slot, 0x8, 0u);
    detail::writeGuestPtr(slot, 0xc, vtable);
    if (has_extra_word) {
        detail::writeField<u32>(slot, 0x14, 0u);
    }
}

} // namespace

ObjBoardWoodTriangle01* ObjBoardWoodTriangle01::construct(ObjBoardWoodTriangle01* self,
                                                          const InitArg* arg) {
    if (!self) {
        self = static_cast<ObjBoardWoodTriangle01*>(detail::allocObject(0x2f0u));
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10088e3cu);

    initFixedObjArray(self, 0x10, 4u, 0xcu);
    initFixedObjArray(self, 0x64, 16u, 0x10u);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    initActorMessageSlot(self, 0x1b8, actor_addr, 0x080000ccu, 0x10088d08u, false);
    void* link_slot = detail::addOffset(self, 0x1b8);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(link_slot, 0x10));
    detail::writeField<u32>(link_slot, 0x1c, 0u);
    detail::writeField<u32>(link_slot, 0x1c, 1u);
    botw::abi::call<void>(0x0378dce8u, detail::addOffset(link_slot, 0x10),
                          detail::globalPtr(actor_addr), 0u);
    botw::abi::call<void>(0x02022594u);
    detail::writeField<u32>(link_slot, 0x1c, 0u);

    initActorMessageSlot(self, 0x1d8, detail::readField<u32>(self, 0x0), 0x080000cdu, 0x10088d20u,
                         false);
    initActorMessageSlot(self, 0x1e8, detail::readField<u32>(self, 0x0), 0x080000ceu, 0x10088d38u,
                         false);
    initActorMessageSlot(self, 0x1f8, detail::readField<u32>(self, 0x0), 0x080000cfu, 0x10088d50u,
                         true);
    initActorMessageSlot(self, 0x210, detail::readField<u32>(self, 0x0), 0x080000cfu, 0x10088d50u,
                         true);
    initActorMessageSlot(self, 0x228, detail::readField<u32>(self, 0x0), 0x080000cbu, 0x10088d68u,
                         true);
    initActorMessageSlot(self, 0x240, detail::readField<u32>(self, 0x0), 0x080000d0u, 0x10088d80u,
                         true);
    initActorMessageSlot(self, 0x258, detail::readField<u32>(self, 0x0), 0x080000d1u, 0x10088d98u,
                         true);
    initActorMessageSlot(self, 0x270, detail::readField<u32>(self, 0x0), 0x080000d2u, 0x10088db0u,
                         true);
    initActorMessageSlot(self, 0x288, detail::readField<u32>(self, 0x0), 0x03000019u, 0x10088dc8u,
                         false);

    detail::writeField<u32>(self, 0x298, detail::readGlobal<u32>(0x10088de0u));
    botw::abi::call<void>(0x02b52ac8u, detail::addOffset(self, 0x29c),
                          detail::globalPtr(detail::readField<u32>(self, 0x0)));
    detail::writeField<u8>(self, 0x2ec, 0u);
    return self;
}

bool ObjBoardWoodTriangle01::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489efcu, 0x10489f00u, 0x10088cf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10088cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10088cb0u>>(type);
}

bool ObjBoardWoodTriangle01::init_(sead::Heap* heap) {
    (void)heap;
    u16 val_1 = detail::readField<u16>(detail::ptrOf(mActor), 0x4a6);
    detail::writeField<u16>(detail::ptrOf(mActor), 0x4a6, static_cast<u16>((val_1 | 2u)));
    return true;
}

void ObjBoardWoodTriangle01::leave_() {
    void* obj_1 = botw::abi::call<void*>(0x02c19628u, this);
    detail::vcallAt<void>(obj_1, 0x4, 0x1c);
    u32 val_2 = detail::readField<u32>(obj_1, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037a7f44u, detail::ptrOf(mActor), val_2,
                                     detail::globalPtr(0x10088e24u));
    if (res_3 == 0) {
        return;
    }
    botw::abi::call<void>(0x03485f68u, res_3);
}

bool ObjBoardWoodTriangle01::handleMessage_(const ksys::Message* message) {
    constexpr u32 kRequestMessage = 0x080000c8u;
    constexpr u32 kKind_Show = 1;
    constexpr s32 kGetRequest = 0x2c;
    constexpr s32 kChemical = 0x3b0;
    constexpr s32 kChemicalFlags = 0x10;
    constexpr u32 kChemicalFlag_Shown = 0x40;
    if (actor::getMessageType(message) != kRequestMessage)
        return false;
    const auto* request = detail::vcallAt<const ShowRequest*>(message, 0x00, kGetRequest);
    if (request == nullptr || request->mKind != kKind_Show)
        return true;
    if (auto* chemical = detail::readPtr(detail::ptrOf(mActor), kChemical)) {
        const u32 flags = detail::readField<u32>(chemical, kChemicalFlags);
        detail::writeField<u32>(chemical, kChemicalFlags,
                                request->mIsShown != 0u ? flags | kChemicalFlag_Shown
                                                        : flags & ~kChemicalFlag_Shown);
    }
    return true;
}

BOTW_EXPORT(0x0233cb68, &ObjBoardWoodTriangle01::construct);
BOTW_EXPORT(0x0233d270, &ObjBoardWoodTriangle01::init_);
BOTW_EXPORT(0x0233e330, &ObjBoardWoodTriangle01::leave_);
BOTW_EXPORT(0x0233e750, &ObjBoardWoodTriangle01::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0233e39c, &ObjBoardWoodTriangle01::handleMessage_);

} // namespace uking::action
