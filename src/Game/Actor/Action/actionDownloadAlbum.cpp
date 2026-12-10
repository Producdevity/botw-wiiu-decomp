// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDownloadAlbum.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool DownloadAlbum::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f54u, 0x10487f58u, 0x100330e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100330d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100330c8u>>(type);
}

void DownloadAlbum::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::writeField<u32>(this, 0x10, static_cast<u32>(0u));
    botw::abi::tail_call<void>(0x0307d6a8u, this, params);
}

void DownloadAlbum::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x0307dabcu, this);
    if (res_1 == 0) {
        u32 val_2 = detail::readField<u32>(this, 0x10);
        if (static_cast<s32>(val_2) != 1) {
            if (val_2 != 0) {
                return;
            }
            detail::writeField<u32>(this, 0x10, static_cast<u32>((val_2 + 1u)));
            return;
        } else {
            botw::abi::call<void>(0x0307da78u, res_1);
            u32 val_3 = detail::readField<u32>(this, 0x10);
            detail::writeField<u32>(this, 0x10, static_cast<u32>((val_3 + 1u)));
            return;
        }
    } else {
        detail::setFinished(this);
        u32 val_4 = detail::readField<u32>(this, 0x10);
        if (static_cast<s32>(val_4) != 1) {
            if (val_4 != 0) {
                return;
            }
            detail::writeField<u32>(this, 0x10, static_cast<u32>((val_4 + 1u)));
            return;
        } else {
            botw::abi::call<void>(0x0307da78u);
            u32 val_5 = detail::readField<u32>(this, 0x10);
            detail::writeField<u32>(this, 0x10, static_cast<u32>((val_5 + 1u)));
            return;
        }
    }
}

BOTW_EXPORT(0x02164ac0, &DownloadAlbum::enter_);
BOTW_EXPORT(0x02164acc, &DownloadAlbum::calc_);
BOTW_EXPORT(0x02164a64, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02164df4, &DownloadAlbum::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
