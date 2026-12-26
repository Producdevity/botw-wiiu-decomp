// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "container/seadTList.h"
#include "filedevice/seadFileDevice.h"
#include "heap/seadDisposer.h"
#include "prim/seadBitFlag.h"
#include "prim/seadSafeString.h"

namespace sead {

class Decompressor;
class ResourceFactory;

class Resource {
  public:
    // The vtable is duplicated in every translation unit that uses the class.
    explicit Resource(u32 vtable) { setVtable(vtable); }

    // Deletes the resource.
    void deleteThis() { callVirtual<void>(kVtDestroy, 3); }

  protected:
    // Byte offsets of the function pointers in the vtable.
    static constexpr u32 kVtDestroy = 0x1c;
    static constexpr u32 kVtGetLoadDataAlignment = 0x24;
    static constexpr u32 kVtDoCreate = 0x2c;

    void setVtable(u32 vtable) {
#if BOTW_GUEST_LAYOUT
        mVtable = gptr<const void>::from_raw(vtable);
#else
        (void)vtable;
#endif
    }

    template <typename R, typename... Args>
    R callVirtual(u32 vtable_offset, const Args&... args) const {
#if BOTW_GUEST_LAYOUT
        const u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + vtable_offset);
        return botw::abi::call<R>(fn, this, args...);
#else
        (void)vtable_offset;
        ((void)args, ...);
        if constexpr (!std::is_void_v<R>)
            return R{};
#endif
    }

  private:
#if BOTW_GUEST_LAYOUT
    union {
        gptr<const void> mVtable;
    };
#endif
};

// A resource that keeps the file in memory.
class DirectResource : public Resource {
  public:
    static constexpr u32 kVtable = 0x1027a5acu;

    DirectResource();
    ~DirectResource();

    // Does nothing if the resource already has a file. The resource frees the file if allocated is
    // true.
    void create(u8* buffer, u32 raw_size, u32 buffer_size, bool allocated, Heap* heap);

    s32 getLoadDataAlignment() const { return callVirtual<s32>(kVtGetLoadDataAlignment); }

    // Each field sits in its own anonymous union, so that only the constructors initialize them.
    union {
        gptr<u8> mRawData;
    };
    union {
        be<u32> mRawSize;
    };
    union {
        be<u32> mBufferSize;
    };
    union {
        BitFlag32 mSettingFlag;
    };
};
#if BOTW_GUEST_LAYOUT
BOTW_CHECK_SIZE(DirectResource, 0x14);
#endif

// The extension of a file without the dot.
class ResourceExt : public FixedSafeString<32> {
  public:
    ResourceExt();
};
BOTW_CHECK_SIZE(ResourceExt, 0x2c);

struct ResourceCreateArg {
    gptr<u8> buffer;
    be<u32> file_size;
    be<u32> buffer_size;
    be<bool> need_unload;
    gptr<ResourceFactory> factory;
    SafeString ext;
    gptr<Heap> heap;
    be<s32> alignment;
};
BOTW_CHECK_SIZE(ResourceCreateArg, 0x24);
BOTW_CHECK_OFFSET(ResourceCreateArg, heap, 0x1c);

struct ResourceLoadArg {
    SafeString path;
    gptr<Heap> instance_heap;
    gptr<Heap> load_data_heap;
    be<s32> instance_alignment;
    be<s32> load_data_alignment;
    gptr<u8> load_data_buffer;
    be<u32> load_data_buffer_size;
    be<u32> div_size;
    gptr<ResourceFactory> factory;
    gptr<FileDevice> device;
    be<u32> _2c;
    be<bool> _30;
    gptr<be<bool>> has_tried_create_with_decomp;
};
BOTW_CHECK_SIZE(ResourceLoadArg, 0x38);
BOTW_CHECK_OFFSET(ResourceLoadArg, factory, 0x24);

class ResourceFactory : public TListNode<ResourceFactory*>, public IDisposer {
  public:
    static constexpr u32 kVtable = 0x1027a5dcu;
    static constexpr u32 kDisposerVtable = 0x1027a614u;

    ResourceFactory();
    ~ResourceFactory();

    void deleteThis() { callVirtual<void>(kVtDestroy, 3); }
    Resource* create(const ResourceCreateArg& arg) {
        return callVirtual<Resource*>(kVtCreate, &arg);
    }
    Resource* tryCreate(const ResourceLoadArg& arg) {
        return callVirtual<Resource*>(kVtTryCreate, &arg);
    }
    Resource* tryCreateWithDecomp(const ResourceLoadArg& arg, Decompressor* decompressor) {
        return callVirtual<Resource*>(kVtTryCreateWithDecomp, &arg, decompressor);
    }

    const SafeString& getExt() const { return mExt; }
    void setExt(const SafeString& ext) { mExt.assignCopy(ext); }

  protected:
    // Byte offsets of the function pointers in the vtable.
    static constexpr u32 kVtDestroy = 0x1c;
    static constexpr u32 kVtCreate = 0x24;
    static constexpr u32 kVtTryCreate = 0x2c;
    static constexpr u32 kVtTryCreateWithDecomp = 0x34;
    static constexpr u32 kVtNewResource = 0x3c;

    template <typename R, typename... Args>
    R callVirtual(u32 vtable_offset, const Args&... args) const {
#if BOTW_GUEST_LAYOUT
        const u32 fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + vtable_offset);
        return botw::abi::call<R>(fn, this, args...);
#else
        (void)vtable_offset;
        ((void)args, ...);
        if constexpr (!std::is_void_v<R>)
            return R{};
#endif
    }

    void setVtables(u32 vtable, u32 disposer_vtable) {
#if BOTW_GUEST_LAYOUT
        mVtable = gptr<const void>::from_raw(vtable);
        mDisposerVtable = gptr<const void>::from_raw(disposer_vtable);
#else
        (void)vtable;
        (void)disposer_vtable;
#endif
    }

    // Each field sits in its own anonymous union, so that only the constructors initialize them.
    union {
        ResourceExt mExt;
    };
#if BOTW_GUEST_LAYOUT
    union {
        gptr<const void> mVtable;
    };
#endif
};
#if BOTW_GUEST_LAYOUT
BOTW_CHECK_SIZE(ResourceFactory, 0x50);
#endif

class DirectResourceFactoryBase : public ResourceFactory {
  public:
    static constexpr u32 kVtable = 0x1027a624u;
    static constexpr u32 kDisposerVtable = 0x1027a664u;

    DirectResourceFactoryBase();
    ~DirectResourceFactoryBase();

    // These return null if the resource or its file cannot be allocated.
    Resource* create(const ResourceCreateArg& arg);
    Resource* tryCreate(const ResourceLoadArg& arg);
    Resource* tryCreateWithDecomp(const ResourceLoadArg& arg, Decompressor* decompressor);

  protected:
    DirectResource* newResource_(Heap* heap, s32 alignment) {
        return callVirtual<DirectResource*>(kVtNewResource, heap, alignment);
    }
};

// Creates plain DirectResource objects.
class DirectResourceFactory : public DirectResourceFactoryBase {
  public:
    static constexpr u32 kVtable = 0x1027a6fcu;
    static constexpr u32 kDisposerVtable = 0x1027a73cu;

    DirectResourceFactory() { setVtables(kVtable, kDisposerVtable); }

    DirectResource* newResource_(Heap* heap, s32 alignment);
};

} // namespace sead
