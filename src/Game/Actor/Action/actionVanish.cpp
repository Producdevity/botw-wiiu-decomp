// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionVanish.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Vanish::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ade4u, 0x1048ade8u, 0x100b6b7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487af8u, 0x10487afcu, 0x100b6b6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x100b6b5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100b6b4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b6b3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b6b2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b6b1cu>>(type);
}

bool Vanish::init_(sead::Heap* heap) { return botw::abi::tail_call<bool>(0x0242a610u, this, heap); }

void Vanish::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0242a618u, this, params);

    void* actor = detail::ptrOf(mActor);
    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x100b6bccu);
    }
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) != 0u) {
        detail::writeField<u32>(actor, 0xa18, 1u);
    }

    if (detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x434) != nullptr &&
        detail::readBool(*detail::ptrOf(mNoDrop_s))) {
        void* obj = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x434);
        if (detail::readGlobal<u32>(0x10486524u) == 0u) {
            detail::writeGlobal<u32>(0x10486524u, 1u);
            detail::writeGlobal<u32>(0x10486528u, 0x100b6b9cu);
        }
        if (obj != nullptr &&
            detail::vcallAt<u32>(obj, 0x04, 0x0c, detail::globalPtr(0x10486528u)) != 0u) {
            const u16 flags = detail::readField<u16>(obj, 0x08);
            detail::writeField<u16>(obj, 0x08, static_cast<u16>(flags | 1u));
        }
    }

    if (static_cast<s32>(*detail::ptrOf(mDieType_s)) >= 0) {
        void* obj = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x43c);
        if (obj != nullptr) {
            const u32 die_type = botw::abi::call<u32>(0x024453b4u, this);
            detail::writeField<u32>(obj, 0x04, die_type);
            if (die_type == 3u) {
                if (void* sub398 = detail::readPtr(detail::ptrOf(mActor), 0x398)) {
                    botw::abi::call<void>(0x0382cb74u, sub398);
                }
            }
        }
    }
}

void Vanish::leave_() { botw::abi::tail_call<void>(0x0242a694u, this); }

void Vanish::loadParams_() {
    botw::abi::call<void>(0x0242a698u, this); // base::loadParams_
    getStaticParam(&mDieType_s, "DieType");
    getStaticParam(&mNoDrop_s, "NoDrop");
}

void Vanish::calc_() { botw::abi::tail_call<void>(0x0242a690u, this); }

BOTW_EXPORT(0x02445578, &Vanish::calc_);
BOTW_EXPORT(0x024458c4, &Vanish::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024453b0, &Vanish::init_);
BOTW_EXPORT(0x024453dc, &Vanish::enter_);
BOTW_EXPORT(0x0244557c, &Vanish::leave_);
BOTW_EXPORT(0x02445580, &Vanish::loadParams_);

BOTW_EXPORT(0x024452e4, &constructActionWithPad<Vanish, 0x100b6c00u, 0x0242a57cu, 0x24u>);

} // namespace uking::action
