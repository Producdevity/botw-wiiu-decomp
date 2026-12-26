// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetUpBase.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void GetUpBase::destroy(GetUpBase* self, u32 flags) {
    if (!self)
        return;

    detail::writeField<u32>(self, 0x0c, 0x10062dccu);
    void* holder = detail::readPtr(self, 0xe8);
    if (holder != nullptr) {
        void* obj = detail::readPtr(holder, 0x00);
        using TargetTypeNode =
            sead::RuntimeTypeInfo::TypeNode<0x10487b54u, 0x10488774u, 0x10062d50u>;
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
        detail::writeField<u32>(self, 0xe8, 0u);
    }

    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x8c), 2u);
    botw::abi::call<void>(0x030eb73cu, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        detail::freeObject(self);
}

void GetUpBase::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mRootOffset_s, "RootOffset");
    getAITreeVariable(&mCRBOffsetUnit_a, "CRBOffsetUnit");
}

bool GetUpBase::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048908cu, 0x10489088u, 0x10062ce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10062cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10062cb0u>>(type);
}

bool GetUpBase::isChangeable() const { return false; }

void GetUpBase::leave_() {
    botw::abi::call<void>(0x02255d40u, this);
    void* ptr_1 = detail::readPtr(this, 0xe8);
    auto* gval_2 = detail::readGlobalPtr(0x10487b54u);
    u32 val_3 = detail::readField<u32>(ptr_1, 0x0);
    if (gval_2 != nullptr) {
        if (val_3 == 0) {
            if (0u == 0) {
                u8 val_4 = detail::readField<u8>(this, 0x74);
                if (val_4 == 0) {
                    return;
                }
                botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                      detail::fieldPtr(this, 0x74));
                return;
            } else {
                if (4u == 0) {
                    u8 val_5 = detail::readField<u8>(this, 0x74);
                    if (val_5 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                          detail::fieldPtr(this, 0x74));
                    return;
                } else {
                    botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u), 0x3cu);
                    u8 val_6 = detail::readField<u8>(this, 0x74);
                    if (val_6 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                          detail::fieldPtr(this, 0x74));
                    return;
                }
            }
        } else {
            u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0x0, 0xc,
                                             detail::globalPtr(0x10488774u));
            if (res_7 != 0) {
                if (val_3 == 0) {
                    u8 val_8 = detail::readField<u8>(this, 0x74);
                    if (val_8 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                          detail::fieldPtr(this, 0x74));
                    return;
                } else {
                    if ((val_3 + 4u) == 0) {
                        u8 val_9 = detail::readField<u8>(this, 0x74);
                        if (val_9 == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                              detail::fieldPtr(this, 0x74));
                        return;
                    } else {
                        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                              ((val_3 + 4u) + 0x38u));
                        u8 val_10 = detail::readField<u8>(this, 0x74);
                        if (val_10 == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                              detail::fieldPtr(this, 0x74));
                        return;
                    }
                }
            } else {
                if (0u == 0) {
                    u8 val_11 = detail::readField<u8>(this, 0x74);
                    if (val_11 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                          detail::fieldPtr(this, 0x74));
                    return;
                } else {
                    if (4u == 0) {
                        u8 val_12 = detail::readField<u8>(this, 0x74);
                        if (val_12 == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                              detail::fieldPtr(this, 0x74));
                        return;
                    } else {
                        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u), 0x3cu);
                        u8 val_13 = detail::readField<u8>(this, 0x74);
                        if (val_13 == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                              detail::fieldPtr(this, 0x74));
                        return;
                    }
                }
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10487b54u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10488774u, static_cast<u32>(0x10062d50u));
        if (val_3 == 0) {
            if (0u == 0) {
                u8 val_14 = detail::readField<u8>(this, 0x74);
                if (val_14 == 0) {
                    return;
                }
                botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                      detail::fieldPtr(this, 0x74));
                return;
            } else {
                if (4u == 0) {
                    u8 val_15 = detail::readField<u8>(this, 0x74);
                    if (val_15 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                          detail::fieldPtr(this, 0x74));
                    return;
                } else {
                    botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u), 0x3cu);
                    u8 val_16 = detail::readField<u8>(this, 0x74);
                    if (val_16 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                          detail::fieldPtr(this, 0x74));
                    return;
                }
            }
        } else {
            u32 res_17 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0x0, 0xc,
                                              detail::globalPtr(0x10488774u));
            if (res_17 != 0) {
                if (val_3 == 0) {
                    u8 val_18 = detail::readField<u8>(this, 0x74);
                    if (val_18 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                          detail::fieldPtr(this, 0x74));
                    return;
                } else {
                    if ((val_3 + 4u) == 0) {
                        u8 val_19 = detail::readField<u8>(this, 0x74);
                        if (val_19 == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                              detail::fieldPtr(this, 0x74));
                        return;
                    } else {
                        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u),
                                              ((val_3 + 4u) + 0x38u));
                        u8 val_20 = detail::readField<u8>(this, 0x74);
                        if (val_20 == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                              detail::fieldPtr(this, 0x74));
                        return;
                    }
                }
            } else {
                if (0u == 0) {
                    u8 val_21 = detail::readField<u8>(this, 0x74);
                    if (val_21 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                          detail::fieldPtr(this, 0x74));
                    return;
                } else {
                    if (4u == 0) {
                        u8 val_22 = detail::readField<u8>(this, 0x74);
                        if (val_22 == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                              detail::fieldPtr(this, 0x74));
                        return;
                    } else {
                        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u), 0x3cu);
                        u8 val_23 = detail::readField<u8>(this, 0x74);
                        if (val_23 == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x037988acu, detail::ptrOf(mActor),
                                              detail::fieldPtr(this, 0x74));
                        return;
                    }
                }
            }
        }
    }
}

bool GetUpBase::isFinished() const { return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u); }

BOTW_EXPORT(0x02254c50, &GetUpBase::destroy);
BOTW_EXPORT(0x02255df4, &GetUpBase::leave_);
BOTW_EXPORT(0x022564b8, &GetUpBase::isFinished);
BOTW_EXPORT(0x02255ebc, &GetUpBase::loadParams_);

BOTW_EXPORT(0x022563f4, &GetUpBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022564b0, &GetUpBase::isChangeable);

} // namespace uking::action
