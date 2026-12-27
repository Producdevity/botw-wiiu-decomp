// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniBeamMove.h"

#include <array>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

using BeamContactIter = std::array<be<u32>, 5>;
using BeamMatrix34 = std::array<be<u32>, 12>;

} // namespace

bool GuardianMiniBeamMove::isFinished() const {
    void* const actor = detail::ptrOf(mActor);
    if (actor == nullptr)
        return false;

    if (botw::abi::call<u32>(0x02c19940u, actor) != 0u) {
        void* const atk = botw::abi::call<void*>(0x02c19904u, actor, 0u);
        if (atk != nullptr) {
            const u32 flags = detail::readField<u32>(atk, 0x18);
            if ((flags & 2u) != 0u || (flags & 8u) != 0u)
                return botw::abi::call<bool>(0x02110944u, this);
        }
        return true;
    }

    void* const body = detail::readPtr(actor, 0xf4);
    void* sub64 = nullptr;
    u32 list_ptr = 0u;
    bool has_contact = false;
    if (body != nullptr) {
        sub64 = detail::readPtr(body, 0x64);
        if (sub64 != nullptr) {
            list_ptr = detail::readField<u32>(sub64, 0x8);
            if (list_ptr != 0u) {
                botw::GuestLocal<BeamContactIter> check_it{};
                botw::abi::call<void>(0x034cefacu, check_it.ptr(), detail::fieldPtr(sub64, 0x34),
                                      list_ptr);
                has_contact = static_cast<u32>((*check_it)[0]) != static_cast<u32>((*check_it)[2]);
            }
        }
    }

    if (has_contact) {
        void* const cur_sub64 = detail::readPtr(body, 0x64);
        if (cur_sub64 != nullptr) {
            const u32 cur_list = detail::readField<u32>(cur_sub64, 0x8);
            if (cur_list != 0u) {
                botw::GuestLocal<BeamContactIter> inner_check{};
                botw::abi::call<void>(0x034cefacu, inner_check.ptr(),
                                      detail::fieldPtr(cur_sub64, 0x34), cur_list);
                if (static_cast<u32>((*inner_check)[0]) != static_cast<u32>((*inner_check)[2])) {
                    botw::GuestLocal<BeamContactIter> it{};
                    botw::GuestLocal<BeamContactIter> end{};
                    botw::abi::call<void>(0x034cefacu, it.ptr(), detail::fieldPtr(cur_sub64, 0x34),
                                          cur_list);
                    botw::abi::call<void>(0x034cf0b4u, end.ptr(), detail::fieldPtr(cur_sub64, 0x34),
                                          cur_list, 1u);
                    if (static_cast<u32>((*it)[0]) != static_cast<u32>((*end)[0])) {
                        botw::GuestLocal<std::array<be<u32>, 4>> out_pos{};
                        botw::abi::call<void>(0x034cf17cu, it.ptr(), out_pos.ptr(), 0u);
                    }
                }
            }
        }

        void* const other =
            botw::abi::call<void*>(0x037a7f44u, detail::ptrOf(mActor),
                                   detail::globalPtr(0x100684f4u), detail::globalPtr(0x100684ecu));
        if (other == nullptr)
            return true;
        void* const other_sub64 = detail::readPtr(other, 0x64);
        if (other_sub64 == nullptr)
            return true;
        const u32 other_list = detail::readField<u32>(other_sub64, 0x8);
        if (other_list == 0u)
            return true;
        botw::GuestLocal<BeamContactIter> other_it{};
        botw::abi::call<void>(0x034cefacu, other_it.ptr(), detail::fieldPtr(other_sub64, 0x34),
                              other_list);
        return static_cast<u32>((*other_it)[0]) == static_cast<u32>((*other_it)[2]);
    }

    botw::GuestLocal<sead::Vector3f> actor_pos{};
    detail::writeField<u32>(actor_pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(actor_pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(actor_pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));

    botw::GuestLocal<sead::Vector3f> target_pos{};
    botw::abi::call<void>(0x0379864cu, actor, target_pos.ptr());
    const f32 dist_sq = botw::abi::call<f32>(0x03c6fcc8u, target_pos.ptr(), actor_pos.ptr());

    void* const sub39c = detail::readPtr(actor, 0x39c);
    void* const holder = detail::readPtr(sub39c, 0x78);
    const u32 count = detail::readField<u32>(holder, 0x240);
    void* arr = detail::readPtr(holder, 0x244);
    if (count > 8u)
        arr = detail::fieldPtr(arr, 0x20);
    void* const entry = detail::readPtr(arr, 0x0);
    const f32 range = detail::readField<f32>(entry, 0x5c);
    if (dist_sq < static_cast<f32>(range * range))
        return false;
    return true;
}

void GuardianMiniBeamMove::loadParams_() {
    botw::abi::call<void>(0x021115a8u, this); // uking::action::BeamMove::loadParams_
    getStaticParam(&mReboundDeccel_s, "ReboundDeccel");
}

bool GuardianMiniBeamMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104892a8u, 0x104892a4u, 0x1006848cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487958u, 0x10487954u, 0x1006847cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006846cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006845cu>>(type);
}

void GuardianMiniBeamMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02110b50u, this, params);
    detail::writeField<u32>(this, 0x58, static_cast<u32>(0u));
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        botw::abi::call<void>(0x0226ee18u, this);
        return;
    }
    botw::abi::call<void>(0x0348cfa4u, val_1, 0.0f);
    botw::abi::call<void>(0x0226ee18u, this);
}

void GuardianMiniBeamMove::calc_() {
    if (botw::abi::call<u32>(0x02111a04u, this) != 0u)
        return;

    if (botw::abi::call<u32>(0x02c19940u, detail::ptrOf(mActor)) != 0u) {
        void* const atk = botw::abi::call<void*>(0x02c19904u, detail::ptrOf(mActor), 0u);
        const u32 flags = detail::readField<u32>(atk, 0x18);
        if ((flags & 2u) != 0u || (flags & 8u) != 0u) {
            detail::vcallAt<void>(this, 0x0c, 0x10c);
            botw::abi::call<void>(0x0226efbcu, this);
            return;
        }
        detail::vcallAt<void>(this, 0x0c, 0x124);
        return;
    }

    if (botw::abi::call<u32>(0x0226eff0u, this) != 0u)
        return;

    botw::abi::call<void>(0x02110e1cu, this);
    botw::abi::call<void>(0x0226f2a0u, this);

    if (static_cast<u32>(mState58) == 0u) {
        void* actor = detail::ptrOf(mActor);
        const f32 spd = detail::readGlobal<f32>(0x10068504u);
        if (void* const body = detail::readPtr(actor, 0xf4); body != nullptr) {
            botw::abi::call<void>(0x03489708u, body, detail::globalPtr(0x10549dd0u), spd);
            actor = detail::ptrOf(mActor);
        }
        void* const other = botw::abi::call<void*>(
            0x037a7f44u, actor, detail::globalPtr(0x10068528u), detail::globalPtr(0x10068520u));
        if (other != nullptr)
            botw::abi::call<void>(0x03489708u, other, detail::globalPtr(0x10549dd0u), spd);
        mState58 = 1u;
    }
}

void GuardianMiniBeamMove::leave_() {
    botw::GuestLocal<sead::Vector3f> pos{};
    bool has_pos = false;

    if (botw::abi::call<u32>(0x02c19940u, detail::ptrOf(mActor)) != 0u) {
        void* const atk = botw::abi::call<void*>(0x02c19904u, detail::ptrOf(mActor), 0u);
        if (atk != nullptr) {
            detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(atk, 0x0));
            detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(atk, 0x4));
            detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(atk, 0x8));
            has_pos = true;
        }
    }

    if (!has_pos) {
        void* const body = detail::readPtr(detail::ptrOf(mActor), 0xf4);
        if (body != nullptr) {
            void* const sub64 = detail::readPtr(body, 0x64);
            if (sub64 != nullptr) {
                const u32 list_ptr = detail::readField<u32>(sub64, 0x8);
                if (list_ptr != 0u) {
                    botw::GuestLocal<BeamContactIter> check_a{};
                    botw::abi::call<void>(0x034cefacu, check_a.ptr(), detail::fieldPtr(sub64, 0x34),
                                          list_ptr);
                    if (static_cast<u32>((*check_a)[0]) != static_cast<u32>((*check_a)[2])) {
                        void* const cur_sub64 = detail::readPtr(body, 0x64);
                        if (cur_sub64 != nullptr) {
                            const u32 cur_list = detail::readField<u32>(cur_sub64, 0x8);
                            if (cur_list != 0u) {
                                botw::GuestLocal<BeamContactIter> check_b{};
                                botw::abi::call<void>(0x034cefacu, check_b.ptr(),
                                                      detail::fieldPtr(cur_sub64, 0x34), cur_list);
                                if (static_cast<u32>((*check_b)[0]) !=
                                    static_cast<u32>((*check_b)[2])) {
                                    botw::GuestLocal<BeamContactIter> it{};
                                    botw::GuestLocal<BeamContactIter> end{};
                                    botw::abi::call<void>(0x034cefacu, it.ptr(),
                                                          detail::fieldPtr(cur_sub64, 0x34),
                                                          cur_list);
                                    botw::abi::call<void>(0x034cf0b4u, end.ptr(),
                                                          detail::fieldPtr(cur_sub64, 0x34),
                                                          cur_list, 1u);
                                    if (static_cast<u32>((*it)[0]) != static_cast<u32>((*end)[0])) {
                                        botw::abi::call<void>(0x034cf17cu, it.ptr(), pos.ptr(), 0u);
                                        has_pos = true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (has_pos) {
        botw::GuestLocal<BeamMatrix34> mtx{};
        void* actor = detail::ptrOf(mActor);
        void* const body = detail::readPtr(actor, 0xf4);
        const f32 spd = detail::readGlobal<f32>(0x10068504u);
        if (body != nullptr) {
            botw::abi::call<void>(0x03488a30u, body, mtx.ptr());
            detail::writeField<u32>(mtx.ptr(), 0x0c, detail::readField<u32>(pos.ptr(), 0x0));
            detail::writeField<u32>(mtx.ptr(), 0x1c, detail::readField<u32>(pos.ptr(), 0x4));
            detail::writeField<u32>(mtx.ptr(), 0x2c, detail::readField<u32>(pos.ptr(), 0x8));
            botw::abi::call<void>(0x03489a80u, body, mtx.ptr(), spd);
            actor = detail::ptrOf(mActor);
        }
        void* const other = botw::abi::call<void*>(
            0x037a7f44u, actor, detail::globalPtr(0x10068534u), detail::globalPtr(0x1006852cu));
        if (other != nullptr)
            botw::abi::call<void>(0x03489a80u, other, mtx.ptr(), spd);
    }

    botw::abi::call<void>(0x0226ee8cu, this);
    botw::abi::call<void>(0x021115a4u, this);
}

BOTW_EXPORT(0x0226ebc4, &GuardianMiniBeamMove::isFinished);
BOTW_EXPORT(0x0226ee34, &GuardianMiniBeamMove::enter_);
BOTW_EXPORT(0x0226f444, &GuardianMiniBeamMove::calc_);
BOTW_EXPORT(0x0226f5d0, &GuardianMiniBeamMove::leave_);
BOTW_EXPORT(0x0226f7e4, &GuardianMiniBeamMove::loadParams_);

BOTW_EXPORT(0x0226eb70, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021108f0u>);
BOTW_EXPORT(0x0226f940, &GuardianMiniBeamMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
