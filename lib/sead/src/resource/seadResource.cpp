// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "resource/seadResource.h"

#include <new>

#include "botw/abi.h"
#include "botw/globals.h"
#include "resource/seadResourceMgr.h"

namespace sead {

namespace {

constexpr u32 kOperatorNew = 0x0308e578u;
constexpr u32 kOperatorNewInHeap = 0x0308e5a0u;
constexpr u32 kOperatorDelete = 0x0308e6d0u;
constexpr u32 kOperatorDeleteArray = 0x0308e6d4u;

[[maybe_unused]] constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
[[maybe_unused]] constexpr u32 kFixedSafeString32Vtable = 0x1027a6b4u;

// Set if the resource has to free the file.
constexpr u32 kFlagNeedUnload = 1u << 0;

} // namespace

DirectResource::DirectResource() : Resource(kVtable) {
    mRawData = nullptr;
    mRawSize = 0;
    mBufferSize = 0;
    mSettingFlag.makeAllZero();
}

DirectResource::~DirectResource() {
    setVtable(kVtable);
    if (mSettingFlag.isOn(kFlagNeedUnload))
        botw::abi::call<void>(kOperatorDeleteArray, static_cast<u8*>(mRawData));
}

void DirectResource::create(u8* buffer, u32 raw_size, u32 buffer_size, bool allocated, Heap* heap) {
    if (mRawData)
        return;

    mRawSize = raw_size;
    mBufferSize = buffer_size;
    mRawData = buffer;
    mSettingFlag.change(kFlagNeedUnload, allocated);
    callVirtual<void>(kVtDoCreate, buffer, raw_size, heap);
}

ResourceExt::ResourceExt() : FixedSafeString(NoInitTag{}) {
    mStringTop = mBuffer;
    mBufferSize = 32;
#if BOTW_GUEST_LAYOUT
    mVtable = gptr<const void>::from_raw(kBufferedSafeStringVtable);
#endif
    assureTerminationImpl_();
    mBuffer[0] = '\0';
#if BOTW_GUEST_LAYOUT
    mVtable = gptr<const void>::from_raw(kFixedSafeString32Vtable);
#endif
}

ResourceFactory::ResourceFactory() : TListNode(this) {
    new (&mExt) ResourceExt;
    setVtables(kVtable, kDisposerVtable);
}

ResourceFactory::~ResourceFactory() {
    setVtables(kVtable, kDisposerVtable);

    ResourceMgr* const mgr = ResourceMgr::instance();
    if (!mgr)
        return;
    mgr->unregisterFactory(this);
    if (mgr->getDefaultFactory() == this)
        mgr->setDefaultFactory(nullptr);
}

DirectResourceFactoryBase::DirectResourceFactoryBase() { setVtables(kVtable, kDisposerVtable); }

DirectResourceFactoryBase::~DirectResourceFactoryBase() {
#if BOTW_GUEST_LAYOUT
    mDisposerVtable = gptr<const void>::from_raw(kDisposerVtable);
#endif
}

Resource* DirectResourceFactoryBase::create(const ResourceCreateArg& arg) {
    DirectResource* const resource = newResource_(arg.heap, arg.alignment);
    if (!resource)
        return nullptr;

#if BOTW_GUEST_LAYOUT
    const u32 address = arg.buffer.raw();
#else
    const auto address = reinterpret_cast<uintptr_t>(static_cast<u8*>(arg.buffer));
#endif
    const auto alignment = static_cast<u32>(resource->getLoadDataAlignment());
    const auto remainder = alignment != 0 ? address % alignment : address;
    if (remainder != 0) {
        resource->deleteThis();
        return nullptr;
    }

    resource->create(arg.buffer, arg.file_size, arg.buffer_size, arg.need_unload, arg.heap);
    return resource;
}

Resource* DirectResourceFactoryBase::tryCreate(const ResourceLoadArg& arg) {
    DirectResource* const resource = newResource_(arg.instance_heap, arg.instance_alignment);
    if (!resource)
        return nullptr;

    botw::GuestLocal<FileDevice::LoadArg> file_arg;
    file_arg->path.assign(arg.path);
    file_arg->buffer = arg.load_data_buffer;
    file_arg->buffer_size = arg.load_data_buffer_size;
    file_arg->heap = arg.load_data_heap;
    file_arg->div_size = arg.div_size;
    file_arg->_1c = arg._2c;
    file_arg->_20 = arg._30;
    if (arg.load_data_alignment != 0) {
        file_arg->alignment = arg.load_data_alignment;
    } else {
        // A negative alignment allocates from the end of the heap.
        const s32 sign = arg.instance_alignment < 0 ? -1 : 1;
        file_arg->alignment = sign * resource->getLoadDataAlignment();
    }

    FileDevice* const device = arg.device;
    u8* const data =
        device ? device->tryLoad(*file_arg) : FileDeviceMgr::instance()->tryLoad(*file_arg);
    if (!data) {
        resource->deleteThis();
        return nullptr;
    }

    resource->create(data, file_arg->read_size, file_arg->roundup_size, file_arg->need_unload,
                     arg.instance_heap);
    return resource;
}

Resource* DirectResourceFactoryBase::tryCreateWithDecomp(const ResourceLoadArg& arg,
                                                         Decompressor* decompressor) {
    DirectResource* const resource = newResource_(arg.instance_heap, arg.instance_alignment);
    if (!resource)
        return nullptr;

    botw::GuestLocal<be<u32>> size(0u);
    botw::GuestLocal<be<u32>> buffer_size(0u);
    botw::GuestLocal<be<bool>> allocated(false);
    u8* const data = decompressor->tryDecompFromDevice(arg, resource, size.ptr(), buffer_size.ptr(),
                                                       allocated.ptr());
    if (!data) {
        resource->deleteThis();
        return nullptr;
    }

    resource->create(data, *size, *buffer_size, *allocated, arg.instance_heap);
    return resource;
}

DirectResource* DirectResourceFactory::newResource_(Heap* heap, s32 alignment) {
    void* const memory = botw::abi::call<void*>(
        kOperatorNewInHeap, static_cast<u32>(sizeof(DirectResource)), heap, alignment);
    return memory ? new (memory) DirectResource : nullptr;
}

namespace {

[[maybe_unused]] Resource* constructResource(Resource* self) {
    if (!self)
        self = botw::abi::call<Resource*>(kOperatorNew, static_cast<u32>(sizeof(Resource)));
    return self ? new (self) Resource(0x1027a58c) : nullptr;
}

[[maybe_unused]] DirectResource* constructDirectResource(DirectResource* self) {
    if (!self) {
        self = botw::abi::call<DirectResource*>(kOperatorNew,
                                                static_cast<u32>(sizeof(DirectResource)));
    }
    return self ? new (self) DirectResource : nullptr;
}

template <typename T> [[maybe_unused]] void destroy(T* self, s32 flags) {
    if (!self)
        return;
    self->~T();
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
}

// These are called through the vtable of the disposer base class, so disposer is never null.
template <typename T> [[maybe_unused]] void destroyFromDisposer(IDisposer* disposer, s32 flags) {
    destroy(&static_cast<T&>(*disposer), flags);
}

} // namespace

BOTW_EXPORT(0x030b70a8, &constructResource);
BOTW_EXPORT(0x030b70fc, &constructDirectResource);
BOTW_EXPORT(0x030b7184, &destroy<DirectResource>);
BOTW_EXPORT(0x030b71ec, &DirectResource::create);
BOTW_EXPORT(0x030b6ff0, &destroy<ResourceFactory>);
BOTW_EXPORT(0x030b7098, &destroyFromDisposer<ResourceFactory>);
BOTW_EXPORT(0x030b7244, &DirectResourceFactoryBase::tryCreateWithDecomp);
BOTW_EXPORT(0x030b7330, &DirectResourceFactoryBase::tryCreate);
BOTW_EXPORT(0x030b74d4, &DirectResourceFactoryBase::create);
BOTW_EXPORT(0x030b75a8, &destroy<DirectResourceFactoryBase>);
BOTW_EXPORT(0x030b70a0, &destroyFromDisposer<DirectResourceFactoryBase>);
BOTW_EXPORT(0x030b834c, &destroy<DirectResourceFactory>);
BOTW_EXPORT(0x030b77cc, &destroyFromDisposer<DirectResourceFactory>);
BOTW_EXPORT(0x030b8644, &DirectResourceFactory::newResource_);

} // namespace sead
