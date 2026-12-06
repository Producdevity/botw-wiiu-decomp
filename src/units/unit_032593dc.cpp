#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/byte_flags.h"
#include "botw/heap_manager.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030b7184(void*, unsigned);

extern "C" unsigned char data_10298eb0[];

extern "C" void fn_0323ecd8(void* self, int flags) {
    unsigned char* vtable = data_10298eb0;
    if (self != 0) {
        *(unsigned char**)self = vtable;
        fn_030b7184(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" int fn_032492d0(void* p) { return 4; }

extern "C" void fn_032492d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_032492ec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_032493c0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03249494(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_032494a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_032494bc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03249590(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03249664(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03249678(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0324968c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03249760(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03249834(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned fn_0324987c(void* p) { return *(unsigned*)((char*)p + 8); }

extern "C" void fn_03249884(void* p, unsigned v) { *(unsigned*)((char*)p + 8) = v; }

extern "C" unsigned char fn_0324988c(void* p) { return *((unsigned char*)p + 4); }

extern "C" void* fn_032498b0(void* p) { return (char*)p + 5; }

extern "C" int fn_032498dc(unsigned char* obj) {
    unsigned char* inner = *(unsigned char**)(obj + 12);
    if (inner == 0) {
        return -1;
    }
    return *(int*)(inner + 8);
}

extern "C" void* fn_032498f4(void* p) { return (char*)p + 6; }

extern "C" void fn_032498fc(void* object, void* other) {
    *(unsigned char*)((char*)object + 6) = *(unsigned char*)other;
}

typedef int s32;

namespace {
struct MemberQueryTarget {
    unsigned char unknown_0[0x7];
    unsigned char member[1];
};
} // namespace

extern "C" int fn_0324d56c(void*);

extern "C" int fn_0324d61c(void*, void*);

extern "C" s32 fn_03249908(void* object) {
    s32 result = 0;
    if (fn_0324d56c(object) != 0) {
        result = fn_0324d61c(object, static_cast<MemberQueryTarget*>(object)->member);
    }
    return result;
}

extern "C" int fn_0324d56c(void* object);

extern "C" void fn_0324d5c4(void* object, void* member, void* arg);

extern "C" void fn_0324995c(char* object, void* arg) {
    if (fn_0324d56c(object)) {
        char* member = object + 7;
        fn_0324d5c4(object, member, arg);
    }
}

extern "C" int fn_03249a94(void* object) { return (*(unsigned char*)((char*)object + 7)) & 1; }

extern "C" void* fn_03249aa0(void* p) { return (char*)p + 7; }

typedef void (*Fn)(void*);

extern "C" unsigned fn_03249b98(void* p) {
    void* const* vt = *(void* const**)((char*)p + 0);
    ((Fn)vt[31])(p);
    return 0;
}

extern "C" unsigned fn_03249bc8(void* p) { return *(unsigned*)((char*)p + 24); }

extern "C" void fn_03249bd0(void* p, unsigned v) { *(unsigned*)((char*)p + 24) = v; }

extern "C" unsigned char fn_03249bd8(void* p) { return *((unsigned char*)p + 4); }

extern "C" void* fn_03249bfc(void* p) { return (char*)p + 5; }

extern "C" int fn_03249c28(unsigned char* obj) {
    unsigned char* inner = *(unsigned char**)(obj + 28);
    if (inner == 0) {
        return -1;
    }
    return *(int*)(inner + 8);
}

extern "C" void* fn_03249c40(void* p) { return (char*)p + 8; }

extern "C" unsigned fn_03249d5c(void* p) { return *(unsigned*)((char*)p + 20); }

extern "C" void* fn_03249d64(void* p) { return (char*)p + 20; }

namespace {
struct Vtable {
    unsigned char unknown_0[0x8C];
    int (*getValue)();
};
} // namespace

extern "C" int fn_03249d6c(void** object, int* value) {
    int (*getValue)() = static_cast<Vtable*>(*object)->getValue;
    return (*value ^ getValue()) == 0;
}

extern "C" unsigned fn_03249e58(void* p) {
    void* const* vt = *(void* const**)((char*)p + 0);
    ((Fn)vt[31])(p);
    return 0;
}

extern "C" unsigned fn_03249e88(void* p) { return *(unsigned*)((char*)p + 24); }

extern "C" void fn_03249e90(void* p, unsigned v) { *(unsigned*)((char*)p + 24) = v; }

extern "C" unsigned char fn_03249e98(void* p) { return *((unsigned char*)p + 4); }

extern "C" void* fn_03249ebc(void* p) { return (char*)p + 5; }

extern "C" int fn_03249ee8(unsigned char* obj) {
    unsigned char* inner = *(unsigned char**)(obj + 28);
    if (inner == 0) {
        return -1;
    }
    return *(int*)(inner + 8);
}

extern "C" void* fn_03249f00(void* p) { return (char*)p + 8; }

extern "C" void fn_03249f08(void* p, const void* q) {
    *(float*)((char*)p + 8) = *(const float*)((const char*)q + 0);
    *(float*)((char*)p + 12) = *(const float*)((const char*)q + 4);
    *(float*)((char*)p + 16) = *(const float*)((const char*)q + 8);
}

extern "C" float fn_0324a02c(void* p) { return *(float*)((char*)p + 20); }

extern "C" void* fn_0324a034(void* p) { return (char*)p + 20; }

extern "C" unsigned fn_0324a128(void* p) {
    void* const* vt = *(void* const**)((char*)p + 0);
    ((Fn)vt[31])(p);
    return 0;
}

extern "C" unsigned fn_0324a158(void* p) { return *(unsigned*)((char*)p + 184); }

extern "C" void fn_0324a160(void* p, unsigned v) { *(unsigned*)((char*)p + 184) = v; }

extern "C" unsigned char fn_0324a168(void* p) { return *((unsigned char*)p + 4); }

extern "C" void* fn_0324a18c(void* p) { return (char*)p + 5; }

extern "C" int fn_0324a1b8(unsigned char* obj) {
    unsigned char* inner = *(unsigned char**)(obj + 188);
    if (inner == 0) {
        return -1;
    }
    return *(int*)(inner + 8);
}

extern "C" void* fn_0324a1d0(void* p) { return (char*)p + 8; }

extern "C" void* fn_0324a848(void* p) { return (char*)p + 140; }

extern "C" unsigned fn_0324ad4c(void* p) {
    void* const* vt = *(void* const**)((char*)p + 0);
    ((Fn)vt[31])(p);
    return 0;
}

extern "C" unsigned fn_0324ad7c(void* p) { return *(unsigned*)((char*)p + 312); }

extern "C" void fn_0324ad84(void* p, unsigned v) { *(unsigned*)((char*)p + 312) = v; }

extern "C" unsigned char fn_0324ad8c(void* p) { return *((unsigned char*)p + 4); }

extern "C" void* fn_0324adb0(void* p) { return (char*)p + 5; }

extern "C" int fn_0324addc(unsigned char* obj) {
    unsigned char* inner = *(unsigned char**)(obj + 316);
    if (inner == 0) {
        return -1;
    }
    return *(int*)(inner + 8);
}

extern "C" void* fn_0324adf4(void* p) { return (char*)p + 8; }

extern "C" void* fn_0324b46c(void* p) { return (char*)p + 236; }

extern "C" unsigned fn_0324b970(void* p) {
    void* const* vt = *(void* const**)((char*)p + 0);
    ((Fn)vt[31])(p);
    return 0;
}

extern "C" unsigned fn_0324b9a0(void* p) { return *(unsigned*)((char*)p + 1080); }

extern "C" void fn_0324b9a8(void* p, unsigned v) { *(unsigned*)((char*)p + 1080) = v; }

extern "C" unsigned char fn_0324b9b0(void* p) { return *((unsigned char*)p + 4); }

extern "C" void* fn_0324b9d4(void* p) { return (char*)p + 5; }

extern "C" int fn_0324ba00(unsigned char* obj) {
    unsigned char* inner = *(unsigned char**)(obj + 1084);
    if (inner == 0) {
        return -1;
    }
    return *(int*)(inner + 8);
}

extern "C" void* fn_0324ba18(void* p) { return (char*)p + 8; }

extern "C" void* fn_0324c090(void* p) { return (char*)p + 812; }

extern "C" unsigned fn_0324c594(void* p) {
    void* const* vt = *(void* const**)((char*)p + 0);
    ((Fn)vt[31])(p);
    return 0;
}

extern "C" unsigned fn_0324c5c4(void* p) { return *(unsigned*)((char*)p + 40); }

extern "C" void fn_0324c5cc(void* p, unsigned v) { *(unsigned*)((char*)p + 40) = v; }

extern "C" unsigned char fn_0324c5d4(void* p) { return *((unsigned char*)p + 4); }

extern "C" void* fn_0324c5f8(void* p) { return (char*)p + 5; }

extern "C" int fn_0324c624(unsigned char* obj) {
    unsigned char* inner = *(unsigned char**)(obj + 44);
    if (inner == 0) {
        return -1;
    }
    return *(int*)(inner + 8);
}

extern "C" void* fn_0324c63c(void* p) { return (char*)p + 8; }

extern "C" void* fn_0324c7e8(void* p) { return (char*)p + 32; }

extern "C" unsigned fn_0324c930(void* p) {
    void* const* vt = *(void* const**)((char*)p + 0);
    ((Fn)vt[31])(p);
    return 0;
}

extern "C" unsigned fn_0324c960(void* p) { return *(unsigned*)((char*)p + 56); }

extern "C" void fn_0324c968(void* p, unsigned v) { *(unsigned*)((char*)p + 56) = v; }

extern "C" unsigned char fn_0324c970(void* p) { return *((unsigned char*)p + 4); }

extern "C" void* fn_0324c994(void* p) { return (char*)p + 5; }

extern "C" int fn_0324c9c0(unsigned char* obj) {
    unsigned char* inner = *(unsigned char**)(obj + 60);
    if (inner == 0) {
        return -1;
    }
    return *(int*)(inner + 8);
}

extern "C" void* fn_0324c9d8(void* p) { return (char*)p + 8; }

typedef float f32;

namespace {
struct Target {
    char unknown_0[8];
    f32 values[9];
};
} // namespace

extern "C" void fn_0324c9e0(void* object, void* source) {
    f32* input = reinterpret_cast<f32*>(source);
    Target* target = reinterpret_cast<Target*>(object);
    for (int i = 0; i < 9; ++i)
        target->values[i] = input[i];
}

extern "C" void* fn_0324cba8(void* p) { return (char*)p + 44; }

extern "C" unsigned fn_0324cd40(void* p) {
    void* const* vt = *(void* const**)((char*)p + 0);
    ((Fn)vt[31])(p);
    return 0;
}

extern "C" unsigned fn_0324cd70(void* p) { return *(unsigned*)((char*)p + 72); }

extern "C" void fn_0324cd78(void* p, unsigned v) { *(unsigned*)((char*)p + 72) = v; }

extern "C" unsigned char fn_0324cd80(void* p) { return *((unsigned char*)p + 4); }

extern "C" void* fn_0324cda4(void* p) { return (char*)p + 5; }

extern "C" int fn_0324cdd0(unsigned char* obj) {
    unsigned char* inner = *(unsigned char**)(obj + 76);
    if (inner == 0) {
        return -1;
    }
    return *(int*)(inner + 8);
}

extern "C" void* fn_0324cde8(void* p) { return (char*)p + 8; }

extern "C" void* fn_0324d000(void* p) { return (char*)p + 56; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0324d12c(void* context) {
    if (!context)
        context = fn_0308e578(1);
    if (context) {
        *static_cast<unsigned char*>(context) = 0;
    }
    return context;
}

extern "C" void fn_0324d168(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" unsigned int fn_0324d1a0(const InferredObject* object) {
    return (static_cast<unsigned int>(object->value) & 0x1u);
}

struct Opaque_0324d1d0 {
    unsigned char value;
};

extern "C" unsigned int fn_0324d1d0(const Opaque_0324d1d0* object) {
    return ((static_cast<unsigned int>(object->value) >> 1) & 0x1u);
}

extern "C" unsigned int fn_0324d200(const ByteFlags* object) {
    return ((static_cast<unsigned int>(object->value) >> 2) & 0x1u);
}

struct Opaque_0324d230 {
    unsigned char value;
};

extern "C" unsigned int fn_0324d230(const Opaque_0324d230* object) {
    return ((static_cast<unsigned int>(object->value) >> 3) & 0x1u);
}

extern "C" unsigned int fn_0324d260(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 4) & 0x1u);
}

extern "C" unsigned int fn_0324d27c(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 5) & 0x7u);
}

extern "C" int fn_0324d668() { return 0; }

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_0324dc84(void* storage);

extern "C" const unsigned char data_102994d8[];

extern "C" void* data_1046d618;

extern "C" Disposer* data_1046d61c;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_102994d8;
    }
};
} // namespace

extern "C" void* fn_0324e6ac(void* heap) {
    if (data_1046d618 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x1440, heap, 4));
        data_1046d61c = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_0324dc84(instance);
        }
        data_1046d618 = instance;
    }
    return data_1046d618;
}

extern "C" void fn_0324f138(void*, int);

extern "C" void fn_0324f16c(void* object) {
    fn_0324f138(object, *(int*)(*(char**)(*(char**)((char*)object + 2332) + 20)));
}

extern "C" void fn_0324fe1c(void* object) {
    unsigned int flags = *(unsigned short*)((char*)object + 204);
    flags &= ~0x100;
    *(unsigned short*)((char*)object + 204) = flags;
}

extern "C" void fn_0324fe2c(void* object) {
    unsigned int flags = *(unsigned short*)((char*)object + 204);
    flags &= ~8;
    *(unsigned short*)((char*)object + 204) = flags;
}

extern "C" void* fn_0434c000(void*, int, unsigned);

namespace {
struct Buffer {
    char unknown_0[0x1C];
    int busy;
    char unknown_20[0x924 - 0x20];
    unsigned size;
    char unknown_928[0xA70 - 0x928];
    void* data;
};
} // namespace

extern "C" int fn_032516ac(void* object) {
    void* data;

    if (((Buffer*)object)->busy != 0 || (data = ((Buffer*)object)->data, data == 0)) {
        return 0;
    }
    fn_0434c000(data, 0, ((Buffer*)object)->size);
    return 1;
}

extern "C" void fn_03258ecc(unsigned char* object) {
    int* values = reinterpret_cast<int*>(object + 216);
    for (unsigned i = 0; i < 32; ++i)
        values[i] = -1;
}

extern "C" void fn_03259bd8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03259bec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03259cc0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03259d94(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03259da8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03259dbc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03259e90(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03259f64(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0325a13c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0325a150(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0325a164(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0325a238(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0325a334(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0325a408(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0325a41c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0325a5e0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0325a6b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10485f00, data_10491374, data_102990a0, Token,
                            data_10485ef8, data_10491370, data_10299020, Token, data_10485ef4,
                            data_10491324, data_10298f00);

extern "C" bool fn_0325a6c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_0325a784(void* p) { return 20; }

extern "C" int fn_0325a78c(void* p) { return 4; }

extern "C" int fn_0325a890(void* p) { return 36; }

extern "C" int fn_0325a898(void* p) { return 4; }
