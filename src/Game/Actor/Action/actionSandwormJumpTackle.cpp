// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwormJumpTackle.h"

#include <array>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

SandwormJumpTackle* SandwormJumpTackle::construct(SandwormJumpTackle* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<SandwormJumpTackle*>(detail::allocObject(0xd0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x022beffcu, self, arg);
    detail::setVtable(self, 0x0c, 0x10097bbcu);

    detail::writeField<u32>(self, 0x5c, 0u);
    detail::writeField<u32>(self, 0x60, 0u);
    detail::writeGuestPtr(self, 0x64, 0x10263a00u);
    detail::writeGuestPtr(self, 0x68, 0x10263910u);
    detail::writeField<u32>(self, 0x6c, 0u);

    detail::writeField<u32>(self, 0x70, detail::readField<u32>(self, 0x0));
    detail::writeField<u32>(self, 0x74, 0u);
    detail::writeField<u32>(self, 0x78, 0u);
    detail::writeField<u32>(self, 0x7c, 0u);
    botw::abi::call<void>(0x0308ea24u, detail::fieldPtr(self, 0x74), 2,
                          detail::fieldPtr(self, 0x80));

    const u32 init_val = detail::readGlobal<u32>(0x10097b50u);
    detail::writeField<u32>(self, 0x88, init_val);
    detail::writeField<u32>(self, 0x90, init_val);
    detail::writeField<u32>(self, 0x8c, init_val);

    detail::writeField<u32>(self, 0x98, 0u);
    detail::writeField<u8>(self, 0x9c, static_cast<u8>(0u));
    detail::writeField<u8>(self, 0x94, static_cast<u8>(0u));
    botw::abi::call<void>(0x039886b4u, detail::fieldPtr(self, 0xa0));

    detail::writeField<u32>(self, 0xc4, 0u);
    detail::writeField<u32>(self, 0xc8, 0u);
    detail::writeField<u32>(self, 0xc0, 0u);
    detail::writeField<u32>(self, 0xcc, 0u);
    return self;
}

void SandwormJumpTackle::loadParams_() {
    botw::abi::call<void>(0x022bf6d8u, this); // uking::action::JumpTackle::loadParams_
    getStaticParam(&mPosReduceRate_s, "PosReduceRate");
    getStaticParam(&mGravityScale_s, "GravityScale");
    getStaticParam(&mAtkColName_s, "AtkColName");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool SandwormJumpTackle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a3ccu, 0x1048a3d0u, 0x10097b40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489024u, 0x10489028u, 0x10097ae0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10097aa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10097a98u>>(type);
}

bool SandwormJumpTackle::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x022bf118u, this, heap);
    if (res_1 == 0) {
        return false;
    }
    u32 res_2 = botw::abi::call<u32>(0x02b534e4u, detail::fieldPtr(this, 0x70), heap);
    if (res_2 != 0) {
        return true;
    }
    return false;
}

void SandwormJumpTackle::calc_() {
    void* actor = detail::ptrOf(mActor);
    const f32 threshold = detail::readGlobal<f32>(0x10097b50u);
    void* as_list = detail::readPtr(actor, 0x394);
    const u32 state = detail::readField<u32>(this, 0x98);

    if (state == 0u) {
        if (detail::readField<f32>(actor, 0x260) > threshold)
            detail::writeField<u32>(this, 0x98, 1u);
        botw::abi::call<void>(0x02394c98u, this);
    } else if (state == 1u) {
        botw::abi::call<void>(0x02394c98u, this);
        if (detail::readField<f32>(actor, 0x260) < threshold) {
            if (void* body = botw::abi::call<void*>(0x037966a8u, actor)) {
                const f32 scale = detail::readGlobal<f32>(0x10097b6cu);
                botw::GuestLocal<sead::Vector3f> scaled_vel{};
                scaled_vel->x = detail::readField<f32>(body, 0x40) * scale;
                scaled_vel->y = detail::readField<f32>(body, 0x44) * scale;
                scaled_vel->z = detail::readField<f32>(body, 0x48) * scale;
                botw::abi::call<void>(0x0344a2fcu, body, scaled_vel.ptr());
            }
            botw::abi::call<void>(0x02b541acu, actor, 0u, 8u);
            detail::writeField<u32>(this, 0x98, 2u);
        }
    } else if (state == 2u && detail::readField<u8>(this, 0x9c) == 0u) {
        const s16 idx0 = detail::readField<s16>(this, 0xa0);
        if (idx0 != -1) {
            const s16 idx1 = detail::readField<s16>(this, 0xa2);
            if (idx1 != -1) {
                if (void* sub330 = detail::readPtr(actor, 0x330)) {
                    const u32 count = detail::readField<u32>(sub330, 0x1c);
                    void* entry_ptr = nullptr;
                    if (static_cast<u32>(static_cast<s32>(idx0)) < count) {
                        void* entries = detail::readPtr(sub330, 0x24);
                        entry_ptr = detail::readPtr(
                            entries,
                            static_cast<s32>(static_cast<u32>(static_cast<s32>(idx0)) * 4u));
                    }
                    void* bone_obj = detail::readPtr(entry_ptr, 0x0);
                    botw::GuestLocal<std::array<u8, 0x30u>> mat_buf{};
                    detail::vcallAt<void>(bone_obj, 0x74, 0x74, mat_buf.ptr(),
                                          static_cast<s32>(idx1));
                    const f32 mat_y = detail::readField<f32>(mat_buf.ptr(), 0x1c);

                    botw::GuestLocal<sead::Vector3f> pos{};
                    detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
                    detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
                    detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));

                    botw::GuestLocal<be<f32>> ground_y{};
                    if (botw::abi::call<u32>(0x02b636b4u, ground_y.ptr(), pos.ptr()) != 0u &&
                        mat_y - static_cast<f32>(*ground_y) <
                            detail::readGlobal<f32>(0x10097b68u)) {
                        detail::writeField<u8>(this, 0x9c, static_cast<u8>(1u));
                        if (detail::readGlobal<u32>(0x10488d50u) == 0u) {
                            detail::writeGlobal<u32>(0x10488d50u, 1u);
                            detail::writeGlobal<u32>(0x1048a3b0u, 0x10097b30u);
                        }
                        if (detail::vcallAt<u32>(actor, 0xe8, 0x0c,
                                                 botw::global_ptr_at<u8, 0x1048a3b0u>()) != 0u &&
                            actor != nullptr) {
                            detail::writeField<u32>(actor, 0xf94, 2u);
                        }
                    }
                }
            }
        }
    }

    if (as_list != nullptr && botw::abi::call<u32>(0x03794838u, this, 0u, 0u) == 0u) {
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf{};
        detail::writeField<u32>(pmf.ptr(), 0x0, detail::readGlobal<u32>(0x10097a90u));
        detail::writeField<u32>(pmf.ptr(), 0x4, detail::readGlobal<u32>(0x10097a94u));
        if (botw::abi::call<u32>(0x0370f324u, as_list, 0x2fu, 0u, 0u, 0u, pmf.ptr(), 1u) != 0u) {
            botw::GuestLocal<sead::Vector3f> gravity{};
            botw::abi::call<void>(0x02b6659cu, gravity.ptr(), actor);
            if (void* body = botw::abi::call<void*>(0x037966a8u, actor)) {
                const f32 rate = detail::readField<f32>(detail::ptrOf(mPosReduceRate_s), 0x0);
                botw::abi::call<void>(0x02b73a54u, body, rate);
            }
        }
    }

    botw::abi::call<void>(0x022bf578u, this);
}

bool SandwormJumpTackle::handleAck_(const ksys::MessageAck* ack) {
    u32 size = detail::readField<u32>(this, 0x74);
    u32 idx = 0u;
    if (static_cast<s32>(size) > 0) {
        s32 byte_off = 0;
        s32 rem = static_cast<s32>(size);
        while (true) {
            void* elem = nullptr;
            if (idx < size)
                elem = detail::readPtr(detail::readPtr(this, 0x7c), byte_off);
            if (botw::abi::call<u32>(0x02b7d3f0u, elem, ack) != 0u) {
                if (detail::readField<u8>(this, 0x94) != 0u) {
                    void* matched = nullptr;
                    if (idx < detail::readField<u32>(this, 0x74))
                        matched = detail::readPtr(detail::readPtr(this, 0x7c), byte_off);
                    if (detail::readField<s32>(matched, 0x38) == 2) {
                        detail::writeField<u8>(this, 0x94, static_cast<u8>(0u));
                        void* actor = detail::ptrOf(mActor);
                        botw::abi::call<void>(0x02b54c68u, actor, detail::fieldPtr(this, 0xc0));
                        return true;
                    }
                    if (botw::abi::call<u32>(0x02b53d48u, detail::fieldPtr(this, 0x70)) == 0u) {
                        detail::writeField<u8>(this, 0x94, static_cast<u8>(0u));
                        void* actor = detail::ptrOf(mActor);
                        botw::abi::call<void>(0x02b54c90u, actor, detail::fieldPtr(this, 0xc0));
                    }
                }
                return true;
            }
            --rem;
            ++idx;
            byte_off += 4;
            if (rem == 0)
                break;
            size = detail::readField<u32>(this, 0x74);
        }
    }
    return false;
}

BOTW_EXPORT(0x023947c8, &SandwormJumpTackle::construct);
BOTW_EXPORT(0x02394a14, &SandwormJumpTackle::init_);
BOTW_EXPORT(0x02394da4, &SandwormJumpTackle::calc_);
BOTW_EXPORT(0x0239517c, &SandwormJumpTackle::loadParams_);
BOTW_EXPORT(0x023953c8, &SandwormJumpTackle::handleAck_);

BOTW_EXPORT(0x02395a0c, &SandwormJumpTackle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
