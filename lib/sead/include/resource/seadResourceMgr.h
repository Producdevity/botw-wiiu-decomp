// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "resource/seadResource.h"

namespace sead {

// Unpacks files while they are being loaded.
class Decompressor : public TListNode<Decompressor*>, public IDisposer {
  public:
    // Returns null if the file cannot be loaded.
    u8* tryDecompFromDevice(const ResourceLoadArg& arg, Resource* resource, be<u32>* out_size,
                            be<u32>* out_buffer_size, be<bool>* out_allocated) {
#if BOTW_GUEST_LAYOUT
        const u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + kVtTryDecompFromDevice);
        return botw::abi::call<u8*>(fn, this, &arg, resource, out_size, out_buffer_size,
                                    out_allocated);
#else
        (void)arg;
        (void)resource;
        (void)out_size;
        (void)out_buffer_size;
        (void)out_allocated;
        return nullptr;
#endif
    }

    const SafeString& getExt() const { return mExt; }

  private:
    static constexpr u32 kVtTryDecompFromDevice = 0x14;

    ResourceExt mExt;
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};
#if BOTW_GUEST_LAYOUT
BOTW_CHECK_SIZE(Decompressor, 0x50);
#endif

class ResourceMgr {
  public:
    using CreateArg = ResourceCreateArg;
    using LoadArg = ResourceLoadArg;

    // Destroys the resource manager together with the heap that contains it.
    class SingletonDisposer : public IDisposer {
      public:
        explicit SingletonDisposer(Heap* heap);
        ~SingletonDisposer();
    };
    BOTW_CHECK_SIZE(SingletonDisposer, 0x10);

    static ResourceMgr* instance();
    static ResourceMgr* createInstance(Heap* heap);

    ResourceMgr();
    ~ResourceMgr();

    void registerFactory(ResourceFactory* factory, const SafeString& ext);
    void unregisterFactory(ResourceFactory* factory);
    void unregisterDecompressor(Decompressor* decompressor);
    ResourceFactory* getDefaultFactory() const { return mDefaultResourceFactory; }
    // Returns the previous factory. A null factory restores the one for plain resources.
    ResourceFactory* setDefaultFactory(ResourceFactory* factory);

    Resource* create(const CreateArg& arg);
    // Looks for a decompressor that fits the extension of the path if decompressor is null.
    // Otherwise ext is the extension of the unpacked file.
    Resource* tryLoad(const LoadArg& arg, const SafeString& ext, Decompressor* decompressor);
    Resource* tryLoadWithoutDecomp(const LoadArg& arg);
    void unload(Resource* resource);

    // Returns the default factory if there is no match.
    ResourceFactory* findFactory(const SafeString& ext);
    // Returns null if there is no match.
    Decompressor* findDecompressor(const SafeString& ext);

  private:
    // The instance and its disposer share their memory.
    union {
        u8 mDisposerStorage[0x10];
    };
    TList<ResourceFactory*> mFactoryList;
    TList<Decompressor*> mDecompList;
    gptr<ResourceFactory> mNullResourceFactory;
    gptr<ResourceFactory> mDefaultResourceFactory;
};
#if BOTW_GUEST_LAYOUT
BOTW_CHECK_SIZE(ResourceMgr, 0x30);
#endif

} // namespace sead
