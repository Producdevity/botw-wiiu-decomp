// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeWeaponEquipState.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

[[maybe_unused]] bool isEqualToConst(const sead::SafeString& lhs, u32 rhs_cstr_addr) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> rhs(sead::SafeString::NoInitTag{});
    rhs->mStringTop = gptr<const char>::from_raw(rhs_cstr_addr);
    rhs->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);

    detail::vcallAt<void>(&lhs, 0x04, 0x1c);
    detail::vcallAt<void>(&lhs, 0x04, 0x1c);
    const char* a = lhs.cstr();
    detail::vcallAt<void>(rhs.ptr(), 0x04, 0x1c);
    const char* b = rhs->cstr();
    if (a == b) {
        return true;
    }

    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb) {
            return false;
        }
        if (ca == nul) {
            return true;
        }
    }
    return false;
#else
    (void)lhs;
    (void)rhs_cstr_addr;
    return false;
#endif
}

[[maybe_unused]] void setAsDefaultWeaponState(void* actor) {
#if BOTW_GUEST_LAYOUT
    auto* as_list = detail::readPtr(actor, 0x394);
    botw::GuestLocal<sead::SafeString> def_s(sead::SafeString::NoInitTag{});
    def_s->mStringTop = gptr<const char>::from_raw(0x1002ad78u);
    def_s->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
    botw::abi::call<void>(0x0370ee34u, as_list, 44u, def_s.ptr(), 0u);
#else
    (void)actor;
#endif
}

} // namespace

bool ChangeWeaponEquipState::oneShot_() {
#if BOTW_GUEST_LAYOUT
    auto* actor = detail::ptrOf(mActor);
    if (detail::readGlobal<u32>(0x104868f4u) == 0u) {
        detail::writeGlobal<u32>(0x104868f4u, 1u);
        detail::writeGlobal<u32>(0x104868f8u, 0x1002ad50u);
    }
    if (actor == nullptr ||
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104868f8u)) == 0u) {
        return false;
    }

    if (isEqualToConst(mEquipState_d, 0x1002ad7cu)) {
        detail::writeField<u32>(actor, 0xb94, 0u);
        auto* eq_holder = detail::vcallAt<void*>(actor, 0xe8, 0x314);
        auto* weapon = botw::abi::call<void*>(0x0378de50u, eq_holder, 0u, 0u);

        if (detail::readGlobal<u32>(0x10486348u) == 0u) {
            detail::writeGlobal<u32>(0x10486348u, 1u);
            detail::writeGlobal<u32>(0x104864bcu, 0x1002ad40u);
        }
        if (weapon != nullptr &&
            detail::vcallAt<u32>(weapon, 0xe8, 0x0c, detail::globalPtr(0x104864bcu)) == 0u) {
            weapon = nullptr;
        }

        if (detail::readGlobal<u32>(0x10486440u) == 0u) {
            detail::writeGlobal<u32>(0x10486440u, 1u);
            detail::writeGlobal<u32>(0x104864a4u, 0x1002ad60u);
        }
        if (weapon != nullptr &&
            detail::vcallAt<u32>(weapon, 0xe8, 0x0c, detail::globalPtr(0x104864a4u)) != 0u) {
            auto* p1 = detail::readPtr(weapon, 0x39c);
            auto* p2 = detail::readPtr(p1, 0x78);
            const u32 count = detail::readField<u32>(p2, 0x240);
            auto* arr = detail::readPtr(p2, 0x244);
            auto* elem = detail::readPtr(arr, count > 9u ? 0x24 : 0x00);
            const char* str_ptr = detail::readPtr<const char>(elem, 0x124);

            botw::GuestLocal<sead::SafeString> str(sead::SafeString::NoInitTag{});
            str->mStringTop = str_ptr;
            str->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);

            const u8 nul = detail::readGlobal<u8>(0x10263a00u);
            auto* as_list = detail::readPtr(detail::ptrOf(mActor), 0x394);
            if (static_cast<u8>(str_ptr[0]) == nul) {
                auto* def_str = botw::abi::call<void*>(0x03798bf0u, weapon);
                botw::abi::call<void>(0x0370ee34u, as_list, 44u, def_str, 0u);
            } else {
                botw::abi::call<void>(0x0370ee34u, as_list, 44u, str.ptr(), 0u);
            }
            return true;
        }

        setAsDefaultWeaponState(detail::ptrOf(mActor));
        return true;
    }

    if (isEqualToConst(mEquipState_d, 0x1002ad70u)) {
        detail::writeField<u32>(actor, 0xb94, 1u);
        setAsDefaultWeaponState(detail::ptrOf(mActor));
        return true;
    }

    if (isEqualToConst(mEquipState_d, 0x1002ad84u)) {
        detail::writeField<u32>(actor, 0xb94, 2u);
        setAsDefaultWeaponState(detail::ptrOf(mActor));
        return true;
    }

    return false;
#else
    return false;
#endif
}

void ChangeWeaponEquipState::loadParams_() { getDynamicParam(&mEquipState_d, "EquipState"); }

bool ChangeWeaponEquipState::init_(sead::Heap* /*heap*/) { return true; }

bool ChangeWeaponEquipState::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c0cu, 0x10487c10u, 0x1002ad20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002ad10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002ad00u>>(type);
}

BOTW_EXPORT(0x0213cc8c, &ChangeWeaponEquipState::oneShot_);
BOTW_EXPORT(0x0213d134, &ChangeWeaponEquipState::loadParams_);

BOTW_EXPORT(0x0213cc38, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0213d12c, &ChangeWeaponEquipState::init_);
BOTW_EXPORT(0x0213d720, &ChangeWeaponEquipState::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
