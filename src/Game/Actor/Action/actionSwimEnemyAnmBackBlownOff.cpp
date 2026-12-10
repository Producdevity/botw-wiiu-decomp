// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimEnemyAnmBackBlownOff.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SwimEnemyAnmBackBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa8cu, 0x1048aa90u, 0x100ac91cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048aa84u, 0x1048aa88u, 0x100ac90cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ac8fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ac8ecu>>(type);
}

namespace {

struct ModelDirView {
    BOTW_PAD(0x00, 0x34);
    sead::Vector3f mDir;
};
BOTW_CHECK_OFFSET(ModelDirView, mDir, 0x34);

} // namespace

bool SwimEnemyAnmBackBlownOff::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0240ea1cu, this, heap);
}
void SwimEnemyAnmBackBlownOff::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0240ea24u, this, params);
    botw::abi::call<void>(0x02b7f8a0u, mSubHelper, detail::ptrOf(mActor));
    auto* model = botw::abi::call<ModelDirView*>(0x037966a8u, detail::ptrOf(mActor));
    if (!model)
        return;
    mBackDir.x = static_cast<f32>(-static_cast<f64>(static_cast<f32>(model->mDir.x)));
    mBackDir.y = static_cast<f32>(-static_cast<f64>(static_cast<f32>(model->mDir.y)));
    mBackDir.z = static_cast<f32>(-static_cast<f64>(static_cast<f32>(model->mDir.z)));
    botw::GuestLocal<sead::Vector3f> pos{};
    botw::abi::call<void>(0x0344c0b8u, model, pos.ptr());
    botw::GuestLocal<sead::Vector3f> pos_copy(*pos);
    struct LocalMtx {
        u8 data[0x30];
    };
    botw::GuestLocal<LocalMtx> mtx{};
    botw::abi::call<void>(0x037d045cu, mtx.ptr(), &mBackDir, detail::globalPtr(0x10549de8u),
                          pos_copy.ptr(), 0u);
}
void SwimEnemyAnmBackBlownOff::calc_() { botw::abi::tail_call<void>(0x0240ecfcu, this); }
void SwimEnemyAnmBackBlownOff::leave_() { botw::abi::tail_call<void>(0x0240ed24u, this); }

void SwimEnemyAnmBackBlownOff::loadParams_() {
    botw::abi::call<void>(0x0240ed58u, this);
    getStaticParam(&mRotSpeed_s, "RotSpeed");
}

bool SwimEnemyAnmBackBlownOff::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0x34);
    if (val_1 != 0) {
        return ((0u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x0240ee8cu, this);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0240ef00u, this);
        if (res_3 == 0) {
            return ((0u & 0xffu)) != 0;
        }
        return ((1u & 0xffu)) != 0;
    }
}

BOTW_EXPORT(0x0240deec, &SwimEnemyAnmBackBlownOff::isFinished);
BOTW_EXPORT(0x0240dca0, &SwimEnemyAnmBackBlownOff::loadParams_);
BOTW_EXPORT(0x0240dbbc, &SwimEnemyAnmBackBlownOff::init_);
BOTW_EXPORT(0x0240dbc0, &SwimEnemyAnmBackBlownOff::enter_);
BOTW_EXPORT(0x0240dc98, &SwimEnemyAnmBackBlownOff::calc_);
BOTW_EXPORT(0x0240dc9c, &SwimEnemyAnmBackBlownOff::leave_);
BOTW_EXPORT(0x0240db68, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0240e9c8u>);
BOTW_EXPORT(0x0240df54, &SwimEnemyAnmBackBlownOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
