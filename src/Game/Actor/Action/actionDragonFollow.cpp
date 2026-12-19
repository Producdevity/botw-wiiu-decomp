// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonFollow.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

DragonFollow* DragonFollow::construct(DragonFollow* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<DragonFollow*>(detail::allocObject(0x90cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x020678f4u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100340d8u);

    detail::writeGuestPtr(self, 0x7d4, 0x10263a00u);
    detail::writeGuestPtr(self, 0x7d8, 0x10263910u);

    detail::writeGuestPtr(self, 0x7fc, 0x10034058u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x7dc));
    detail::writeField<u32>(self, 0x7e8, 0xffffffffu);
    detail::writeField<u32>(self, 0x7ec, 0xffffffffu);
    detail::writeField<u32>(self, 0x7f0, 0u);
    detail::writeField<u32>(self, 0x7f4, 0u);
    detail::writeField<u8>(self, 0x7f8, 0u);
    detail::writeGuestPtr(self, 0x7fc, 0x101ad090u);

    detail::writeField<u32>(self, 0x800, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x804));
    detail::writeGuestPtr(self, 0x810, 0x10263a00u);
    detail::writeGuestPtr(self, 0x814, 0x10263910u);
    detail::writeField<u8>(self, 0x884, 0u);

    botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0x888));
    detail::writeField<u32>(self, 0x8f8, 3u);
    detail::writeField<u32>(self, 0x8fc, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x900, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x904, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x908, 0u);
    return self;
}

bool DragonFollow::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487fa0u, 0x10487f9cu, 0x10034088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d58u, 0x10486d54u, 0x10034078u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10034048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10034038u>>(type);
}

void DragonFollow::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02067bd8u, this, params);
}

void DragonFollow::loadParams_() {
    botw::abi::call<void>(0x020680acu, this);
    getStaticParam(&mDungeonName_s, "DungeonName");
}

bool DragonFollow::init_(sead::Heap* heap) {
    (void)heap;
    u32 res_1 = botw::abi::call<u32>(0x02067bb8u, this);
    if (res_1 != 0) {
        botw::abi::call<void>(0x02068608u, this, 0u);
        botw::abi::call<void>(0x0216a444u, this);
        return true;
    }
    return false;
}

void DragonFollow::leave_() {
    botw::abi::call<void>(0x020680a8u, this);
    botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x0216a180, &DragonFollow::construct);
BOTW_EXPORT(0x0216a5f4, &DragonFollow::init_);
BOTW_EXPORT(0x0216a924, &DragonFollow::leave_);
BOTW_EXPORT(0x0216a95c, &DragonFollow::loadParams_);
BOTW_EXPORT(0x0216a658, &DragonFollow::enter_);
BOTW_EXPORT(0x0216ae88, &DragonFollow::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
