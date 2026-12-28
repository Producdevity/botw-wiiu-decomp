// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHornUse.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

using EnemyHornTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1006b928u>;
using NoticeActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1006b8a8u>;

template <typename Node> bool checkHornType(void* obj) {
    const auto* type = Node::get();
    if (!obj)
        return false;
    return detail::vcallSlot<bool>(obj, 0xe8, 0u, type);
}

void copyVec3Global(void* base, s32 offset, u32 global_addr) {
    detail::writeField<u32>(base, offset + 0x0, detail::readGlobal<u32>(global_addr + 0x0u));
    detail::writeField<u32>(base, offset + 0x4, detail::readGlobal<u32>(global_addr + 0x4u));
    detail::writeField<u32>(base, offset + 0x8, detail::readGlobal<u32>(global_addr + 0x8u));
}

} // namespace

HornUse* HornUse::construct(HornUse* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<HornUse*>(detail::allocObject(0x124u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02195564u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1006b9e8u);

    for (s32 off = 0x44; off < 0x54; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0x54, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0x58, 0x08000006u);
    detail::writeField<u8>(self, 0x5c, 0u);
    detail::writeGuestPtr(self, 0x60, 0x1006b8e0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x64));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x70));
    detail::writeField<u32>(self, 0x7c, 0x7fffffffu);
    detail::writeField<u32>(self, 0x80, 0u);
    copyVec3Global(self, 0x84, 0x10549dd0u);
    detail::writeField<u8>(self, 0x90, 0u);
    detail::writeField<u32>(self, 0x94, 0u);

    detail::writeField<u32>(self, 0x98, 0u);
    detail::writeGuestPtr(self, 0x9c, 0x1006b938u);
    detail::writeField<u32>(self, 0xa0, actor_addr);
    detail::writeField<u8>(self, 0xa4, 0u);
    botw::abi::call<void>(0x031764d8u, detail::addOffset(self, 0xa8),
                          detail::globalPtr(actor_addr));

    detail::writeField<u32>(self, 0xf4, 0u);
    copyVec3Global(self, 0xf8, 0x10549dd0u);
    copyVec3Global(self, 0x104, 0x10549dd0u);
    detail::writeField<u32>(self, 0x110, 0u);
    detail::writeField<u32>(self, 0x114, 0u);
    detail::writeField<u8>(self, 0x118, 0u);
    detail::writeGuestPtr(self, 0x11c, 0x1006b8b8u);
    detail::writeField<u32>(self, 0x120, detail::readGlobal<u32>(0x1006b990u));
    return self;
}

void HornUse::loadParams_() {
    botw::abi::call<void>(0x021958e4u, this); // uking::action::EquipHornUseBase::loadParams_
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mSpreadTime_s, "SpreadTime");
    getStaticParam(&mTerrorLevel_s, "TerrorLevel");
    getStaticParam(&mNoticeMaskState_s, "NoticeMaskState");
}

bool HornUse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489418u, 0x1048941cu, 0x1006b8f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488284u, 0x10488288u, 0x1006b888u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487af8u, 0x10487afcu, 0x1006b878u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x1006b868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1006b858u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006b848u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006b838u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006b828u>>(type);
}

bool HornUse::init_(sead::Heap* heap) {
    constexpr u32 kEquipHornUseBaseInit = 0x02195640u;
    constexpr u32 kInitSphere = 0x03177824u;
    if (botw::abi::call<u32>(kEquipHornUseBaseInit, this, heap) == 0u)
        return false;
    botw::abi::call<void>(kInitSphere, mNoticeSphere, heap);
    return true;
}

void HornUse::calc_() {
    botw::abi::call<void>(0x02195724u, this);

    const f32 zero_f = detail::readGlobal<f32>(0x1006b990u);
    if (detail::readField<f32>(this, 0x120) < zero_f)
        return;

    botw::abi::call<void>(0x0379241cu, detail::addOffset(this, 0x120),
                          detail::readGlobal<f32>(0x1006b9a0u));
    if (!(detail::readField<f32>(this, 0x120) < zero_f))
        return;

    if (void* sphere_mgr = detail::readPtr(detail::ptrOf(mActor), 0x388)) {
        botw::abi::call<void>(0x03177a70u, mNoticeSphere,
                              static_cast<f32>(*detail::ptrOf(mSpreadDist_s)));
        const s32 terror_level = static_cast<s32>(*detail::ptrOf(mTerrorLevel_s));
        const f32 terror_f = static_cast<f32>(static_cast<f64>(terror_level));
        botw::GuestLocal<be<u32>> mask_val(2u);
        botw::abi::call<void>(0x03177af8u, mNoticeSphere, mask_val.ptr(), 4u, terror_f);
        botw::abi::call<void>(0x03177698u, sphere_mgr, mNoticeSphere);
    }

    void* actor = detail::ptrOf(mActor);
    const u32 mask_state = static_cast<u32>(*detail::ptrOf(mNoticeMaskState_s));
    u8 state_val = 4u;
    if (mask_state == 0u) {
        if (!checkHornType<EnemyHornTypeNode>(actor) ||
            ((detail::readField<u32>(actor, 0xa0c) >> 1u) & 1u) == 0u) {
            state_val = 5u;
        }
    } else if (mask_state == 1u) {
        state_val = 5u;
    }

    void* link_obj = botw::abi::call<void*>(0x0294e3b8u, actor);
    void* actor_reload = detail::ptrOf(mActor);
    void* pos_ptr = botw::abi::call<void*>(0x0294e940u, actor_reload);

    while (detail::readField<u32>(this, 0x94) == 1u) {
    }
    while (detail::readField<u32>(this, 0x94) != 0u) {
    }
    detail::writeField<u32>(this, 0x94, 1u);

    if (link_obj == nullptr) {
        botw::abi::call<void>(0x0378da14u, detail::addOffset(this, 0x64));
    } else {
        botw::abi::call<void>(0x0378dc60u, detail::addOffset(this, 0x64), link_obj);
    }
    botw::abi::call<void>(0x0378dce8u, detail::addOffset(this, 0x70), actor_reload, 0u);
    detail::writeField<u32>(this, 0x7c, 0u);
    detail::writeField<u32>(this, 0x80, 2u);
    detail::copyWords(detail::addOffset(this, 0x84), pos_ptr, 3u);
    detail::writeField<u8>(this, 0x90, state_val);
    botw::abi::call<void>(0x02022594u);

    while (detail::readField<u32>(this, 0x94) != 1u) {
    }
    detail::writeField<u32>(this, 0x94, 0u);

    if (void* search_list = detail::readPtr(detail::ptrOf(mActor), 0x38c)) {
        botw::GuestLocal<detail::LocalStorage<0x14u>> iter{};
        detail::writeField<u32>(iter.ptr(), 0x0, 0xffffffffu);
        detail::writeField<u32>(iter.ptr(), 0x4, 0u);
        detail::writeField<u32>(iter.ptr(), 0x8, 0u);
        detail::writeField<u32>(iter.ptr(), 0xc, 0u);
        detail::writeField<u32>(iter.ptr(), 0x10, 0x101b1198u);

        void* list_inner = detail::addOffset(search_list, 0x4);
        while (void* entry = botw::abi::call<void*>(0x03180344u, list_inner, iter.ptr())) {
            if (detail::readField<f32>(entry, 0x9c) <
                static_cast<f32>(*detail::ptrOf(mSpreadDist_s))) {
                botw::GuestLocal<detail::LocalStorage<0xcu>> handle{};
                detail::writeField<u8>(handle.ptr(), 0x8, 0u);
                detail::writeField<u32>(handle.ptr(), 0x4, 0u);
                detail::writeField<u8>(handle.ptr(), 0x0, 0u);

                if (static_cast<s32>(detail::readField<u32>(entry, 0x8)) == -1) {
                    botw::abi::call<void>(0x031f9dc0u, handle.ptr(), 0u);
                } else {
                    void* lock =
                        botw::abi::call<void*>(0x0378d87cu, detail::readField<u32>(entry, 0x4));
                    void* found = botw::abi::call<void*>(
                        0x0378d8dcu, detail::readField<u32>(entry, 0x4),
                        detail::readField<u32>(entry, 0x8), detail::readField<u8>(entry, 0xc));
                    if (found != nullptr) {
                        if (!checkHornType<NoticeActorTypeNode>(found))
                            found = nullptr;
                        botw::abi::call<void>(0x031f9dc0u, handle.ptr(), found);
                    }
                    if (lock != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock);
                }

                void* actor_ref = botw::abi::call<void*>(0x030e0414u, handle.ptr());
                botw::abi::call<void>(0x02b38984u, detail::addOffset(this, 0x54), actor_ref, 1u);
                botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
            }
        }
        botw::abi::call<void>(0x03180688u, iter.ptr(), 0u);
    }
}

BOTW_EXPORT(0x0227ddac, &HornUse::construct);
BOTW_EXPORT(0x0227e5f0, &HornUse::loadParams_);

BOTW_EXPORT(0x0227ea70, &HornUse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0227e0c4, &HornUse::init_);
BOTW_EXPORT(0x0227e18c, &HornUse::calc_);

} // namespace uking::action
