// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCNameHorse.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

bool NPCNameHorse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d80u, 0x10489d84u, 0x100847c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100847b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100847a4u>>(type);
}

void NPCNameHorse::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
    detail::writeField<u32>(this, 0x14, static_cast<u32>(0xffffffffu));
    detail::writeField<u8>(this, 0x11, static_cast<u8>(0u));
}

void NPCNameHorse::calc_() {
    const f32 rate = detail::readGlobal<f32>(0x10084814u);
    botw::GuestLocal<sead::Vector3f> neg_ey;
    neg_ey->x = -detail::readGlobal<f32>(0x10549de8u);
    neg_ey->y = -detail::readGlobal<f32>(0x10549decu);
    neg_ey->z = -detail::readGlobal<f32>(0x10549df0u);
    void* actor = detail::ptrOf(mActor);
    botw::abi::call<void>(0x02b74230u, actor, neg_ey.ptr(), rate);
    botw::abi::call<void>(0x02b746c0u, actor, rate);

    void* ui_sub = detail::readGlobalPtr(0x10469a78u);
    if (!ui_sub)
        return;

    void* input_state = botw::abi::call<void*>(0x037d97e4u);
    if (detail::readField<u8>(this, 0x10) == 0u) {
        const s32 state = detail::readField<s32>(this, 0x14);
        if (state == -1) {
            if ((detail::readField<u32>(input_state, 0) & 3u) == 0u)
                return;
            detail::writeField<s32>(this, 0x14, 1);
            if (botw::abi::call<s32>(0x02e25ab0u, detail::readGlobalPtr(0x10467bccu), 0) != 0)
                detail::writeField<s32>(this, 0x14, 2);
            return;
        }
        if (state == 2) {
            if (void* screen =
                    dynamicCastUiScreen<void, 0x10489d78u, 0x10489d7cu, 0x10084804u>(0x4fu)) {
                detail::vcallAt<void>(screen, 0x0c, 0x4d4, 1u, 1u);
                detail::writeField<u8>(this, 0x10, static_cast<u8>(1u));
                detail::writeField<s32>(this, 0x14, -1);
            }
            return;
        }
        if (state == 1) {
            if (botw::abi::call<s32>(0x02e25ab0u, detail::readGlobalPtr(0x10467bccu), 0) != 0)
                detail::writeField<s32>(this, 0x14, 2);
            return;
        }
        return;
    }

    if (botw::abi::call<u32>(0x02ec9aa4u, ui_sub) == 0u) {
        if (detail::readField<s32>(ui_sub, 0x48) == 0) {
            if (void* screen =
                    dynamicCastUiScreen<void, 0x10489d78u, 0x10489d7cu, 0x10084804u>(0x4fu)) {
                botw::abi::call<void>(0x02fa5b04u, screen, 0xffffffffu);
            }
            if (detail::readField<u8>(this, 0x11) != 0u)
                setFinished();
            else
                setFailed();
        }
        return;
    }

    if (botw::abi::call<u32>(0x02ec99e0u, ui_sub) != 0u ||
        (botw::abi::call<u32>(0x02ec9aa4u, ui_sub) != 0u &&
         detail::readField<u8>(ui_sub, 0x50) == 0u &&
         (detail::readField<u32>(input_state, 0) & 0x400u) != 0u)) {
        void* screen = dynamicCastUiScreen<void, 0x10489d78u, 0x10489d7cu, 0x10084804u>(0x4fu);
        botw::abi::call<void>(0x02ec9aecu, ui_sub);
        if (screen) {
            detail::vcallAt<void>(screen, 0x0c, 0x34, 0xffffffffu);
            detail::writeField<u8>(this, 0x11, static_cast<u8>(1u));
            if (botw::abi::call<u32>(0x02ec99e0u, ui_sub) == 0u) {
                botw::GuestLocal<sead::SafeString> se_name(
                    botw::global_ptr_at<const char, 0x10084818u>());
                botw::abi::call<void>(0x0359bd24u, se_name.ptr(), 0u);
            }
        }
        return;
    }

    if (botw::abi::call<u32>(0x02ec9a38u, ui_sub) != 0u ||
        (botw::abi::call<u32>(0x02ec9aa4u, ui_sub) != 0u &&
         detail::readField<u8>(ui_sub, 0x50) != 0u &&
         (detail::readField<u32>(input_state, 0) & 2u) != 0u)) {
        if (void* screen =
                dynamicCastUiScreen<void, 0x10489d78u, 0x10489d7cu, 0x10084804u>(0x4fu)) {
            detail::vcallAt<void>(screen, 0x0c, 0x34, 0xffffffffu);
            detail::writeField<u8>(this, 0x11, static_cast<u8>(0u));
            if (botw::abi::call<u32>(0x02ec9a38u, ui_sub) == 0u) {
                botw::GuestLocal<sead::SafeString> se_name(
                    botw::global_ptr_at<const char, 0x10084818u>());
                botw::abi::call<void>(0x0359bd24u, se_name.ptr(), 0u);
            }
        }
    }
}

BOTW_EXPORT(0x0231b01c, &NPCNameHorse::enter_);
BOTW_EXPORT(0x0231b034, &NPCNameHorse::calc_);
BOTW_EXPORT(0x0231afc8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231b814, &NPCNameHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
