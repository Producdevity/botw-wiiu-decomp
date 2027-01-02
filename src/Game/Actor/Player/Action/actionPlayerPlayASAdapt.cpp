// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerPlayASAdapt.h"

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionPlayASForDemo.h"

namespace uking::action {

namespace {

u32 findPlayerHoldEvent(void* actor, u32 event_id, sead::SafeString* out_name, u32 layer,
                        u32 pmf_addr) {
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf;
    detail::copyWords(pmf.ptr(), detail::globalPtr(pmf_addr), 2u);
    return botw::abi::call<u32>(0x0370f324u, detail::readPtr<void>(actor, 0x394), event_id,
                                out_name, layer, layer, pmf.ptr(), 1u);
}

void setEquipmentVisibility(ksys::act::ai::ActionBase* self, const sead::SafeString& eq_name,
                            u8 visible) {
    void* actor = detail::ptrOf(self->mActor);
    if (detail::readGlobal<u32>(0x10486330u) == 0u) {
        detail::writeGlobal<u32>(0x10486330u, 1u);
        detail::writeGlobal<u32>(0x10486334u, 0x101d5538u);
    }
    if (!actor ||
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr<void>(0x10486334u)) == 0u) {
        return;
    }

    botw::GuestLocal<sead::SafeString> bow_str(sead::SafeString::fromGuestAddr(0x101d5768u));
    u32 slot = 0u;
    if (eq_name.isEqual(*bow_str)) {
        slot = botw::abi::call<u32>(0x02d8d0e4u, detail::ptrOf(self->mActor));
    } else {
        botw::GuestLocal<sead::SafeString> shield_str(sead::SafeString::fromGuestAddr(0x101d576cu));
        if (eq_name.isEqual(*shield_str)) {
            slot = botw::abi::call<u32>(0x02d95b74u, detail::ptrOf(self->mActor));
        } else {
            slot = botw::abi::call<u32>(0x02da588cu, detail::ptrOf(self->mActor));
        }
    }

    void* eq_entry = detail::vcallAt<void*>(actor, 0xe8, 0x314);
    if (slot < 6u)
        eq_entry = detail::addOffset(eq_entry, static_cast<s32>(slot << 4));
    detail::writeField<u8>(eq_entry, 0x0c, visible);
}

} // namespace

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

void PlayerPlayASAdapt::calc_() {
    const u32 hold51 = findPlayerHoldEvent(detail::ptrOf(mActor), 51u, nullptr, 0u, 0x101d5478u);
    detail::writeField<u8>(detail::ptrOf(mActor), 0x1e4b, static_cast<u8>(hold51));

    void* actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(actor, 0x12a8) != 0u) {
        const f32 zero = detail::readGlobal<f32>(0x101d5754u);
        detail::writeField<f32>(actor, 0x1ae4, zero);
        detail::writeField<f32>(actor, 0x1ae8, zero);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        if (botw::abi::call<u32>(0x02d95cc8u, detail::ptrOf(mActor)) != 0u)
            return;

        actor = detail::ptrOf(mActor);
        if ((detail::readField<u32>(actor, 0x83c) & 0x80u) != 0u) {
            detail::writeField<u32>(actor, 0x83c, detail::readField<u32>(actor, 0x83c) & ~0x80u);
            botw::abi::call<void>(0x02d4a7e4u, detail::ptrOf(mActor));
        }
        detail::vcallAt<void>(this, 0x0c, 0x124);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 0u);
    }

    botw::abi::call<void>(0x023587f4u, this);

    botw::GuestLocal<sead::SafeString> key_5460(botw::global_at<sead::SafeString, 0x101d5460u>());
    const u8 layer_flag = static_cast<u8>(
        botw::abi::call<u32>(0x03712d8cu, detail::readPtr<void>(detail::ptrOf(mActor), 0x394), 1u,
                             1u, key_5460.ptr()) &
        0xffu);
    const u32 layer = (layer_flag == 1u) ? 1u : 0u;

    botw::GuestLocal<sead::SafeString> key_5468(botw::global_at<sead::SafeString, 0x101d5468u>());
    if (botw::abi::call<u32>(0x03712d8cu, detail::readPtr<void>(detail::ptrOf(mActor), 0x394),
                             layer, layer, key_5468.ptr()) != 0u) {
        detail::setFinished(this);
    }

    if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr<void>(detail::ptrOf(mActor), 0x394),
                             layer, layer) != 0u) {
        if (!detail::readBool(*detail::ptrOf(mIsOneTimeEndKeep_d))) {
            void* actor_b = detail::ptrOf(mActor);
            auto* cur_name = detail::vcallAt<sead::SafeString*>(this, 0x0c, 0x114);
            cur_name->callAssureTermination();
            botw::GuestLocal<sead::SafeString> expected_str(cur_name->mStringTop);
            auto* active_str = botw::abi::call<sead::SafeString*>(
                0x0370e458u, detail::readPtr<void>(actor_b, 0x394), layer, layer);
            if (active_str->isEqual(*expected_str)) {
                auto* str80 = detail::fieldPtr<sead::SafeString>(this, 0x80);
                if (layer == 1u) {
                    const u32 found = botw::abi::call<u32>(
                        0x0370d7d8u, detail::readPtr<void>(detail::ptrOf(mActor), 0x394), str80);
                    str80->callAssureTermination();
                    const char* as_name = detail::ptrOf(str80->mStringTop);
                    const f32 blend = botw::abi::call<f32>(0x02359518u, this);
                    botw::abi::call<void>(0x02d4b14cu, detail::ptrOf(mActor), as_name, 0u, blend);
                    if (found != 0u) {
                        str80->callAssureTermination();
                        botw::abi::call<void>(0x02d4b8bcu, detail::ptrOf(mActor),
                                              detail::ptrOf(str80->mStringTop));
                    }
                    detail::writeField<u32>(this, 0x70, 1u);
                } else {
                    void* actor_c = detail::ptrOf(mActor);
                    str80->callAssureTermination();
                    botw::GuestLocal<sead::SafeString> query_str(str80->mStringTop);
                    const u32 found = botw::abi::call<u32>(
                        0x0370d7d8u, detail::readPtr<void>(actor_c, 0x394), query_str.ptr());
                    if (found != 0u) {
                        void* actor_d = detail::ptrOf(mActor);
                        str80->callAssureTermination();
                        botw::GuestLocal<sead::SafeString> query_str2(str80->mStringTop);
                        const f32 blend = botw::abi::call<f32>(0x02359518u, this);
                        const u32 res =
                            botw::abi::call<u32>(0x0370e148u, detail::readPtr<void>(actor_d, 0x394),
                                                 query_str2.ptr(), blend);
                        detail::writeField<u32>(this, 0x70, res);
                    } else {
                        str80->callAssureTermination();
                        const char* as_name = detail::ptrOf(str80->mStringTop);
                        const f32 blend = botw::abi::call<f32>(0x02359518u, this);
                        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), as_name, 1u,
                                              blend);
                        detail::writeField<u32>(this, 0x70, 0u);
                    }
                }
            }
        }
        detail::setFinished(this);
    }

    if (findPlayerHoldEvent(detail::ptrOf(mActor), 2u, nullptr, layer, 0x101d5478u) != 0u) {
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, 1u);
        detail::setFinished(this);
    }

    if (findPlayerHoldEvent(detail::ptrOf(mActor), 77u, nullptr, layer, 0x101d5470u) != 0u) {
        void* a = detail::ptrOf(mActor);
        detail::writeField<u32>(a, 0x840, detail::readField<u32>(a, 0x840) | 0x8000u);
    }
    if (findPlayerHoldEvent(detail::ptrOf(mActor), 79u, nullptr, layer, 0x101d5470u) != 0u) {
        void* a = detail::ptrOf(mActor);
        detail::writeField<u32>(a, 0x840, detail::readField<u32>(a, 0x840) & ~0x8000u);
    }
    if (findPlayerHoldEvent(detail::ptrOf(mActor), 78u, nullptr, layer, 0x101d5470u) != 0u) {
        void* a = detail::ptrOf(mActor);
        detail::writeField<u32>(a, 0x840, detail::readField<u32>(a, 0x840) | 0x10000u);
    }
    if (findPlayerHoldEvent(detail::ptrOf(mActor), 76u, nullptr, layer, 0x101d5470u) != 0u) {
        void* a = detail::ptrOf(mActor);
        detail::writeField<u32>(a, 0x840, detail::readField<u32>(a, 0x840) & ~0x10000u);
    }

    botw::GuestLocal<sead::SafeString> eq_name(sead::SafeString::fromGuestAddr(0x10263a00u));
    if (findPlayerHoldEvent(detail::ptrOf(mActor), 83u, eq_name.ptr(), layer, 0x101d5470u) != 0u)
        setEquipmentVisibility(this, *eq_name, 0u);

    if (findPlayerHoldEvent(detail::ptrOf(mActor), 84u, eq_name.ptr(), layer, 0x101d5470u) != 0u)
        setEquipmentVisibility(this, *eq_name, 1u);

    {
        botw::GuestLocal<sead::SafeString> swim_wait(sead::SafeString::fromGuestAddr(0x101d5774u));
        auto* cur_str = botw::abi::call<sead::SafeString*>(
            0x0370e458u, detail::readPtr<void>(detail::ptrOf(mActor), 0x394), 0u, 0u);
        if (cur_str->isEqual(*swim_wait)) {
            if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x5e4) == 0u) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr<const char>(0x101d5780u), 1u,
                                      detail::readGlobal<f32>(0x101d5758u));
            }
        }
    }

    void* mgr = detail::readGlobalPtr<void>(0x1046407cu);
    botw::GuestLocal<sead::Vector3f> target_pos;
    detail::copyWords(target_pos.ptr(), detail::globalPtr(0x10549dd0u), 3u);
    if (botw::abi::call<u32>(0x032bd65cu, detail::addOffset(mgr, 0x74), target_pos.ptr()) != 0u) {
        void* a = detail::ptrOf(mActor);
        const f32 dx = static_cast<f32>(target_pos->x) - detail::readField<f32>(a, 0x1238);
        const f32 dz = static_cast<f32>(target_pos->z) - detail::readField<f32>(a, 0x1240);
        const f32 yaw_rad = botw::abi::call<f32>(0x04210e90u, dx, dz);
        const f32 yaw_scaled = yaw_rad * detail::readGlobal<f32>(0x101d575cu);
        const u32 target_yaw = static_cast<u32>(botw::abi::call<u64>(0x0421184cu, yaw_scaled));

        botw::GuestLocal<be<u32>> cur_yaw;
        botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), cur_yaw.ptr());

        const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
        botw::GuestLocal<be<u32>> diff_yaw(
            static_cast<u32>(target_yaw - static_cast<u32>(*cur_yaw)) & mask);
        const s32 signed_diff = botw::abi::call<s32>(0x037cd5acu, diff_yaw.ptr());
        const f32 angle_val = static_cast<f32>(signed_diff) * detail::readGlobal<f32>(0x1058039cu);
        botw::abi::call<void>(0x03713060u, detail::readPtr<void>(detail::ptrOf(mActor), 0x394), 11u,
                              0u, angle_val);
    }

    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c) != 0u)
        botw::abi::call<void>(0x02d7a668u, detail::ptrOf(mActor));
}

void PlayerPlayASAdapt::leave_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x02358b30u, this); // uking::action::PlayASForDemo::leave_
#else
    reinterpret_cast<PlayASForDemo*>(this)->leave_();
#endif

    const u32 check_58c = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c);
    void* actor = detail::ptrOf(mActor);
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
                    botw::abi::call<void>(0x02d4b8bcu, detail::ptrOf(mActor),
                                          detail::ptrOf(str80->mStringTop));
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
                    const f32 blend = botw::abi::call<f32>(0x02359518u, this);
                    const u32 res =
                        botw::abi::call<u32>(0x0370e148u, detail::readPtr<void>(actor_d, 0x394),
                                             query_str2.ptr(), blend);
                    detail::writeField<u32>(this, 0x70, res);
                }
            }
        }
    }

    detail::writeField<u8>(detail::ptrOf(mActor), 0x1e4b, 0u);
}

void PlayerPlayASAdapt::loadParams_() {
    botw::abi::call<void>(0x02358bdcu, this); // uking::action::PlayASForDemo::loadParams_
#if BOTW_GUEST_LAYOUT
    auto load_bool = [this](gptr<be<bool>>* out, const char* key_str) {
        botw::GuestCString cs(key_str);
        botw::GuestLocal<sead::SafeString> key(cs.cstr());
        botw::GuestLocal<gptr<be<bool>>> def_ptr(botw::abi::call<be<bool>*>(kGetDefaultBool));
        botw::GuestLocal<ksys::act::ai::GhsPmf> getter;
        getter->delta = 0;
        getter->index = -1;
        getter->fn_or_vptr_off = 0x02cbdf58u;
        getDynamicParamImpl<0x02cbe028u, false>(out, key.ptr(), getter.ptr(), def_ptr.ptr());
    };
    load_bool(&mIsOneTimeEndKeep_d, "IsOneTimeEndKeep");
    load_bool(&mNoErrorCheck_d, "NoErrorCheck");
#else
    getDynamicParam(&mIsOneTimeEndKeep_d, "IsOneTimeEndKeep");
    getDynamicParam(&mNoErrorCheck_d, "NoErrorCheck");
#endif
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
BOTW_EXPORT(0x02cba51c, &PlayerPlayASAdapt::calc_);
BOTW_EXPORT(0x02cbbacc, &PlayerPlayASAdapt::leave_);
BOTW_EXPORT(0x02cbd158, &PlayerPlayASAdapt::loadParams_);

BOTW_EXPORT(0x02cbe1d8, &PlayerPlayASAdapt::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cbe2d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02357a28u>);
BOTW_EXPORT(0x02cbe328, &PlayerPlayASAdapt::isChangeable);

} // namespace uking::action
