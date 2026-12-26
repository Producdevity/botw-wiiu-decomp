// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalASPlayWithLegTurn.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool AnimalASPlayWithLegTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104873c0u, 0x104873bcu, 0x10016ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x10016fe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10016fd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10016fc0u>>(type);
}

bool AnimalASPlayWithLegTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021e7c74u, this, heap);
}

void AnimalASPlayWithLegTurn::loadParams_() {
    botw::abi::call<void>(0x021e810cu, this);
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRotAccRatio_s, "RotAccRatio");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void AnimalASPlayWithLegTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x124, static_cast<u8>(0u));
    botw::abi::call<void>(0x020c1da4u, this);
    botw::abi::call<void>(0x021e7c7cu, this, params);
}

void AnimalASPlayWithLegTurn::calc_() {
    botw::abi::call<void>(0x020c1da4u, this);
    botw::abi::call<void>(0x021e7facu, this);

    if (botw::abi::call<u32>(0x02953444u, detail::ptrOf(mActor), 0x29u, 0u, 0u, 0u) != 0u) {
        botw::abi::call<void>(0x02b39830u, detail::fieldPtr(this, 0x44));
        const u8 flags = detail::readField<u8>(this, 0x124);
        detail::writeField<u8>(this, 0x124, static_cast<u8>(flags & 0xfcu));
    }

    botw::GuestLocal<sead::SafeString> str(sead::SafeString::fromGuestAddr(0x10263a00u));
    if (botw::abi::call<u32>(0x02953354u, detail::ptrOf(mActor), 0x29u, str.ptr(), 0u, 0u) != 0u) {
        const u8 nul = detail::readGlobal<u8>(0x10263a00u);
        const u8 flags = detail::readField<u8>(this, 0x124);
        if (static_cast<u8>(*str->cstr()) == nul) {
            detail::writeField<u8>(this, 0x124, static_cast<u8>(flags | 2u));
            detail::writeField<f32>(this, 0x12c,
                                    detail::readField<f32>(detail::ptrOf(mActor), 0x26c));
        } else {
            detail::writeField<u8>(this, 0x124, static_cast<u8>(flags | 1u));
            botw::abi::call<void>(0x02b397a0u, detail::fieldPtr(this, 0x44), str.ptr());
            botw::abi::call<void>(0x02b3986cu, detail::fieldPtr(this, 0x44), str.ptr());
        }
    }

    const u8 flags = detail::readField<u8>(this, 0x124);
    if ((flags & 1u) != 0u) {
        botw::abi::call<void>(0x02b39a88u, detail::fieldPtr(this, 0x44));
        botw::abi::call<void>(0x02b39a9cu, detail::fieldPtr(this, 0x44),
                              detail::ptrOf(mTargetPos_d),
                              static_cast<f32>(*detail::ptrOf(mRotRatio_s)),
                              static_cast<f32>(*detail::ptrOf(mRotSpeed_s)),
                              static_cast<f32>(*detail::ptrOf(mRotAccRatio_s)));
        return;
    }

    void* actor = detail::ptrOf(mActor);
    void* model = detail::readPtr(actor, 0x394);
    void* unk_a = botw::abi::call<void*>(0x037966a8u, actor);
    void* unk_b = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424);
    if (model == nullptr || unk_a == nullptr || unk_b == nullptr) {
        detail::setFailed(this);
        return;
    }

    if (((detail::readField<u8>(this, 0x124) >> 1) & 1u) == 0u) {
        botw::abi::call<void>(0x03309c1cu, unk_b, model, unk_a);
        return;
    }

    botw::abi::call<void>(0x033099e0u, model, unk_a, detail::readGlobal<f32>(0x10017010u));
    botw::abi::call<void>(0x020c1ff4u, this, unk_a);
}

void AnimalASPlayWithLegTurn::leave_() {
    botw::abi::call<void>(0x02b39830u, detail::fieldPtr(this, 0x44));
    botw::abi::call<void>(0x021e8108u, this);
}

BOTW_EXPORT(0x020c1fa8, &AnimalASPlayWithLegTurn::enter_);
BOTW_EXPORT(0x020c21fc, &AnimalASPlayWithLegTurn::calc_);
BOTW_EXPORT(0x020c240c, &AnimalASPlayWithLegTurn::leave_);
BOTW_EXPORT(0x020c2444, &AnimalASPlayWithLegTurn::loadParams_);
BOTW_EXPORT(0x020c1da0, &AnimalASPlayWithLegTurn::init_);
BOTW_EXPORT(0x020c28d8, &AnimalASPlayWithLegTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
