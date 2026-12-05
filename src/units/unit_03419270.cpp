#include "botw/heap_manager.h"
#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_0340cba4(void* storage);

extern "C" const unsigned char data_102c0e30[];

extern "C" void* data_1046f488;

extern "C" Disposer* data_1046f48c;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_102c0e30;
    }
};
} // namespace

extern "C" void* fn_0340ccb8(void* heap) {
    if (data_1046f488 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x23c, heap, 4));
        data_1046f48c = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_0340cba4(instance);
        }
        data_1046f488 = instance;
    }
    return data_1046f488;
}

extern "C" float data_10553890[];

extern "C" void fn_034112d8(const float* p) {
    data_10553890[0] = p[0];
    data_10553890[1] = p[1];
    data_10553890[2] = p[2];
}

extern "C" unsigned char data_1046f58a;

extern "C" void fn_034112f8(int value) { data_1046f58a = value; }

extern "C" unsigned char data_1046f58b;

extern "C" void fn_03411304(int value) { data_1046f58b = value; }

extern "C" unsigned char data_1046f58c;

extern "C" void fn_03411310(int value) { data_1046f58c = value; }

typedef int s32;

extern "C" int fn_03164a24(void*);

extern "C" int fn_03390c48(int);

extern "C" int fn_03390d34(void*);

extern "C" int fn_035f863c(int);

extern "C" int fn_035f88b4(void*);

extern "C" void* data_1046cd60;

extern "C" s32 data_1046e12c;

extern "C" s32 data_1047b04c;

extern "C" s32 fn_034120bc(void) {
    if ((fn_03390c48(data_1046e12c) == 0) || (fn_03390d34((void*)data_1046e12c) == 0) ||
        (fn_035f863c(data_1047b04c) == 0) || (fn_035f88b4((void*)data_1047b04c) == 0) ||
        (fn_03164a24(data_1046cd60) == 0)) {
        return 1;
    }
    return 0;
}

extern "C" int fn_03392524(void);

extern "C" void fn_03414938(void);

extern "C" void fn_034149f8(void);

extern "C" void fn_034e2b88(void*);

extern "C" bool fn_0378f190(const void*, int);

extern "C" void* data_1047c244;

extern "C" void* data_1046ff38;

extern "C" void** data_1047c350;

extern "C" void fn_03414bf8(void) {
    void* const* vt1;
    if ((void*)data_1047c244 != 0) {
        if (fn_03392524() != 0) {
            fn_034149f8();
        }
        if (fn_0378f190(data_1047c244, 0) == 0) {
            if ((void*)data_1046ff38 != 0) {
                fn_034e2b88(data_1046ff38);
            }
            ((s32 (*)(void**))(vt1 = *(void* const**)&(*data_1047c350))[21])(data_1047c350);
        }
        fn_03414938();
    }
}

extern "C" int fn_03414668(void);

extern "C" void fn_03858080(void*);

extern "C" void fn_03870a50(void*);

extern "C" s32 data_1046f550;

extern "C" void* data_1047c728;

extern "C" void* data_1047c7dc;

extern "C" void fn_03415584(void) {
    if (((s32)data_1046f550 == 0) && (fn_03414668() != 0)) {
        if ((void*)data_1047c728 != 0) {
            fn_03858080(data_1047c728);
        }
        if ((void*)data_1047c7dc != 0) {
            fn_03870a50(data_1047c7dc);
        }
    }
}

extern "C" unsigned int data_1046f57c;

extern "C" void fn_034168e0(int value) { data_1046f57c = value; }

extern "C" unsigned char data_1046f588;

extern "C" void fn_03417cc4(int value) { data_1046f588 = value; }

typedef unsigned int u32;

extern "C" void fn_036f33a8(void*);

extern "C" void fn_036f33c0(void*);

extern "C" char* data_1047bf14;

extern "C" u32 data_1046f564;

extern "C" void fn_03417e5c(void) {
    if ((u32)data_1046f564 > 2U) {
        fn_036f33a8(data_1047bf14);
        fn_036f33c0(data_1047bf14);
    }
}

extern "C" int data_1046f584;

extern "C" void fn_03418324(int value) { data_1046f584 = value; }

extern "C" int data_1046f54c;

extern "C" void fn_03419160(int value) { data_1046f54c = value; }

extern "C" int data_1046f554;

extern "C" void fn_0341924c(int value) { data_1046f554 = value; }

extern "C" int data_1046f558;

extern "C" void fn_03419258(int value) { data_1046f558 = value; }

extern "C" int data_1046f55c;

extern "C" void fn_03419264(int value) { data_1046f55c = value; }

extern "C" void fn_030dfefc(void* object, unsigned flags);

extern "C" void fn_0341a204(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_0341a258(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0341a26c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

struct Object;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037e58bc(Object*, unsigned);

extern "C" unsigned char data_102c1244[];

extern "C" void fn_0341a668(Object* self, int flags) {
    unsigned char* vtable = data_102c1244;
    if (self != 0) {
        *(unsigned char**)((char*)self + 24) = vtable;
        fn_037e58bc(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_0341a8c4(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}

extern "C" bool fn_0341a98c(void* p) { return true; }

extern "C" void fn_0341aa04(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_0341aa6c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" unsigned int fn_0341aac0(void) { return data_1046f57c; }

extern "C" void fn_0341aad0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_0341ab48(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_0341abb0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_031a2130(void*);

extern "C" void fn_031a21d0(void*);

extern "C" void fn_0367a274(void*);

extern "C" void fn_0367a294(void*);

extern "C" void* data_1046d224;

extern "C" void* data_1047be88;

extern "C" void fn_0341ac04(void) {
    fn_031a2130(data_1046d224);
    void* manager = data_1047be88;
    fn_0367a274(manager);
    fn_031a21d0(data_1046d224);
    fn_0367a294(data_1047be88);
}

extern "C" void fn_0341ac58(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_0340f03c(void);

extern "C" void fn_037c7b0c(void*);

extern "C" void* data_1046ca64;

extern "C" void* data_1047c318;

extern "C" void fn_0341ad40(void) {
    if ((void*)data_1047c318 != 0) {
        fn_037c7b0c(data_1047c318);
    }
    if (((void*)data_1046ca64 == 0) ||
        (((u32)(*(u32*)((char*)(data_1046ca64) + (0x18))) >> 0x14U) & 1)) {
        fn_0340f03c();
    }
}

extern "C" void fn_0341ad90(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_0341ae04(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0341af2c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_0341b000(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0341b0d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0341b130(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0341b144(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_0341b218(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0341b2ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_0341b314(void* p) { return 4; }

extern "C" void fn_0341b31c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0341b330(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_0341b404(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0341b4d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0341b65c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0341b7e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0341b7f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned* fn_0341b83c(unsigned* context, unsigned value1) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = value1;
    }
    return context;
}

extern "C" void fn_0341b880(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0341b894(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_0341ba58(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0341bb2c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0341bce8(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_0341bdbc(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0361e0e0(void*);

extern "C" unsigned char data_102c12a4[];

extern "C" void fn_0341bf08(void* self, int flags) {
    unsigned char* vtable = data_102c12a4;
    if (self != 0) {
        *(unsigned char**)((char*)self + 4) = vtable;
        fn_0361e0e0(*(void**)self);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10491394, data_10491398, data_102c149c, Pointer,
                            data_10485f00, data_10491374, data_102c110c, Pointer, data_10485ef8,
                            data_10491370, data_102c10ec, Pointer, data_10485ef4, data_10491324,
                            data_102c0e84);

extern "C" bool fn_0341bf64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" int fn_0341c060(void* p) { return 60; }

extern "C" int fn_0341c068(void* p) { return 128; }

extern "C" int fn_0341c1d0(void* p) { return 20; }

extern "C" int fn_0341c1d8(void* p) { return 4; }

extern "C" bool fn_0341c1e0(void* p) { return false; }

extern "C" int fn_0341c2f8(void* p) { return 316; }

extern "C" int fn_0341c6ac(void* p) { return 32; }

extern "C" int fn_0341c6b4(void* p) { return 4; }

extern "C" int fn_0341ca60(void* p) { return 44; }

extern "C" int fn_0341ca68(void* p) { return 8192; }

extern "C" int fn_0341ce14(void* p) { return 36; }

extern "C" int fn_0341ce1c(void* p) { return 4; }

extern "C" int fn_0341d200(void* p) { return 40; }

extern "C" int fn_0341d208(void* p) { return 4; }
