// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys {

void MesTransceiverId::destroy(MesTransceiverId* self, s32 flags) {
    if (!self)
        return;
    self->reset();
    if ((flags & 1) != 0)
        botw::abi::call<void>(0x0308e6d0u, self);
}

} // namespace ksys

namespace ksys::act::ai {

namespace {

constexpr u32 kOperatorNew = 0x0308e578u;
constexpr u32 kOperatorDelete = 0x0308e6d0u;
constexpr u32 kBaseProcLinkCtor = 0x0378dca0u;

// GHS runtime helpers for arrays of class type.
constexpr u32 kConstructArray = 0x0420cbd8u;
constexpr u32 kDestroyArray = 0x0420cd64u;
constexpr u32 kInlineParamCtor = 0x030eb3dcu;
constexpr u32 kInlineParamDtor = 0x030eb478u;

void freeMemory(void* ptr) { botw::abi::call<void>(kOperatorDelete, ptr); }

// Implicit destructors of the members of InlineParam and of ParamPack values.
[[maybe_unused]] void destroyBaseProcLink(BaseProcLink* self, s32 flags) {
    if (!self)
        return;
    self->reset();
    if ((flags & 1) != 0)
        freeMemory(self);
}

[[maybe_unused]] void destroyBaseProcHandlePtr(gptr<BaseProcHandle>* self, s32 flags) {
    if (!self)
        return;
    *self = nullptr;
    if ((flags & 1) != 0)
        freeMemory(self);
}

AIDefParamType getType(const ParamPack::Node& node) {
    return static_cast<AIDefParamType>(static_cast<u16>(node.type));
}

} // namespace

ParamPack* ParamPack::construct(ParamPack* self) {
    if (!self) {
        self = botw::abi::call<ParamPack*>(kOperatorNew, 4u);
        if (!self)
            return nullptr;
    }
    self->mParams = nullptr;
    return self;
}

void ParamPack::copy(InlineParamPack* dest, bool skip_unique) const {
    for (const Node* node = mParams; node; node = node->next) {
        if (!node->data || !node->used)
            continue;

        botw::GuestLocal<sead::SafeString> key(static_cast<const char*>(node->name));
        AIDefParamType type = getType(*node);
        const s32 idx = dest->findIndex(*key, type);

        // Message transceivers and proc handles have a single owner. When they are to be skipped,
        // the original falls through and copies the raw value as a rail.
        if (skip_unique &&
            (type == AIDefParamType::MesTransceiverId || type == AIDefParamType::BaseProcHandle)) {
            type = AIDefParamType::Rail;
        }

        void* data = node->data;
        switch (type) {
        case AIDefParamType::String: {
            const auto* str = static_cast<const sead::SafeString*>(data);
            str->callAssureTermination();
            dest->addPointer(const_cast<char*>(str->cstr()), *key, AIDefParamType::String, idx);
            break;
        }
        case AIDefParamType::Int:
            dest->addInt(*static_cast<const be<s32>*>(data), *key, idx);
            break;
        case AIDefParamType::Float:
            dest->addFloat(*static_cast<const be<f32>*>(data), *key, idx);
            break;
        case AIDefParamType::Vec3:
            dest->addVec3(*static_cast<const sead::Vector3f*>(data), *key, idx);
            break;
        case AIDefParamType::Bool:
            dest->addBool(*static_cast<const be<bool>*>(data), *key, idx);
            break;
        case AIDefParamType::UInt:
            dest->addUInt(*static_cast<const be<u32>*>(data), *key, idx);
            break;
        case AIDefParamType::BaseProcLink:
            dest->addActor(*static_cast<const BaseProcLink*>(data), *key, idx);
            break;
        case AIDefParamType::MesTransceiverId:
            dest->addMesTransceiverId(*static_cast<const MesTransceiverId*>(data), *key, idx);
            break;
        case AIDefParamType::BaseProcHandle:
        case AIDefParamType::Rail:
            dest->addPointer(*static_cast<const gptr<void>*>(data), *key, type, idx);
            break;
        case AIDefParamType::Tree:
        case AIDefParamType::AITreeVariablePointer:
        case AIDefParamType::Other:
            break;
        }
    }
}

bool ParamPack::getStringImpl(sead::SafeString* value, const sead::SafeString& key) const {
    const auto* str = static_cast<const sead::SafeString*>(
        getAITreeVariablePointer(key, AIDefParamType::String, false));
    if (!str)
        return false;
    str->callAssureTermination();
    botw::GuestLocal<sead::SafeString> copy(str->cstr());
    value->assignVirtual(*copy);
    return true;
}

bool ParamPack::setString(const sead::SafeString& value, const sead::SafeString& key) const {
    auto* str = static_cast<sead::BufferedSafeString*>(
        getAITreeVariablePointer(key, AIDefParamType::String, true));
    if (!str)
        return false;
    str->assignCopy(value);
    return true;
}

bool ParamPack::setActor(const BaseProcLink& new_link, const sead::SafeString& key) const {
    auto* link = static_cast<BaseProcLink*>(
        getAITreeVariablePointer(key, AIDefParamType::BaseProcLink, true));
    if (!link)
        return false;
    *link = new_link;
    return true;
}

bool ParamPack::acquireActor(BaseProc* proc, const sead::SafeString& key) const {
    auto* link = static_cast<BaseProcLink*>(
        getAITreeVariablePointer(key, AIDefParamType::BaseProcLink, true));
    if (!link)
        return false;
    link->acquire(proc, false);
    return true;
}

bool ParamPack::setBaseProcHandle(BaseProcHandle* new_handle, const sead::SafeString& key) const {
    auto* handle = static_cast<gptr<BaseProcHandle>*>(
        getAITreeVariablePointer(key, AIDefParamType::BaseProcHandle, true));
    if (!handle)
        return false;
    *handle = new_handle;
    return true;
}

InlineParam* InlineParam::construct(InlineParam* self) {
    if (!self) {
        self = botw::abi::call<InlineParam*>(kOperatorNew, 0x34u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kBaseProcLinkCtor, &self->base_proc_link);
    self->mes_transceiver_id.reset();
    return self;
}

void InlineParam::destroy(InlineParam* self, s32 flags) {
    if (!self)
        return;
    self->mes_transceiver_id.reset();
    self->base_proc_link.reset();
    if ((flags & 1) != 0)
        freeMemory(self);
}

void InlineParamPack::initialize() {
    botw::abi::call<void>(kConstructArray, mParams, kNumParamsMax, 0x34u, kInlineParamCtor);
    mCount = 0;
}

void InlineParamPack::finalize() {
    botw::abi::call<void>(kDestroyArray, mParams, kNumParamsMax, 0x34u, kInlineParamDtor, 0, 0);
}

s32 InlineParamPack::findIndex(const sead::SafeString& name, AIDefParamType type) const {
    for (s32 i = 0; i < mCount; ++i) {
        if (mParams[i].type != type)
            continue;
        botw::GuestLocal<sead::SafeString> key(static_cast<const char*>(mParams[i].key));
        if (name.isEqual(*key))
            return i;
    }
    return -1;
}

InlineParam& InlineParamPack::getParam(s32 idx) {
    if (idx < 0) {
        idx = mCount;
        if (idx >= kNumParamsMax)
            idx = 0;
        else
            mCount = idx + 1;
    }
#if BOTW_GUEST_LAYOUT
    // Out-of-range indices wrap around the 32-bit address space.
    const u32 offset = static_cast<u32>(idx) * static_cast<u32>(sizeof(InlineParam));
    return *botw::guest_to_host<InlineParam>(botw::host_to_guest(mParams) + offset);
#else
    return mParams[idx];
#endif
}

InlineParam& InlineParamPack::prepareParam(const sead::SafeString& key, s32 idx) {
    InlineParam& param = getParam(idx);
    key.callAssureTermination();
    param.key = key.cstr();
    return param;
}

void InlineParamPack::addPointer(void* value, const sead::SafeString& key, AIDefParamType type,
                                 s32 idx) {
    InlineParam& param = prepareParam(key, idx);
    param.ptr = value;
    param.type = type;
}

void InlineParamPack::addInt(s32 value, const sead::SafeString& key, s32 idx) {
    InlineParam& param = prepareParam(key, idx);
    param.i = value;
    param.type = AIDefParamType::Int;
}

void InlineParamPack::addUInt(u32 value, const sead::SafeString& key, s32 idx) {
    InlineParam& param = prepareParam(key, idx);
    param.u = value;
    param.type = AIDefParamType::UInt;
}

void InlineParamPack::addFloat(f32 value, const sead::SafeString& key, s32 idx) {
    InlineParam& param = prepareParam(key, idx);
    param.f = value;
    param.type = AIDefParamType::Float;
}

void InlineParamPack::addMesTransceiverId(const MesTransceiverId& value,
                                          const sead::SafeString& key, s32 idx) {
    InlineParam& param = prepareParam(key, idx);
    param.mes_transceiver_id = value;
    param.type = AIDefParamType::MesTransceiverId;
}

void InlineParamPack::acquireActor(BaseProc* proc, const sead::SafeString& key, s32 idx) {
    InlineParam& param = prepareParam(key, idx);
    param.base_proc_link.acquire(proc, false);
    param.type = AIDefParamType::BaseProcLink;
}

BOTW_EXPORT(0x030eb3b0, &MesTransceiverId::destroy);
BOTW_EXPORT(0x030eb478, &InlineParam::destroy);
BOTW_EXPORT(0x030eb4e8, &destroyBaseProcLink);
BOTW_EXPORT(0x030eb538, &destroyBaseProcHandlePtr);
BOTW_EXPORT(0x030eb700, &ParamPack::construct);
BOTW_EXPORT(0x030ec9d4, &ParamPack::copy);
BOTW_EXPORT(0x030ec1b8, &ParamPack::getStringImpl);
BOTW_EXPORT(0x030ec270, &ParamPack::setString);
BOTW_EXPORT(0x030ec370, &ParamPack::acquireActor);
BOTW_EXPORT(0x030ec3d8, &ParamPack::setActor);
BOTW_EXPORT(0x030ec43c, &ParamPack::setBaseProcHandle);
BOTW_EXPORT(0x030ec49c, &InlineParamPack::findIndex);
BOTW_EXPORT(0x030ec5c8, &InlineParamPack::getParam);
BOTW_EXPORT(0x030ec604, &InlineParamPack::addPointer);
BOTW_EXPORT(0x030ec67c, &InlineParamPack::addInt);
BOTW_EXPORT(0x030ec6ec, &InlineParamPack::addUInt);
BOTW_EXPORT(0x030ec75c, &InlineParamPack::addFloat);
BOTW_EXPORT(0x030ec948, &InlineParamPack::addMesTransceiverId);
BOTW_EXPORT(0x030ecec8, &InlineParamPack::acquireActor);

} // namespace ksys::act::ai
