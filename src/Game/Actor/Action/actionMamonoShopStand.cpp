// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMamonoShopStand.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

bool isSubStateNamed(const void* sub, u32 str_addr) {
    const auto* sub_str = detail::fieldPtr<const sead::SafeString>(sub, 0x50);
    botw::GuestLocal<sead::SafeString> target(sead::SafeString::fromGuestAddr(str_addr));
    return sub_str->isEqual(*target);
}

void setRigidBodiesFlag(void* actor, u32 str_addr, u32 flag_value) {
    void* arr = botw::abi::call<void*>(0x037a7ef0u, actor, detail::globalPtr<u8>(str_addr));
    if (!arr)
        return;
    s32 count = detail::readField<s32>(arr, 0x0c);
    for (s32 i = 0; i < count; ++i) {
        void* elem = nullptr;
        if (static_cast<u32>(i) < static_cast<u32>(count)) {
            void* buf = detail::readPtr(arr, 0x14);
            elem = detail::readPtr(buf, i * 4);
        }
        if (elem) {
            botw::GuestLocal<be<u32>> val(flag_value);
            botw::abi::call<void>(0x03487360u, elem, val.ptr());
            count = detail::readField<s32>(arr, 0x0c);
        }
    }
}

bool checkStandCondition(MamonoShopStand* self, void* actor, f32 radius) {
    botw::GuestLocal<sead::Vector3f> pos;
    const u32 px = detail::readField<u32>(actor, 0x204);
    const u32 py = detail::readField<u32>(actor, 0x214);
    const u32 pz = detail::readField<u32>(actor, 0x224);
    detail::writeField<u32>(pos.ptr(), 0x00, px);
    detail::writeField<u32>(pos.ptr(), 0x04, py);
    detail::writeField<u32>(pos.ptr(), 0x08, pz);
    if (botw::abi::call<u32>(0x03191d34u, pos.ptr(), radius) != 0u)
        return false;
    if (botw::abi::call<u32>(0x022f3cd0u, self) != 0u)
        return false;
    return botw::abi::call<u32>(0x022f3f6cu, self) != 0u;
}

} // namespace

bool MamonoShopStand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a44u, 0x10489a40u, 0x1007bcb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007bca8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007bc98u>>(type);
}

bool MamonoShopStand::init_(sead::Heap* heap) {
    (void)heap;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x330);
    botw::abi::call<void>(0x0398749cu, val_1, detail::fieldPtr(this, 0x10));
    return true;
}

void MamonoShopStand::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(actor, 0x54) == 1u)
        return;
    if (void* sub = detail::readPtr(actor, 0x404)) {
        if (isSubStateNamed(sub, 0x1007bcdcu) && botw::abi::call<u32>(0x022f3cd0u, this) == 0u)
            return;
    }
    void* actor_mut = detail::ptrOf(mActor);
    detail::writeField<u32>(actor_mut, 0x364, detail::readField<u32>(actor_mut, 0x364) | 0x20u);
    setRigidBodiesFlag(detail::ptrOf(mActor), 0x1007bce4u, 0x13u);
}

void MamonoShopStand::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* sub = detail::readPtr(actor, 0x404);
    if (!sub)
        return;
    if (isSubStateNamed(sub, 0x1007bcf0u)) {
        void* cur_actor = detail::ptrOf(mActor);
        if ((detail::readField<u32>(cur_actor, 0x364) & 0x20u) == 0u)
            return;
        if (checkStandCondition(this, cur_actor, static_cast<f32>(mFloat1C))) {
            void* upd_actor = detail::ptrOf(mActor);
            detail::writeField<u32>(upd_actor, 0x364,
                                    detail::readField<u32>(upd_actor, 0x364) & ~0x20u);
            setRigidBodiesFlag(detail::ptrOf(mActor), 0x1007bd08u, 8u);
        }
        return;
    }
    if (isSubStateNamed(sub, 0x1007bcf8u)) {
        if (checkStandCondition(this, detail::ptrOf(mActor), static_cast<f32>(mFloat1C)))
            botw::abi::call<void>(0x02e19ad4u, 1u, 0u);
        return;
    }
    (void)isSubStateNamed(sub, 0x1007bd00u);
}

BOTW_EXPORT(0x022f3c9c, &MamonoShopStand::init_);
BOTW_EXPORT(0x022f407c, &MamonoShopStand::calc_);
BOTW_EXPORT(0x022f3c48, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022f4518, &MamonoShopStand::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
