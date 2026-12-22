// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreeze.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

[[maybe_unused]] bool checkFreezeDynamicCast(const void* obj, s32 vptr_off, u32 guard_addr,
                                             u32 type_addr, u32 parent_addr) {
    if (detail::readGlobal<u32>(guard_addr) == 0u) {
        detail::writeGlobal<u32>(guard_addr, 1u);
        detail::writeGlobal<u32>(type_addr, parent_addr);
    }
    if (obj == nullptr)
        return false;
    return detail::vcallAt<u32>(obj, vptr_off, 0x0c, detail::globalPtr(type_addr)) != 0u;
}

} // namespace

void Freeze::destroy(Freeze* self, u32 flags) {
    if (!self)
        return;

    detail::writeField<u32>(self, 0x0c, 0x1005d23cu);
    void* holder = detail::readPtr(self, 0x38);
    if (holder != nullptr) {
        void* obj = detail::readPtr(holder, 0x00);
        using TargetTypeNode =
            sead::RuntimeTypeInfo::TypeNode<0x10487b54u, 0x10488774u, 0x1005d1ccu>;
        const auto* target_type = TargetTypeNode::get();
        if (obj != nullptr && detail::vcallAt<u32>(obj, 0x00, 0x0c, target_type) != 0u) {
            s32 ref_count = detail::readField<s32>(obj, 0x80);
            if (ref_count > 0) {
                --ref_count;
                detail::writeField<s32>(obj, 0x80, ref_count);
                if (ref_count <= 0) {
                    detail::writeField<u32>(holder, 0x00, 0u);
                    detail::vcallAt<void>(obj, 0x00, 0x1c, 3u);
                }
            }
        }
        detail::writeField<u32>(self, 0x38, 0u);
    }

    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x1c), 2u);
    botw::abi::call<void>(0x030eb73cu, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        detail::freeObject(self);
}

bool Freeze::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b40u, 0x10487b44u, 0x1005d13cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1005d11cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1005d10cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005d0fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005d0ecu>>(type);
}

void Freeze::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::writeField<u8>(this, 0x3c, 0u);
    botw::abi::call<void>(0x023fe95cu, this, params);

    void* actor = detail::ptrOf(mActor);
    void* as_list = detail::readPtr(actor, 0x394);
    if (as_list != nullptr) {
        botw::GuestLocal<sead::SafeString> bone_name(detail::globalPtr<const char>(0x10263a00u));
        if (botw::abi::call<u32>(0x029534d8u, actor, 40u, bone_name.ptr(), 0u, 0u) != 0u) {
            botw::GuestLocal<be<u32>> bone_idx(0u);
            if (botw::abi::call<u32>(0x030b3e18u, bone_idx.ptr(), bone_name.ptr(), -1) != 0u) {
                botw::abi::call<void>(0x0294d96cu, detail::ptrOf(mActor),
                                      detail::globalPtr(0x10549dd0u), static_cast<u32>(*bone_idx),
                                      0u, 0u, 0u, 0u);
            }
        }
        botw::abi::call<void>(0x0370e53cu, as_list, detail::readGlobal<f32>(0x1005d1e8u));
        void* actor1 = detail::ptrOf(mActor);
        if (checkFreezeDynamicCast(actor1, 0xe8, 0x104867bcu, 0x104867b8u, 0x1005d16cu)) {
            if (((detail::readField<u32>(actor1, 0xa0c) >> 20) & 1u) != 0u) {
                if (detail::readField<s16>(as_list, 12) == -1 ||
                    detail::readField<s16>(as_list, 14) == -1) {
                    botw::abi::call<void>(0x0370e85cu, as_list, &mTransBoneKey_s);
                    detail::writeField<u8>(this, 0x3c, 1u);
                }
            }
        }
    }

    void* actor2 = detail::ptrOf(mActor);
    if (checkFreezeDynamicCast(actor2, 0xe8, 0x104867bcu, 0x104867b8u, 0x1005d16cu)) {
        detail::writeField<u32>(actor2, 0xa0c, detail::readField<u32>(actor2, 0xa0c) | 0x00200000u);
    }

    if (void* sub3a0 = detail::readPtr(detail::ptrOf(mActor), 0x3a0); sub3a0 != nullptr) {
        detail::writeField<u32>(sub3a0, 0x10, detail::readField<u32>(sub3a0, 0x10) | 0x00020000u);
    }
    if (void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); phys != nullptr) {
        botw::abi::call<void>(0x0344f228u, phys, 1u);
    }
    if (void* sub398 = detail::readPtr(detail::ptrOf(mActor), 0x398); sub398 != nullptr) {
        detail::writeField<u32>(sub398, 0x90, detail::readField<u32>(sub398, 0x90) | 0x800u);
    }
    if (void* sub3b4 = detail::readPtr(detail::ptrOf(mActor), 0x3b4); sub3b4 != nullptr) {
        botw::abi::call<void>(0x031855dcu, sub3b4);
    }

    detail::writeField<u8>(this, 0x18, 1u);
    if (detail::readBool(*detail::ptrOf(mIsChangeInAir_s))) {
        void* phys2 = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
        botw::GuestLocal<be<u32>> one(1u);
        botw::abi::call<void>(0x02b61634u, detail::fieldPtr(this, 0x1c), phys2, one.ptr());
    }

    void* unit_ptr = detail::readPtr(detail::readPtr(this, 0x38), 0);
    if (checkFreezeDynamicCast(unit_ptr, 0x00, 0x10487b54u, 0x10488774u, 0x1005d1ccu)) {
        if (void* adj = detail::fieldPtr(unit_ptr, 4); adj != nullptr) {
            if (detail::readField<s32>(adj, 0x78) <= 0) {
                botw::abi::call<void>(0x0379888cu, detail::ptrOf(mActor), adj, 0u);
            }
            detail::writeField<s32>(adj, 0x78, detail::readField<s32>(adj, 0x78) + 1);
        }
    }
    botw::abi::call<void>(0x0294efccu, detail::ptrOf(mActor), 2u, 1u);
}

void Freeze::leave_() {
    botw::abi::call<void>(0x023fec98u, this);

    auto* keep_freeze = detail::ptrOf(mIsKeepFreeze_a);
    void* actor = detail::ptrOf(mActor);
    void* as_list = detail::readPtr(actor, 0x394);
    if (detail::readBool(*keep_freeze)) {
        *keep_freeze = false;
        if (detail::readField<u8>(this, 0x3c) != 0u && as_list != nullptr) {
            botw::abi::call<void>(0x0370ea10u, as_list);
        }
    } else {
        if (checkFreezeDynamicCast(actor, 0xe8, 0x10486330u, 0x10486334u, 0x1005d15cu)) {
            detail::vcallAt<void>(actor, 0xe8, 0x4ac, 3u);
        }
        if (as_list != nullptr) {
            botw::abi::call<void>(0x0370e53cu, as_list, detail::readGlobal<f32>(0x1005d1ecu));
            if (detail::readField<u8>(this, 0x3c) != 0u) {
                botw::abi::call<void>(0x0370ea10u, as_list);
            }
        }
        if (void* sub3a0 = detail::readPtr(detail::ptrOf(mActor), 0x3a0); sub3a0 != nullptr) {
            detail::writeField<u32>(sub3a0, 0x10,
                                    detail::readField<u32>(sub3a0, 0x10) & ~0x00020000u);
        }
        void* boss_actor = detail::ptrOf(mActor);
        if (checkFreezeDynamicCast(boss_actor, 0xe8, 0x10485ce0u, 0x10485ce4u, 0x1005d14cu)) {
            if (void* sub550 = detail::readPtr(boss_actor, 0x550); sub550 != nullptr) {
                botw::abi::call<void>(0x02b0cbfcu, sub550);
            }
        }
        if (void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
            phys != nullptr) {
            botw::abi::call<void>(0x0344f228u, phys, 0u);
        }
        if (void* sub398 = detail::readPtr(detail::ptrOf(mActor), 0x398); sub398 != nullptr) {
            detail::writeField<u32>(sub398, 0x90, detail::readField<u32>(sub398, 0x90) & ~0x800u);
        }
        if (void* sub3b4 = detail::readPtr(detail::ptrOf(mActor), 0x3b4); sub3b4 != nullptr) {
            botw::abi::call<void>(0x031855ecu, sub3b4);
        }
        void* actor2 = detail::ptrOf(mActor);
        if (checkFreezeDynamicCast(actor2, 0xe8, 0x104867bcu, 0x104867b8u, 0x1005d16cu)) {
            detail::writeField<u32>(actor2, 0xa0c,
                                    detail::readField<u32>(actor2, 0xa0c) & ~0x00200000u);
        }
    }

    if (detail::readBool(*detail::ptrOf(mIsChangeInAir_s))) {
        void* phys2 = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x1c), phys2);
    }

    void* unit_ptr = detail::readPtr(detail::readPtr(this, 0x38), 0);
    if (checkFreezeDynamicCast(unit_ptr, 0x00, 0x10487b54u, 0x10488774u, 0x1005d1ccu)) {
        if (void* adj = detail::fieldPtr(unit_ptr, 4); adj != nullptr) {
            const s32 next = detail::readField<s32>(adj, 0x78) - 1;
            detail::writeField<s32>(adj, 0x78, next);
            if (next <= 0) {
                botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor), adj);
            }
        }
    }
    botw::abi::call<void>(0x0294efccu, detail::ptrOf(mActor), 2u, 0u);
}

void Freeze::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mIsChangeInAir_s, "IsChangeInAir");
    getStaticParam(&mTransBoneKey_s, "TransBoneKey");
    getAITreeVariable(&mIsKeepFreeze_a, "IsKeepFreeze");
    getAITreeVariable(&mCRBOffsetUnit_a, "CRBOffsetUnit");
}

BOTW_EXPORT(0x022319d8, &Freeze::destroy);
BOTW_EXPORT(0x02231d20, &Freeze::enter_);
BOTW_EXPORT(0x022321ec, &Freeze::leave_);
BOTW_EXPORT(0x02232a28, &Freeze::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02232514, &Freeze::loadParams_);

} // namespace uking::action
