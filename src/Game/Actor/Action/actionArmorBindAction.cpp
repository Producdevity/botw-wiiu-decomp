// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArmorBindAction.h"

#include "Game/Actor/Action/actionCommon.h"
#include "prim/seadSafeString.h"

namespace uking::action {

namespace {

bool isArmorNameEqual(sead::SafeString& lhs, u32 rhs_guest_addr) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> rhs(sead::SafeString::fromGuestAddr(rhs_guest_addr));
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    const char* a = lhs.mStringTop.get();
    rhs->callAssureTermination();
    const char* b = rhs->mStringTop.get();
    if (a == b)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
#else
    (void)lhs;
    (void)rhs_guest_addr;
    return false;
#endif
}

} // namespace

void ArmorBindAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    if (detail::readGlobal<u32>(0x10486328u) == 0u) {
        detail::writeGlobal<u32>(0x10486328u, 1u);
        detail::writeGlobal<u32>(0x1048632cu, 0x102996a0u);
    }
    if (actor == nullptr)
        return;
    if (detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x1048632cu)) == 0u)
        return;
    if (actor == nullptr)
        return;

    void* sub598 = detail::fieldPtr(actor, 0x598);
    detail::writePtr(this, 0x10, sub598);
    if (sub598 != nullptr)
        botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor));

    if (void* armor_data = detail::readPtr(this, 0x14); armor_data != nullptr) {
        if (void* armor_user = botw::abi::call<void*>(0x03289108u, actor); armor_user != nullptr) {
            botw::abi::call<void>(0x0379888cu, armor_user, detail::readPtr(this, 0x14), 0u);
            botw::abi::call<void>(0x0379888cu, armor_user,
                                  detail::fieldPtr(detail::readPtr(this, 0x14), 0x74), 0u);
        }
    }

    const auto* name_ptr =
        botw::abi::call<const sead::SafeString*>(0x03798bf0u, detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> actor_name;
#if BOTW_GUEST_LAYOUT
    actor_name->mStringTop =
        gptr<const char>::from_raw(name_ptr != nullptr ? name_ptr->mStringTop.raw() : 0u);
    actor_name->mVtable = gptr<const void>::from_raw(0x10263910u);
#else
    (void)name_ptr;
#endif
    if (!isArmorNameEqual(*actor_name, 0x102996e0u) &&
        !isArmorNameEqual(*actor_name, 0x102996ecu)) {
        return;
    }

    void* as_list = detail::readPtr(detail::ptrOf(mActor), 0x394);
    if (as_list == nullptr)
        return;

    botw::GuestLocal<sead::SafeString> as_name(sead::SafeString::fromGuestAddr(0x102996d4u));
    if (botw::abi::call<u32>(0x0370d704u, as_list, as_name.ptr()) == 0u)
        return;

    f32 frame = detail::readGlobal<f32>(0x102996ccu);
    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x30c) != 0u) {
        const u32 sub = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x30c);
        frame = botw::abi::call<f32>(0x0319891cu, sub);
    } else if (void* mgr = detail::readGlobalPtr(0x1047be88u); mgr != nullptr) {
        if (detail::readField<u32>(mgr, 0x45c) > 4u) {
            void* arr = detail::readPtr(mgr, 0x464);
            if (detail::readPtr(arr, 0x10) != nullptr) {
                void* entry = (detail::readField<u32>(mgr, 0x45c) > 4u)
                                  ? detail::readPtr(detail::readPtr(mgr, 0x464), 0x10)
                                  : nullptr;
                frame = detail::readField<f32>(entry, 0x30);
            }
        }
    }
    botw::abi::call<void>(0x03713060u, as_list, 0x18u, 0u, frame);

    const f32 rate = detail::readGlobal<f32>(0x102996d0u);
    botw::GuestLocal<sead::SafeString> play_name(sead::SafeString::fromGuestAddr(0x102996d4u));
    botw::abi::call<void>(0x0370dcf8u, as_list, play_name.ptr(), 0u, 0u, 1u, rate, rate);

    if (void* armor_user = botw::abi::call<void*>(0x03289108u, actor); armor_user != nullptr) {
        const s32 slot_limit =
            ((detail::readField<u32>(armor_user, 0x364) >> 9) & 1u) != 0u ? 2 : 4;
        void* target_as = detail::readPtr(armor_user, 0x394);
        const s32 cur_val =
            static_cast<s32>(botw::abi::call<u32>(0x0370d854u, detail::fieldPtr(target_as, 0x94)));
        if (cur_val > slot_limit) {
            botw::abi::call<void>(0x0370e494u, as_list, target_as, 0u, static_cast<u32>(slot_limit),
                                  0u, 0u);
        }
    }
}

bool ArmorBindAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fbc0u, 0x104928f8u, 0x10299690u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10299670u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10299660u>>(type);
}

void ArmorBindAction::leave_() {
    botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
    u32 val_2 = detail::readField<u32>(this, 0x14);
    detail::writeField<u32>(this, 0x10, static_cast<u32>(0u));
    if (val_2 == 0) {
        return;
    }
    auto* gval_3 = detail::readGlobalPtr(0x10486328u);
    if (gval_3 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x1048632cu));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_5 = botw::abi::call<u32>(0x03289108u, detail::ptrOf(mActor));
        if (res_5 == 0) {
            return;
        }
        u32 val_6 = detail::readField<u32>(this, 0x14);
        botw::abi::call<void>(0x037988acu, res_5, val_6);
        u32 val_7 = detail::readField<u32>(this, 0x14);
        botw::abi::call<void>(0x037988acu, res_5, (val_7 + 0x74u));
        return;
    } else {
        detail::writeGlobal<u32>(0x10486328u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x1048632cu, static_cast<u32>(0x102996a0u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_8 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x1048632cu));
        if (res_8 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_9 = botw::abi::call<u32>(0x03289108u, detail::ptrOf(mActor));
        if (res_9 == 0) {
            return;
        }
        u32 val_10 = detail::readField<u32>(this, 0x14);
        botw::abi::call<void>(0x037988acu, res_9, val_10);
        u32 val_11 = detail::readField<u32>(this, 0x14);
        botw::abi::call<void>(0x037988acu, res_9, (val_11 + 0x74u));
        return;
    }
}

BOTW_EXPORT(0x0325f828, &ArmorBindAction::enter_);
BOTW_EXPORT(0x0325fd38, &ArmorBindAction::leave_);
BOTW_EXPORT(0x0325fe4c, &ArmorBindAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
