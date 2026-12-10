// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerUnequip.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PlayerUnequip::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049009cu, 0x10491140u, 0x101dbe44u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dbe34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dbe24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dbe14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dbe04u>>(type);
}

void PlayerUnequip::calc_() {
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    u32 res_1 = botw::abi::call<u32>(0x02d95cc8u, detail::ptrOf(mActor));
    if (res_1 != 0) {
        u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c);
        if (res_2 == 0) {
            return;
        }
        botw::abi::call<void>(0x02d7a668u, detail::ptrOf(mActor));
        return;
    } else {
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x83c);
        if ((val_3 & 0x80u) == 0u) {
            detail::setFinished(this);
            u32 res_4 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c);
            if (res_4 == 0) {
                return;
            }
            botw::abi::call<void>(0x02d7a668u, detail::ptrOf(mActor));
            return;
        } else {
            u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x83c);
            detail::writeField<u32>(detail::ptrOf(mActor), 0x83c,
                                    static_cast<u32>((val_5 & 0xffffff7fu)));
            botw::abi::call<void>(0x02d4a7e4u, detail::ptrOf(mActor));
            detail::setFinished(this);
            u32 res_6 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c);
            if (res_6 == 0) {
                return;
            }
            botw::abi::call<void>(0x02d7a668u, detail::ptrOf(mActor));
            return;
        }
    }
}

BOTW_EXPORT(0x02cee864, &PlayerUnequip::calc_);
BOTW_EXPORT(0x02cef450, &PlayerUnequip::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
