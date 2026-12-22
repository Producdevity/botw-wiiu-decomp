// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDamageField.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

DamageField* DamageField::construct(DamageField* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<DamageField*>(detail::allocObject(0x44u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1002e780u);
    for (s32 off = 0x10; off < 0x20; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeField<u32>(self, 0x20, 0x10263a00u);
    detail::writeField<u32>(self, 0x24, 0x10263910u);
    detail::writeField<u32>(self, 0x28, 0x10263a00u);
    detail::writeField<u32>(self, 0x2c, 0x10263910u);

    const u32 actor_addr = detail::readField<u32>(self, 0x00);
    detail::writeField<u8>(self, 0x38, 0u);
    detail::writeField<u32>(self, 0x30, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0x3c, 0x1002e6ccu);
    detail::writeField<u32>(self, 0x34, 0x08000084u);
    detail::writeField<u32>(self, 0x3c, 0x1002e6e4u);
    detail::writeField<u32>(self, 0x40, 2u);
    return self;
}

bool DamageField::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d80u, 0x10487d84u, 0x1002e6fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002e6bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002e6acu>>(type);
}

bool DamageField::init_(sead::Heap* heap) { return true; }

void DamageField::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (!detail::readBool(*detail::ptrOf(mIsUseCollisionInfo_s)) &&
        detail::readBool(*detail::ptrOf(mIsChangeRigidWorldMode_s))) {
        void* actor = detail::ptrOf(mActor);
        auto* rigid_name = botw::abi::call<sead::SafeString*>(0x0214f4e0u, this);
        rigid_name->callAssureTermination();
        const char* rigid_cstr = rigid_name->cstr();
        mRigidBodyName_s.callAssureTermination();
        void* body =
            botw::abi::call<void*>(0x037a7f44u, actor, rigid_cstr, mRigidBodyName_s.cstr());
        if (body != nullptr)
            botw::abi::call<void>(0x03485e4cu, body);
    }
    const s32 field_type = static_cast<s32>(*detail::ptrOf(mFieldType_s));
    mFlags.set(Flag_Changeable);
    detail::writeField<s32>(this, 0x40, field_type);
}

void DamageField::calc_() {
    void* actor = detail::ptrOf(mActor);
    if (!detail::readBool(*detail::ptrOf(mIsUseCollisionInfo_s))) {
        auto* rigid_name = botw::abi::call<sead::SafeString*>(0x0214f4e0u, this);
        rigid_name->callAssureTermination();
        const char* rigid_cstr = rigid_name->cstr();
        mRigidBodyName_s.callAssureTermination();
        void* body =
            botw::abi::call<void*>(0x037a7f44u, actor, rigid_cstr, mRigidBodyName_s.cstr());
        if (body != nullptr) {
            botw::abi::call<void>(0x0214f5ccu, this, detail::readPtr(body, 0x68));
        }
        return;
    }

    void* collision_info = detail::readPtr(actor, 0x3a0);
    if (collision_info == nullptr)
        return;

    mCollisionInfoName_s.callAssureTermination();
    botw::GuestLocal<sead::SafeString> key(mCollisionInfoName_s.cstr());
    const s32 idx = botw::abi::call<s32>(0x034bc978u, collision_info, key.ptr());
    void* entry = nullptr;
    if (idx >= 0 && static_cast<u32>(idx) < detail::readField<u32>(collision_info, 0x30)) {
        void* entries = detail::readPtr(collision_info, 0x38);
        entry = detail::readPtr(entries, idx * 4);
    }
    botw::abi::call<void>(0x0214f5ccu, this, entry);
}

void DamageField::leave_() {
    if (detail::readBool(*detail::ptrOf(mIsUseCollisionInfo_s)))
        return;
    if (!detail::readBool(*detail::ptrOf(mIsChangeRigidWorldMode_s)))
        return;

    void* actor = detail::ptrOf(mActor);
    auto* rigid_name = botw::abi::call<sead::SafeString*>(0x0214f4e0u, this);
    rigid_name->callAssureTermination();
    const char* rigid_cstr = rigid_name->cstr();
    mRigidBodyName_s.callAssureTermination();
    void* body = botw::abi::call<void*>(0x037a7f44u, actor, rigid_cstr, mRigidBodyName_s.cstr());
    if (body != nullptr)
        botw::abi::call<void>(0x03485f68u, body);
}

void DamageField::loadParams_() {
    getStaticParam(&mFieldType_s, "FieldType");
    getStaticParam(&mRigidSetName_s, "RigidSetName");
    getStaticParam(&mIsChangeRigidWorldMode_s, "IsChangeRigidWorldMode");
    getStaticParam(&mIsUseCollisionInfo_s, "IsUseCollisionInfo");
    getStaticParam(&mRigidBodyName_s, "RigidBodyName");
    getStaticParam(&mCollisionInfoName_s, "CollisionInfoName");
}

BOTW_EXPORT(0x0214f328, &DamageField::construct);
BOTW_EXPORT(0x0214fa78, &DamageField::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0214f484, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0214f4d8, &DamageField::init_);
BOTW_EXPORT(0x0214f508, &DamageField::enter_);
BOTW_EXPORT(0x0214f6d4, &DamageField::calc_);
BOTW_EXPORT(0x0214f7f0, &DamageField::leave_);
BOTW_EXPORT(0x0214f89c, &DamageField::loadParams_);

} // namespace uking::action
