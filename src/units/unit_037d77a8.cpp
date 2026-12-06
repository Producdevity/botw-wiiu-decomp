#include "botw/ghs_intrinsics.h"
#include "botw/heap_manager.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" bool fn_037d33ec(void* p) { return false; }

extern "C" bool fn_037d3400(void* p) { return false; }

extern "C" void* fn_037d3408(void* p, unsigned v) {
    *(unsigned*)((char*)p + 12) = v;
    return (char*)p + 4;
}

extern "C" void fn_037d3414(void*, void* q) { *(int*)((char*)q + 0) = 0; }

extern "C" unsigned fn_037d3420(void* p) { return *(unsigned*)((char*)p + 8); }

typedef void (*Action)(void*, void*);

extern "C" void fn_037d344c(void* p) {
    char* self = (char*)p;
    void* target = *(void**)(self + 8);
    ((Action)(*(void* const* const*)((char*)target + 8))[11])(target, *(void**)(self + 4));
    *(int*)(self + 12) += 1;
}

extern "C" void fn_037d3498(void* p) {
    char* self = (char*)p;
    void* target = *(void**)(self + 8);
    ((Action)(*(void* const* const*)((char*)target + 8))[13])(target, *(void**)(self + 4));
    *(int*)(self + 12) = 0;
    __schedule_barrier();
    *(int*)(self + 8) = 0;
}

extern "C" bool fn_037d3674(void* p) { return false; }

extern "C" void* data_1046c920;

extern "C" void* fn_037d36f8(void* heap) {
    __schedule_barrier();
    if (heap == 0) {
        heap = data_1046c920;
        if (heap != 0) {
            heap = fn_030aa1ac(data_1046c8b0);
        }
    }
    return heap;
}

extern "C" void fn_037d38b8(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

typedef int s32;

extern "C" void fn_030a1d68(void*, int);

extern "C" void* data_1047c348;

extern "C" void fn_037d396c(void) {
    if ((void*)data_1047c348 != 0) {
        fn_030a1d68((*(void**)((char*)(data_1047c348) + (0x5C))), (s32)data_1047c348);
        data_1047c348 = 0;
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048f544, data_10490d1c, data_1031d0bc, Token,
                            data_10486208, data_10490b24, data_1031d0ac, Token, data_104861f8,
                            data_10490b20, data_1031d09c);

extern "C" bool fn_037d3b0c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int data_1047c34c;

extern "C" void fn_037d3fd4(int value) { data_1047c34c = value; }

extern "C" void fn_0309fab4(int);

extern "C" void fn_037d4ac4(void* object) { fn_0309fab4(*(int*)((char*)object + 1000)); }

extern "C" unsigned char data_1031d268[];

extern "C" unsigned char data_1031d288[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0309f8cc(void*);

extern "C" void fn_030a5ab4(void* object, unsigned flags);

namespace {
struct DualVtableDestroyTarget {
    unsigned char unknown_0[0x1C];
    unsigned char member[0xC];
    const void* second_vtable;
    unsigned char unknown_2c[0x24];
    const void* vtable;
};
} // namespace

extern "C" void fn_037d4acc(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        static_cast<DualVtableDestroyTarget*>(object)->vtable = data_1031d268;
        static_cast<DualVtableDestroyTarget*>(object)->second_vtable = data_1031d288;
        fn_0309f8cc(object);
        fn_030a5ab4(static_cast<DualVtableDestroyTarget*>(object)->member, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_037d4c90(void* storage);

extern "C" const unsigned char data_1031d5cc[];

extern "C" void* data_1047c350;

extern "C" Disposer* data_1047c354;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1031d5cc;
    }
};
} // namespace

extern "C" void* fn_037d4db8(void* heap) {
    if (data_1047c350 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0xc4, heap, 4));
        data_1047c354 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_037d4c90(instance);
        }
        data_1047c350 = instance;
    }
    return data_1047c350;
}

extern "C" void fn_037d5d94(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_037d5da8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_037d5e7c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037d60d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037d68cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03626148(void* object, unsigned flags);

extern "C" void fn_037d69dc(void* object, unsigned flags) {
    teardown::destroy<fn_03626148, 0, 0>(object, flags);
}

extern "C" void* fn_037d6bd0(void* p) { return (char*)p + 12; }

extern "C" void fn_037d6bec(void* p, const void* q) {
    *(unsigned*)((char*)p + 4) = *(const unsigned*)((const char*)q + 0);
}

extern "C" void fn_037d6c4c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_037d6cd4(const unsigned* value) { return *value; }

extern "C" bool fn_037d6ce8(void* p) { return false; }

extern "C" bool fn_037d6cf0(void* p) { return false; }

extern "C" void fn_037d6df0(void* object, unsigned flags) {
    teardown::destroy<fn_03626148, 0, 0>(object, flags);
}

extern "C" void fn_037d6ee8(void* p, const void* q) {
    *(unsigned*)((char*)p + 4) = *(const unsigned*)((const char*)q + 0);
}

extern "C" unsigned fn_03627350(void* p);

extern "C" unsigned fn_037d71dc(void* object) {
    return fn_03627350(*(char**)((char*)object + 300));
}

extern "C" unsigned fn_03627ddc(void* p);

extern "C" void fn_037d71ec(void* object, int) { fn_03627ddc(*(char**)((char*)object + 300)); }

namespace {
struct InferredObject {
    unsigned char unknown_0[152];
    unsigned char value;
};
} // namespace

extern "C" unsigned int fn_037d7204(const void* raw) {
    const InferredObject* object = static_cast<const InferredObject*>(raw);
    return ((static_cast<unsigned int>(object->value) >> 3) & 0x1u);
}

extern "C" unsigned int fn_037d7470(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 7) & 0x1u);
}

extern "C" unsigned int fn_037d747c(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 6) & 0x1u);
}

extern "C" void fn_037d7aa0(void* p) { *((unsigned char*)p + 116) = 1; }

extern "C" void fn_037d7b44(void* p) { *((unsigned char*)p + 116) = 1; }

extern "C" unsigned char fn_037d7b50(void* p) { return *((unsigned char*)p + 116); }

extern "C" void fn_037d7b58(void* p, unsigned v) { *(unsigned*)((char*)p + 120) = v; }

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_1031dad4;

namespace {
struct VtableHolder {
    s32 value;
    s32* vtable;
};
} // namespace

extern "C" void fn_037d7f24(void* storage) {
    VtableHolder* object = (VtableHolder*)storage;
    if (object != 0 || (object = (VtableHolder*)fn_0308e578(8U), object != 0)) {
        object->value = 0;
        object->vtable = &data_1031dad4;
    }
}

extern "C" void fn_037d7f6c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_037d7f80(unsigned* destination, unsigned value) { *destination = value; }

extern "C" void fn_037d83b4(void* p, unsigned v) { *(unsigned*)((char*)p + 8) = v; }

extern "C" void fn_037d840c(void* p, unsigned v) { *(unsigned*)((char*)p + 24) = v; }

extern "C" void fn_037d8414(void* p, unsigned v) { *(unsigned*)((char*)p + 20) = v; }

extern "C" void fn_037d841c(void* p) { *(int*)((char*)p + 28) = 2; }

extern "C" void fn_037d8428(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

extern "C" void fn_037d8430(void* p) { *(int*)((char*)p + 28) = 5; }

extern "C" void fn_037d8504(void* p) { *(int*)((char*)p + 28) = 4; }

extern "C" void fn_037d8510(void* p) { *(int*)((char*)p + 28) = 6; }

extern "C" unsigned char fn_037d88f4(void* p) { return *((unsigned char*)p + 0); }

extern "C" unsigned fn_037d8968(void* p) { return *(unsigned*)((char*)p + 8); }

extern "C" void fn_037d89d4(void* p) { *(int*)((char*)p + 28) = 1; }

extern "C" void fn_037d8a90(void* p) { *(int*)((char*)p + 28) = 3; }

extern "C" void fn_037d8a9c(void* p, unsigned char v) { *((unsigned char*)p + 0) = v; }

extern "C" bool fn_037d8ae0(void* p) { return true; }

extern "C" bool fn_037d8eac(void* object) { return (*(int*)((char*)object + 288)) > 0; }

extern "C" unsigned char fn_037d8ec0(void* p) { return *((unsigned char*)p + 1); }

extern "C" int fn_037d91ec(void* object) {
    return ((*(unsigned char*)((char*)object + 1)) + 1) & 1;
}
