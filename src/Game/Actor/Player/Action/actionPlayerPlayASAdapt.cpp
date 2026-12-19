// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerPlayASAdapt.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

PlayerPlayASAdapt* PlayerPlayASAdapt::construct(PlayerPlayASAdapt* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<PlayerPlayASAdapt*>(detail::allocObject(0xd4u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02357934u, self, arg); // uking::action::PlayASForDemo::PlayASForDemo
    detail::writeGuestPtr(self, 0x0c, 0x101d5834u);
    detail::writeField<u32>(self, 0x78, 0u);
    detail::writeField<u32>(self, 0x7c, 0u);

    botw::GuestLocal<sead::SafeString> default_str(sead::SafeString::fromGuestAddr(0x101d5744u));
    void* str80 = detail::addOffset(self, 0x80);
    detail::writeField<u32>(str80, 0x0, detail::guestAddrOf(detail::addOffset(str80, 0x0c)));
    detail::writeField<s32>(str80, 0x8, 64);
    detail::writeGuestPtr(str80, 0x4, 0x10263950u);
    botw::abi::call<void>(0x030b0fbcu, str80);
    detail::writeGuestPtr(str80, 0x4, 0x101d54b0u);

    char* dst_buf = detail::readPtr<char>(str80, 0x0);
    default_str->callAssureTermination();
    const char* src_buf = detail::ptrOf(default_str->mStringTop);
    if (dst_buf != src_buf) {
        default_str->callAssureTermination();
        src_buf = detail::ptrOf(default_str->mStringTop);
        const u8 nul = detail::readGlobal<u8>(0x10263a00u);
        s32 len = 0;
        while (static_cast<u8>(src_buf[len]) != nul) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
        }
        const s32 buf_size = detail::readField<s32>(str80, 0x8);
        if (len >= buf_size)
            len = buf_size - 1;
        botw::abi::call<void>(0x04004fd0u, dst_buf, src_buf, static_cast<u32>(len), 0u);
        dst_buf[len] = static_cast<char>(nul);
    }
    detail::writeGuestPtr(str80, 0x4, 0x101d54e0u);

    detail::writeGuestPtr(self, 0xcc, 0x101d5748u);
    detail::writeGuestPtr(self, 0xd0, 0x10263910u);
    return self;
}

void PlayerPlayASAdapt::loadParams_() {
    botw::abi::call<void>(0x02358bdcu, this); // uking::action::PlayASForDemo::loadParams_
    getDynamicParam(&mIsOneTimeEndKeep_d, "IsOneTimeEndKeep");
    getDynamicParam(&mNoErrorCheck_d, "NoErrorCheck");
}

bool PlayerPlayASAdapt::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffccu, 0x1049106cu, 0x101d5548u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487fccu, 0x10487fd0u, 0x101d54a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d5490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d5480u>>(type);
}

bool PlayerPlayASAdapt::isChangeable() const { return false; }

BOTW_EXPORT(0x02cba180, &PlayerPlayASAdapt::construct);
BOTW_EXPORT(0x02cbd158, &PlayerPlayASAdapt::loadParams_);

BOTW_EXPORT(0x02cbe1d8, &PlayerPlayASAdapt::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cbe2d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02357a28u>);
BOTW_EXPORT(0x02cbe328, &PlayerPlayASAdapt::isChangeable);

} // namespace uking::action
