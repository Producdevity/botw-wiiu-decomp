// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTreasureBoxBurnedOut.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

TreasureBoxBurnedOut* TreasureBoxBurnedOut::construct(TreasureBoxBurnedOut* self,
                                                      const InitArg* arg) {
    if (!self) {
        self = static_cast<TreasureBoxBurnedOut*>(detail::allocObject(0x60u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100b373cu);
    botw::abi::call<void>(0x0378c550u, detail::addOffset(self, 0x10));

    void* proc_link = detail::addOffset(self, 0x18);
    if (!proc_link)
        proc_link = detail::allocObject(0x0cu);
    if (proc_link)
        botw::abi::call<void>(0x0378dca0u, proc_link);

    void* sub_24 = detail::addOffset(self, 0x24);
    if (!sub_24)
        sub_24 = detail::allocObject(0x0cu);
    if (sub_24) {
        detail::writeField<u32>(sub_24, 0x00, 0u);
        detail::writeField<u32>(sub_24, 0x08, 0u);
        detail::writeField<u32>(sub_24, 0x04, 0u);
    }

    for (s32 off = 0x30; off < 0x60; off += 4) {
        const u32 word = detail::readGlobal<u32>(0x10549860u + static_cast<u32>(off - 0x2c));
        detail::writeField<u32>(self, off, word);
    }
    return self;
}

bool TreasureBoxBurnedOut::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad14u, 0x1048ad18u, 0x100b3694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3674u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b3664u>>(type);
}

void TreasureBoxBurnedOut::loadParams_() {
    getAITreeVariable(&mIsOpenTreasureBox_a, "IsOpenTreasureBox");
    getAITreeVariable(&mDropActorName_a, "DropActorName");
    getAITreeVariable(&mSharpWeaponAddParam_a, "SharpWeaponAddParam");
}

void TreasureBoxBurnedOut::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    u32 burn_state = 0u;
    if (void* sub_4fc = detail::readPtr(actor, 0x4fc)) {
        burn_state = botw::abi::call<u32>(0x0313abccu, sub_4fc, 17u);
    }

    if (botw::abi::call<u32>(0x0339a0d8u, actor) == 0u &&
        botw::abi::call<u32>(0x0379a9acu, actor) == 0u && burn_state == 0u &&
        detail::readField<u8>(detail::ptrOf(mIsOpenTreasureBox_a), 0x0) == 0u) {
        if (void* model = detail::readPtr(actor, 0x330)) {
            botw::abi::call<void>(0x03985a50u, model, 0u, 0u);
        }
        botw::abi::call<void>(0x03c6fe5cu, detail::fieldPtr(actor, 0x1f8),
                              detail::fieldPtr(this, 0x30));

        botw::GuestLocal<sead::Vector3f> pos{};
        detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
        detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
        detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));

        void* key_obj = botw::abi::call<void*>(0x033a4318u);
        detail::vcallAt<void>(key_obj, 0x04, 0x1c);
        void* item_list =
            botw::abi::call<void*>(0x037a7ef0u, actor, detail::readField<u32>(key_obj, 0x0));
        if (item_list != nullptr) {
            const s32 count = detail::readField<s32>(item_list, 0x0c);
            for (s32 i = 0; i < count; ++i) {
                const u32 cur_count = detail::readField<u32>(item_list, 0x0c);
                void* elem = nullptr;
                if (static_cast<u32>(i) < cur_count) {
                    elem = detail::readPtr(detail::readPtr(item_list, 0x14),
                                           static_cast<s32>(static_cast<u32>(i) * 4u));
                }
                if (elem != nullptr) {
                    botw::GuestLocal<be<u32>> tag_val(0x13u);
                    botw::abi::call<void>(0x03487360u, elem, tag_val.ptr());
                    botw::abi::call<void>(0x03489294u, elem, 1u);
                    botw::GuestLocal<sead::SafeString> elem_name{};
                    botw::abi::call<void>(0x03485b3cu, elem, elem_name.ptr());
                    botw::GuestLocal<sead::SafeString> cmp_name(
                        sead::SafeString::fromGuestAddr(0x100b36ccu));
                    if (elem_name->isEqual(*cmp_name)) {
                        botw::abi::call<void>(0x034898ecu, elem, pos.ptr());
                    }
                }
            }
        }

        if (void* sub_3a0 = detail::readPtr(actor, 0x3a0)) {
            botw::abi::call<void>(0x034c0ab8u, sub_3a0);
        }
        detail::writeField<u32>(this, 0x3c, detail::readField<u32>(pos.ptr(), 0x0));
        detail::writeField<u32>(this, 0x5c, detail::readField<u32>(pos.ptr(), 0x8));
        detail::writeField<u32>(this, 0x4c, detail::readField<u32>(pos.ptr(), 0x4));
        botw::abi::call<void>(0x0242e644u, this);

        detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) | 0x2000u);
        void* sub_3b0 = detail::readPtr(actor, 0x3b0);
        detail::writeField<u32>(sub_3b0, 0x10, detail::readField<u32>(sub_3b0, 0x10) | 0x40u);
    } else {
        botw::abi::call<void>(0x0378a374u, actor, 0u);
    }

    void* state_obj = detail::vcallAt<void*>(actor, 0xe8, 0x30c);
    if (state_obj != nullptr &&
        detail::readField<u8>(detail::vcallAt<void*>(actor, 0xe8, 0x30c), 0x88) == 3u) {
        botw::GuestLocal<detail::LocalStorage<0x10u>> handle_buf{};
        botw::abi::call<void>(0x0383e968u, actor, detail::globalPtr(0x100b36e0u), 2u,
                              handle_buf.ptr());
        void* handle_ptr = detail::readPtr(handle_buf.ptr(), 0x8);
        const u32 handle_id = detail::readField<u32>(handle_buf.ptr(), 0xc);
        if (handle_ptr != nullptr && detail::readField<u32>(handle_ptr, 0xc) == handle_id) {
            return;
        }

        void* mgr = detail::readGlobalPtr(0x1046dd70u);
        const u64 created = botw::abi::call<u64>(0x0359baa8u, detail::readPtr(mgr, 0x1c),
                                                 detail::globalPtr(0x100b36e0u), 0u);
        const u32 created_raw = static_cast<u32>(created >> 32);
        const u32 created_id = static_cast<u32>(created & 0xFFFFFFFFu);
        const u32 actor_x = detail::readField<u32>(actor, 0x204);
        const u32 actor_y = detail::readField<u32>(actor, 0x214);
        const u32 actor_z = detail::readField<u32>(actor, 0x224);
        if (created_raw != 0u) {
            void* created_ptr = detail::globalPtr(created_raw);
            if (detail::readField<u32>(created_ptr, 0xc) == created_id) {
                detail::writeField<u32>(created_ptr, 0x7c, actor_x);
                detail::writeField<u32>(created_ptr, 0x80, actor_y);
                detail::writeField<u32>(created_ptr, 0x84, actor_z);
                detail::writeField<u16>(
                    created_ptr, 0x54,
                    static_cast<u16>(detail::readField<u16>(created_ptr, 0x54) | 0x100u));
                detail::writeField<u16>(
                    created_ptr, 0x56,
                    static_cast<u16>(detail::readField<u16>(created_ptr, 0x56) | 0x100u));
            }
        }
        return;
    }

    botw::GuestLocal<detail::LocalStorage<0x10u>> mtx_handle{};
    botw::abi::call<void>(0x0383e968u, actor, detail::globalPtr(0x100b36d4u), 2u, mtx_handle.ptr());
    void* mtx_ptr = detail::readPtr(mtx_handle.ptr(), 0x0);
    const u32 mtx_id = detail::readField<u32>(mtx_handle.ptr(), 0x4);
    if (mtx_ptr != nullptr && detail::readField<u32>(mtx_ptr, 0xc) == mtx_id &&
        botw::abi::call<u32>(0x03b8474cu, mtx_ptr) != 0u) {
        botw::GuestLocal<detail::LocalStorage<0x34u>> rot_mtx{};
        botw::GuestLocal<detail::LocalStorage<0x30u>> world_mtx{};
        botw::abi::call<void>(0x03c700fcu, rot_mtx.ptr(), detail::readField<f32>(actor, 0x274),
                              detail::readField<f32>(actor, 0x278),
                              detail::readField<f32>(actor, 0x27c));
        botw::abi::call<void>(0x03c6fe90u, detail::fieldPtr(actor, 0x1f8), rot_mtx.ptr(),
                              world_mtx.ptr());
        botw::abi::call<void>(0x0383f49cu, mtx_handle.ptr(), world_mtx.ptr());
    }
    botw::abi::call<void>(0x0382a0b4u, detail::readPtr(actor, 0x398));
}

void TreasureBoxBurnedOut::leave_() {
    botw::abi::tail_call<void>(0x0378c734u, detail::fieldPtr(this, 0x10));
}

BOTW_EXPORT(0x0242e554, &TreasureBoxBurnedOut::construct);
BOTW_EXPORT(0x0242e868, &TreasureBoxBurnedOut::enter_);
BOTW_EXPORT(0x0242edf8, &TreasureBoxBurnedOut::leave_);
BOTW_EXPORT(0x0242ee00, &TreasureBoxBurnedOut::loadParams_);
BOTW_EXPORT(0x0242f15c, &TreasureBoxBurnedOut::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
