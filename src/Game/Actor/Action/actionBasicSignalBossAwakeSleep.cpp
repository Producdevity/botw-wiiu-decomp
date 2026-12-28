// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBasicSignalBossAwakeSleep.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool BasicSignalBossAwakeSleep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048787cu, 0x10487880u, 0x100219c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487874u, 0x10487878u, 0x10021930u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10021920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10021910u>>(type);
}

bool BasicSignalBossAwakeSleep::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02106fc4u, this, heap);
}
void BasicSignalBossAwakeSleep::loadParams_() { botw::abi::tail_call<void>(0x021070c4u, this); }

void BasicSignalBossAwakeSleep::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02106fccu, this);
    u8 val_1 = detail::readField<u8>(this, 0x10);
    detail::writeField<u8>(this, 0x38, static_cast<u8>(0u));
    detail::writeField<u32>(this, 0x34, static_cast<u32>(3u));
    if (val_1 != 0) {
        botw::abi::call<void>(0x02104e2cu, this);
        botw::abi::call<void>(0x0339a080u, detail::ptrOf(mActor));
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x02104f60u, this);
    if (res_2 != 0) {
        botw::abi::call<void>(0x0339a0c4u, detail::ptrOf(mActor));
        return;
    }
    botw::abi::call<void>(0x02105058u, this);
}

void BasicSignalBossAwakeSleep::calc_() {
    botw::abi::call<void>(0x02107000u, this);
    void* actor = detail::ptrOf(mActor);
    if (botw::abi::call<u32>(0x021051ecu, this) != 0u) {
        detail::vcallAt<void>(actor, 0xe8, 0x35c);
        return;
    }

    if (detail::readField<u8>(this, 0x10) == 0) {
        if (botw::abi::call<u32>(0x02104f60u, this) == 0u) {
            botw::abi::call<void>(0x02105058u, this);
            detail::vcallAt<void>(actor, 0xe8, 0x35c);
            detail::writeField<u8>(this, 0x38, static_cast<u8>(0u));
            detail::writeField<u32>(this, 0x34, static_cast<u32>(3u));
            return;
        }
        const s32 counter = detail::readField<s32>(this, 0x34);
        if (counter >= 0) {
            detail::writeField<s32>(this, 0x34, counter - 1);
            detail::vcallAt<void>(actor, 0xe8, 0x35c);
        }
        botw::abi::call<void>(0x0339a0c4u, actor);
        detail::writeField<u8>(this, 0x38, static_cast<u8>(0u));
        return;
    }

    void* sub_4fc = detail::readPtr(actor, 0x4fc);
    if (sub_4fc != nullptr) {
        void* arr = detail::readPtr(sub_4fc, 0x28);
        if (arr != nullptr) {
            const s32 count = detail::readField<s32>(arr, 0x8);
            void* entries = detail::readPtr(arr, 0xc);
            for (s32 i = 0; i < count; ++i) {
                void* entry = detail::readPtr(entries, i * 4);
                const char* entry_name = botw::abi::call<const char*>(0x031378ecu, entry);
                botw::GuestLocal<sead::FixedSafeString<128>> name_str(
                    sead::FixedSafeString<128>::NoInitTag{});
                botw::abi::call<void>(0x02105ed8u, name_str.ptr(), entry_name);

                botw::GuestLocal<sead::SafeString> needle(
                    sead::SafeString::fromGuestAddr(0x10021c24u));
                if (name_str->findIndex(*needle) != -1) {
                    if (botw::abi::call<u32>(0x0313abccu, entry, 0x11u) != 0u) {
                        void* gdm = detail::readGlobalPtr(0x1046d5b0u);
                        if (gdm != nullptr) {
                            botw::GuestLocal<u8> flag_val(0u);
                            botw::GuestLocal<sead::SafeString> flag_key(
                                sead::SafeString::fromGuestAddr(0x10021c34u));
                            void* flag_mgr = detail::readPtr(detail::readPtr(gdm, 0x710), 0);
                            const u8 gdm_flag = detail::readField<u8>(gdm, 0x714);
                            botw::abi::call<void>(0x0320fa14u, flag_mgr, flag_val.ptr(),
                                                  flag_key.ptr(), static_cast<u32>(gdm_flag), 1u);
                            if (*flag_val == 0u)
                                botw::abi::call<void>(0x0313bb18u, entry, 0x11u, 0u);
                        }
                    }
                    break;
                }
            }
        }
    }

    if (detail::readField<u8>(this, 0x38) != 0 || botw::abi::call<u32>(0x021051f8u, this) == 0u) {
        botw::abi::call<void>(0x02104e2cu, this);
        botw::abi::call<void>(0x0339a080u, actor);
        detail::vcallAt<void>(actor, 0xe8, 0x35c);
        detail::writeField<u8>(this, 0x38, static_cast<u8>(0u));
        detail::writeField<u32>(this, 0x34, static_cast<u32>(3u));
        return;
    }

    const s32 counter = detail::readField<s32>(this, 0x34);
    if (counter >= 0) {
        detail::writeField<s32>(this, 0x34, counter - 1);
        detail::vcallAt<void>(actor, 0xe8, 0x35c);
    }
    detail::writeField<u8>(this, 0x38, static_cast<u8>(0u));
}

void BasicSignalBossAwakeSleep::leave_() {
    botw::abi::call<void>(0x0339a0c4u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x021070c0u, this);
}

BOTW_EXPORT(0x02105150, &BasicSignalBossAwakeSleep::enter_);
BOTW_EXPORT(0x021052f0, &BasicSignalBossAwakeSleep::calc_);
BOTW_EXPORT(0x0210572c, &BasicSignalBossAwakeSleep::leave_);
BOTW_EXPORT(0x02104e28, &BasicSignalBossAwakeSleep::init_);
BOTW_EXPORT(0x02105764, &BasicSignalBossAwakeSleep::loadParams_);
BOTW_EXPORT(0x02104dd4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02106f70u>);
BOTW_EXPORT(0x021062d4, &BasicSignalBossAwakeSleep::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
