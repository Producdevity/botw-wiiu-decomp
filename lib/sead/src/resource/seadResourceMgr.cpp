// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "resource/seadResourceMgr.h"

#include <new>

#include "botw/abi.h"
#include "botw/globals.h"

namespace sead {

namespace {

constexpr u32 kOperatorNew = 0x0308e578u;
constexpr u32 kOperatorNewInHeap = 0x0308e5a0u;
constexpr u32 kOperatorNewArrayInHeap = 0x0308e5b4u;
constexpr u32 kOperatorDelete = 0x0308e6d0u;
constexpr u32 kHeapMgrInstance = 0x1046c8b0u;
constexpr u32 kHeapMgrFindContainHeap = 0x030a9eb8u;
constexpr u32 kPathGetExt = 0x03099da0u;

constexpr u32 kInstance = 0x1046c8f4u;
constexpr u32 kDisposer = 0x1046c8f8u;

[[maybe_unused]] constexpr u32 kSingletonDisposerVtable = 0x1027a760u;

gptr<ResourceMgr>& getInstance() { return botw::global_at<gptr<ResourceMgr>, kInstance>(); }

gptr<ResourceMgr::SingletonDisposer>& getDisposer() {
    return botw::global_at<gptr<ResourceMgr::SingletonDisposer>, kDisposer>();
}

// Returns false if the path has no extension.
bool getExtFromPath(ResourceExt* ext, const SafeString& path) {
    return botw::abi::call<bool>(kPathGetExt, ext, &path);
}

} // namespace

ResourceMgr::SingletonDisposer::SingletonDisposer(Heap* heap)
    : IDisposer(heap, HeapNullOption::UseSpecifiedOrCurrentHeap) {
#if BOTW_GUEST_LAYOUT
    mDisposerVtable = gptr<const void>::from_raw(kSingletonDisposerVtable);
#endif
}

ResourceMgr::SingletonDisposer::~SingletonDisposer() {
#if BOTW_GUEST_LAYOUT
    mDisposerVtable = gptr<const void>::from_raw(kSingletonDisposerVtable);
#endif
    SingletonDisposer* const disposer = getDisposer();
    if (disposer == this) {
        ResourceMgr* const mgr = getInstance();
        getDisposer() = nullptr;
        if (mgr)
            mgr->~ResourceMgr();
        getInstance() = nullptr;
    }
}

ResourceMgr* ResourceMgr::instance() { return getInstance(); }

ResourceMgr* ResourceMgr::createInstance(Heap* heap) {
    if (!getInstance()) {
        void* const memory = botw::abi::call<void*>(kOperatorNewArrayInHeap,
                                                    static_cast<u32>(sizeof(ResourceMgr)), heap, 4);
        SingletonDisposer* const disposer = memory ? new (memory) SingletonDisposer(heap) : nullptr;
        getDisposer() = disposer;
        getInstance() = memory ? new (memory) ResourceMgr : nullptr;
    }
    return getInstance();
}

ResourceMgr::ResourceMgr() {
    mDefaultResourceFactory = nullptr;
    mNullResourceFactory = nullptr;

    const void* const heap_mgr = botw::global_at<gptr<void>, kHeapMgrInstance>();
    if (!heap_mgr)
        return;

    Heap* const heap = botw::abi::call<Heap*>(kHeapMgrFindContainHeap, heap_mgr, this);
    void* const memory = botw::abi::call<void*>(
        kOperatorNewInHeap, static_cast<u32>(sizeof(DirectResourceFactory)), heap, 4);
    ResourceFactory* const factory = memory ? new (memory) DirectResourceFactory : nullptr;
    mNullResourceFactory = factory;
    mDefaultResourceFactory = factory;

    const botw::GuestLocal<SafeString> ext(botw::guest_rodata_cstr(""));
    registerFactory(mDefaultResourceFactory, *ext);
}

ResourceMgr::~ResourceMgr() {
    if (ResourceFactory* const factory = mNullResourceFactory) {
        factory->deleteThis();
        mNullResourceFactory = nullptr;
    }
}

void ResourceMgr::registerFactory(ResourceFactory* factory, const SafeString& ext) {
    factory->setExt(ext);
    mFactoryList.pushBack(factory);
}

void ResourceMgr::unregisterFactory(ResourceFactory* factory) {
    if (factory->mList)
        mFactoryList.erase(factory);
}

void ResourceMgr::unregisterDecompressor(Decompressor* decompressor) {
    if (decompressor->mList)
        mDecompList.erase(decompressor);
}

ResourceFactory* ResourceMgr::setDefaultFactory(ResourceFactory* factory) {
    ResourceFactory* const previous = mDefaultResourceFactory;
    if (!factory)
        factory = mNullResourceFactory;
    mDefaultResourceFactory = factory;

    const botw::GuestLocal<SafeString> ext(botw::guest_rodata_cstr(""));
    registerFactory(factory, *ext);
    return previous;
}

Resource* ResourceMgr::create(const CreateArg& arg) {
    if (!arg.buffer || arg.file_size == 0 || arg.buffer_size == 0)
        return nullptr;

    ResourceFactory* factory = arg.factory;
    if (!factory) {
        factory = findFactory(arg.ext);
        if (!factory)
            return nullptr;
    }
    return factory->create(arg);
}

Resource* ResourceMgr::tryLoad(const LoadArg& arg, const SafeString& ext,
                               Decompressor* decompressor) {
    botw::GuestLocal<SafeString> factory_ext(botw::guest_rodata_cstr(""));
    botw::GuestLocal<ResourceExt> path_ext;

    const SafeString* used_ext = &ext;
    if (!decompressor) {
        if (!getExtFromPath(path_ext.ptr(), arg.path))
            return nullptr;
        decompressor = findDecompressor(*path_ext);
        if (!decompressor)
            used_ext = path_ext.ptr();
    }
    factory_ext->assign(*used_ext);

    ResourceFactory* factory = arg.factory;
    if (!factory)
        factory = findFactory(*factory_ext);

    if (arg.has_tried_create_with_decomp)
        *arg.has_tried_create_with_decomp = decompressor != nullptr;

    return decompressor ? factory->tryCreateWithDecomp(arg, decompressor) : factory->tryCreate(arg);
}

Resource* ResourceMgr::tryLoadWithoutDecomp(const LoadArg& arg) {
    ResourceFactory* factory = arg.factory;
    if (!factory) {
        botw::GuestLocal<ResourceExt> ext;
        factory = getExtFromPath(ext.ptr(), arg.path) ? findFactory(*ext) : getDefaultFactory();
    }
    return factory->tryCreate(arg);
}

void ResourceMgr::unload(Resource* resource) {
    if (resource)
        resource->deleteThis();
}

ResourceFactory* ResourceMgr::findFactory(const SafeString& ext) {
    for (ResourceFactory* const factory : mFactoryList) {
        if (factory->getExt().isEqual(ext))
            return factory;
    }
    return mDefaultResourceFactory;
}

Decompressor* ResourceMgr::findDecompressor(const SafeString& ext) {
    for (Decompressor* const decompressor : mDecompList) {
        if (decompressor->getExt().isEqual(ext))
            return decompressor;
    }
    return nullptr;
}

namespace {

[[maybe_unused]] ResourceMgr* constructResourceMgr(ResourceMgr* self) {
    if (!self)
        self = botw::abi::call<ResourceMgr*>(kOperatorNew, static_cast<u32>(sizeof(ResourceMgr)));
    return self ? new (self) ResourceMgr : nullptr;
}

template <typename T> [[maybe_unused]] void destroy(T* self, s32 flags) {
    if (!self)
        return;
    self->~T();
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
}

} // namespace

BOTW_EXPORT(0x030b777c, &ResourceMgr::unregisterDecompressor);
BOTW_EXPORT(0x030b77d4, &ResourceMgr::registerFactory);
BOTW_EXPORT(0x030b78ec, &constructResourceMgr);
BOTW_EXPORT(0x030b7bd8, &ResourceMgr::createInstance);
BOTW_EXPORT(0x030b7c6c, &destroy<ResourceMgr>);
BOTW_EXPORT(0x030b7cdc, &ResourceMgr::findFactory);
BOTW_EXPORT(0x030b7dd8, &ResourceMgr::tryLoadWithoutDecomp);
BOTW_EXPORT(0x030b7ea8, &ResourceMgr::findDecompressor);
BOTW_EXPORT(0x030b7fa0, &ResourceMgr::tryLoad);
BOTW_EXPORT(0x030b80f0, &ResourceMgr::unload);
BOTW_EXPORT(0x030b810c, &ResourceMgr::unregisterFactory);
BOTW_EXPORT(0x030b815c, &ResourceMgr::setDefaultFactory);
BOTW_EXPORT(0x030b81b8, &ResourceMgr::create);
BOTW_EXPORT(0x030b829c, &destroy<ResourceMgr::SingletonDisposer>);

} // namespace sead
