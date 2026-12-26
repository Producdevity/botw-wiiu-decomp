// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChemicalStayObject.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

ChemicalStayObject* ChemicalStayObject::construct(ChemicalStayObject* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<ChemicalStayObject*>(detail::allocObject(0x128u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1002bd04u);

    for (s32 off = 0x10; off < 0x34; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeField<u32>(self, 0x3c, 0u);

    for (s32 off = 0x40; off < 0x50; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 f_b98 = detail::readGlobal<u32>(0x1002bb98u);
    const u32 f_b44 = detail::readGlobal<u32>(0x1002bb44u);
    detail::writeField<u32>(self, 0x50, f_b98);
    detail::writeField<u32>(self, 0x54, f_b44);
    detail::writeField<u8>(self, 0x58, 0u);
    detail::writeField<u32>(self, 0x5c, f_b98);
    detail::writeField<u32>(self, 0x60, f_b98);
    detail::writeField<u32>(self, 0x64, f_b98);
    detail::writeField<u32>(self, 0x68, 0u);
    detail::writeField<u32>(self, 0x6c, 0u);
    detail::writeField<u8>(self, 0x70, 0u);

    for (s32 off = 0x80; off <= 0x98; off += 12) {
        detail::writeField<u32>(self, off, f_b98);
        detail::writeField<u32>(self, off + 4, f_b98);
        detail::writeField<u32>(self, off + 8, f_b98);
    }

    botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0xa4));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x114));
    detail::writeField<u32>(self, 0x120, 0u);
    detail::writeField<u32>(self, 0x124, 0u);
    return self;
}

void ChemicalStayObject::destroy(ChemicalStayObject* self, u32 flags) {
    if (!self)
        return;

    detail::writeGuestPtr(self, 0x0c, 0x1002bd04u);
    u32 buf_ea = detail::readField<u32>(self, 0x124);
    if (buf_ea != 0u) {
        s32 count = detail::readField<s32>(self, 0x120);
        for (s32 i = 0; i < count; ++i) {
            const u32 idx = static_cast<u32>(i);
            const u32 elem_ea = buf_ea + (idx < static_cast<u32>(count) ? idx * 0xcu : 0u);
            if (botw::abi::call<u32>(0x0378da88u, detail::globalPtr(elem_ea)) != 0u) {
                botw::GuestLocal<detail::LocalStorage<0xc>> acc{};
                const u32 cur_buf = detail::readField<u32>(self, 0x124);
                const u32 cur_cnt = detail::readField<u32>(self, 0x120);
                const u32 cur_elem = cur_buf + (idx < cur_cnt ? idx * 0xcu : 0u);
                const s32 actor_id = detail::readGuest<s32>(cur_elem + 4u);
                u32 acc_res = 0u;
                if (actor_id == -1) {
                    botw::abi::call<void>(0x031f9dc0u, acc.ptr(), static_cast<void*>(nullptr));
                    acc_res = botw::abi::call<u32>(0x030e1054u, acc.ptr());
                } else {
                    const u32 holder = detail::readGuest<u32>(cur_elem);
                    const u8 flag_byte = detail::readGuest<u8>(cur_elem + 8u);
                    void* lock_obj = botw::abi::call<void*>(0x0378d87cu, holder);
                    void* raw_actor =
                        botw::abi::call<void*>(0x0378d8dcu, holder, actor_id, flag_byte);
                    if (raw_actor != nullptr) {
                        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                            detail::writeGlobal<u32>(0x10485cd8u, 1u);
                            detail::writeGlobal<u32>(0x10485cdcu, 0x1002bb68u);
                        }
                        if (detail::vcallAt<u32>(raw_actor, 0xe8, 0xc,
                                                 detail::globalPtr(0x10485cdcu)) == 0u) {
                            raw_actor = nullptr;
                        }
                        botw::abi::call<void>(0x031f9dc0u, acc.ptr(), raw_actor);
                    }
                    if (lock_obj != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock_obj);
                    acc_res = botw::abi::call<u32>(0x030e1054u, acc.ptr());
                }
                if (acc_res == 0u)
                    botw::abi::call<void>(0x030e0984u, acc.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, acc.ptr(), 2u);
            }
            count = detail::readField<s32>(self, 0x120);
            buf_ea = detail::readField<u32>(self, 0x124);
        }

        if (buf_ea != 0u) {
            for (s32 i = 0; i < count; ++i) {
                const u32 elem_ea = buf_ea + static_cast<u32>(i) * 0xcu;
                if (elem_ea != 0u) {
                    botw::abi::call<void>(0x0378da14u, detail::globalPtr(elem_ea));
                    count = detail::readField<s32>(self, 0x120);
                    buf_ea = detail::readField<u32>(self, 0x124);
                }
            }
            void* heap_mgr = botw::abi::call<void*>(
                0x030a9eb8u, detail::readGlobal<u32>(0x1046c8b0u), detail::readPtr(self, 0x124));
            detail::vcallAt<void>(heap_mgr, 0xc, 0x3c, detail::readPtr(self, 0x124));
            detail::writeField<u32>(self, 0x120, 0u);
            detail::writeField<u32>(self, 0x124, 0u);
        }
    }

    botw::abi::call<void>(0x0378da14u, detail::fieldPtr(self, 0x114));
    botw::abi::call<void>(0x039883bcu, detail::fieldPtr(self, 0xc0), 2u);
    botw::abi::call<void>(0x0378da14u, detail::fieldPtr(self, 0xa4));
    botw::abi::call<void>(0x030eb73cu, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        detail::freeObject(self);
}

bool ChemicalStayObject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c74u, 0x10487c70u, 0x1002bb78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002bb58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002bb48u>>(type);
}

void ChemicalStayObject::loadParams_() {
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mDeleteTime_s, "DeleteTime");
    getStaticParam(&mCurveAng_s, "CurveAng");
    getStaticParam(&mReduceVelRate_s, "ReduceVelRate");
    getStaticParam(&mCurveAngRandomRange_s, "CurveAngRandomRange");
    getStaticParam(&mReduceVelRandomRange_s, "ReduceVelRandomRange");
    getStaticParam(&mSideAmplitude_s, "SideAmplitude");
    getStaticParam(&mIsBindToGeneratedActor_s, "IsBindToGeneratedActor");
    getStaticParam(&mIsChemicalAttack_s, "IsChemicalAttack");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getStaticParam(&mBindOffset_s, "BindOffset");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAtMinDamage_m, "AtMinDamage");
    getMapUnitParam(&mCreateLimit_m, "CreateLimit");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
}

void ChemicalStayObject::leave_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsBindToGeneratedActor_s), 0x0);
    if (val_1 == 0) {
        u32 res_2 = botw::abi::call<u32>(0x0378af6cu, detail::ptrOf(mActor));
        auto* gval_3 = detail::readGlobalPtr(0x10485cd8u);
        if (gval_3 != nullptr) {
            if (res_2 == 0) {
                return;
            }
            u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc,
                                             detail::globalPtr(0x10485cdcu));
            if (res_4 == 0) {
                return;
            }
            if (res_2 == 0) {
                return;
            }
            botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor), 0x0u);
            return;
        } else {
            detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
            detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x1002bb68u));
            if (res_2 == 0) {
                return;
            }
            u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc,
                                             detail::globalPtr(0x10485cdcu));
            if (res_5 == 0) {
                return;
            }
            if (res_2 == 0) {
                return;
            }
            botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor), 0x0u);
            return;
        }
    } else {
        botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
        u32 res_6 = botw::abi::call<u32>(0x0378af6cu, detail::ptrOf(mActor));
        auto* gval_7 = detail::readGlobalPtr(0x10485cd8u);
        if (gval_7 != nullptr) {
            if (res_6 == 0) {
                return;
            }
            u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(res_6), 0xe8, 0xc,
                                             detail::globalPtr(0x10485cdcu));
            if (res_8 == 0) {
                return;
            }
            if (res_6 == 0) {
                return;
            }
            botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor), 0x0u);
            return;
        } else {
            detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
            detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x1002bb68u));
            if (res_6 == 0) {
                return;
            }
            u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(res_6), 0xe8, 0xc,
                                             detail::globalPtr(0x10485cdcu));
            if (res_9 == 0) {
                return;
            }
            if (res_6 == 0) {
                return;
            }
            botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor), 0x0u);
            return;
        }
    }
}

BOTW_EXPORT(0x02140d7c, &ChemicalStayObject::construct);
BOTW_EXPORT(0x02140f90, &ChemicalStayObject::destroy);
BOTW_EXPORT(0x0214237c, &ChemicalStayObject::leave_);
BOTW_EXPORT(0x02142760, &ChemicalStayObject::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02142438, &ChemicalStayObject::loadParams_);

} // namespace uking::action
