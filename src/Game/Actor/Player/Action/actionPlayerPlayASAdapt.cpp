// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerPlayASAdapt.h"

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionPlayASForDemo.h"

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

void PlayerPlayASAdapt::leave_() {
    reinterpret_cast<PlayASForDemo*>(this)->leave_();

    void* actor = detail::ptrOf(mActor);
    const u32 check_58c = detail::vcallAt<u32>(actor, 0xe8, 0x58c);
    if (check_58c != 0u) {
        botw::abi::call<void>(0x02d7a66cu, actor);
    } else {
        botw::GuestLocal<sead::SafeString> target_str(sead::SafeString::fromGuestAddr(0x101d578cu));
        auto* cur_str = botw::abi::call<sead::SafeString*>(
            0x0370e458u, detail::readPtr<void>(actor, 0x394), 1u, 1u);
        if (!cur_str->isEqual(*target_str))
            botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
    }

    botw::GuestLocal<sead::SafeString> key_5460(botw::global_at<sead::SafeString, 0x101d5460u>());
    const u8 layer_flag = static_cast<u8>(
        botw::abi::call<u32>(0x03712d8cu, detail::readPtr<void>(detail::ptrOf(mActor), 0x394), 1u,
                             1u, key_5460.ptr()) &
        0xffu);

    if (layer_flag == 1u) {
        botw::GuestLocal<sead::SafeString> key_5468(
            botw::global_at<sead::SafeString, 0x101d5468u>());
        if (botw::abi::call<u32>(0x03712d8cu, detail::readPtr<void>(detail::ptrOf(mActor), 0x394),
                                 1u, 1u, key_5468.ptr()) == 0u &&
            !detail::readBool(*detail::ptrOf(mIsOneTimeEndKeep_d))) {
            void* actor_b = detail::ptrOf(mActor);
            auto* cur_name = detail::vcallAt<sead::SafeString*>(this, 0x0c, 0x11c);
            cur_name->callAssureTermination();
            botw::GuestLocal<sead::SafeString> expected_str(cur_name->mStringTop);
            auto* active_str = botw::abi::call<sead::SafeString*>(
                0x0370e458u, detail::readPtr<void>(actor_b, 0x394), 1u, 1u);
            if (active_str->isEqual(*expected_str)) {
                auto* str80 = detail::fieldPtr<sead::SafeString>(this, 0x80);
                const u32 found = botw::abi::call<u32>(
                    0x0370d7d8u, detail::readPtr<void>(detail::ptrOf(mActor), 0x394), str80);
                str80->callAssureTermination();
                const char* as_name = str80->mStringTop;
                const f32 blend = botw::abi::call<f32>(0x02359518u, this);
                botw::abi::call<void>(0x02d4b14cu, detail::ptrOf(mActor), as_name, 0u, blend);
                if (found != 0u) {
                    str80->callAssureTermination();
                    botw::abi::call<void>(0x02d4b8bcu, detail::ptrOf(mActor), str80->mStringTop);
                }
                detail::writeField<u32>(this, 0x70, 1u);
            }
        }
    } else {
        botw::GuestLocal<sead::SafeString> key_5468(
            botw::global_at<sead::SafeString, 0x101d5468u>());
        if (botw::abi::call<u32>(0x03712d8cu, detail::readPtr<void>(detail::ptrOf(mActor), 0x394),
                                 0u, 0u, key_5468.ptr()) == 0u &&
            !detail::readBool(*detail::ptrOf(mIsOneTimeEndKeep_d))) {
            void* actor_b = detail::ptrOf(mActor);
            auto* cur_name = detail::vcallAt<sead::SafeString*>(this, 0x0c, 0x11c);
            cur_name->callAssureTermination();
            botw::GuestLocal<sead::SafeString> expected_str(cur_name->mStringTop);
            auto* active_str = botw::abi::call<sead::SafeString*>(
                0x0370e458u, detail::readPtr<void>(actor_b, 0x394), 0u, 0u);
            if (active_str->isEqual(*expected_str)) {
                auto* str80 = detail::fieldPtr<sead::SafeString>(this, 0x80);
                void* actor_c = detail::ptrOf(mActor);
                str80->callAssureTermination();
                botw::GuestLocal<sead::SafeString> query_str(str80->mStringTop);
                const u32 found = botw::abi::call<u32>(
                    0x0370d7d8u, detail::readPtr<void>(actor_c, 0x394), query_str.ptr());
                if (found == 0u) {
                    str80->callAssureTermination();
                    const char* as_name = str80->mStringTop;
                    const f32 blend = botw::abi::call<f32>(0x02359518u, this);
                    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), as_name, 1u, blend);
                    detail::writeField<u32>(this, 0x70, 0u);
                } else {
                    void* actor_d = detail::ptrOf(mActor);
                    str80->callAssureTermination();
                    botw::GuestLocal<sead::SafeString> query_str2(str80->mStringTop);
                    botw::abi::call<f32>(0x02359518u, this);
                    const u32 res = botw::abi::call<u32>(
                        0x0370e148u, detail::readPtr<void>(actor_d, 0x394), query_str2.ptr());
                    detail::writeField<u32>(this, 0x70, res);
                }
            }
        }
    }

    detail::writeField<u8>(detail::ptrOf(mActor), 0x1e4b, 0u);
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
BOTW_EXPORT(0x02cbbacc, &PlayerPlayASAdapt::leave_);
BOTW_EXPORT(0x02cbd158, &PlayerPlayASAdapt::loadParams_);

BOTW_EXPORT(0x02cbe1d8, &PlayerPlayASAdapt::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cbe2d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02357a28u>);
BOTW_EXPORT(0x02cbe328, &PlayerPlayASAdapt::isChangeable);

} // namespace uking::action
