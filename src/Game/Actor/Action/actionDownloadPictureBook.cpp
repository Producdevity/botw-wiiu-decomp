// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDownloadPictureBook.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool DownloadPictureBook::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f5cu, 0x10487f60u, 0x1003322cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003321cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003320cu>>(type);
}

void DownloadPictureBook::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::writeField<u32>(this, 0x10, static_cast<u32>(0u));
    botw::abi::tail_call<void>(0x0307d6a8u, this, params);
}

void DownloadPictureBook::calc_() {
    u32 val_1 = detail::readField<u32>(this, 0x10);
    if (static_cast<s32>(val_1) != 2) {
        if (static_cast<s32>(val_1) != 1) {
            if (val_1 != 0) {
                return;
            }
            detail::writeField<u32>(this, 0x10, static_cast<u32>((val_1 + 1u)));
            return;
        } else {
            botw::abi::call<void>(0x0307dac0u, this);
            u32 val_2 = detail::readField<u32>(this, 0x10);
            detail::writeField<u32>(this, 0x10, static_cast<u32>((val_2 + 1u)));
            return;
        }
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0307daf8u, this);
        if (res_3 == 0) {
            u32 val_4 = detail::readField<u32>(this, 0x10);
            if (static_cast<s32>(val_4) != 1) {
                if (val_4 != 0) {
                    return;
                }
                detail::writeField<u32>(this, 0x10, static_cast<u32>((val_4 + 1u)));
                return;
            } else {
                botw::abi::call<void>(0x0307dac0u, res_3);
                u32 val_5 = detail::readField<u32>(this, 0x10);
                detail::writeField<u32>(this, 0x10, static_cast<u32>((val_5 + 1u)));
                return;
            }
        } else {
            detail::setFinished(this);
            u32 val_6 = detail::readField<u32>(this, 0x10);
            if (static_cast<s32>(val_6) != 1) {
                if (val_6 != 0) {
                    return;
                }
                detail::writeField<u32>(this, 0x10, static_cast<u32>((val_6 + 1u)));
                return;
            } else {
                botw::abi::call<void>(0x0307dac0u);
                u32 val_7 = detail::readField<u32>(this, 0x10);
                detail::writeField<u32>(this, 0x10, static_cast<u32>((val_7 + 1u)));
                return;
            }
        }
    }
}

BOTW_EXPORT(0x02164f78, &DownloadPictureBook::enter_);
BOTW_EXPORT(0x02164f84, &DownloadPictureBook::calc_);
BOTW_EXPORT(0x02164f1c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021652b8, &DownloadPictureBook::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
