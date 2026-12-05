#include "botw/heap_manager.h"
#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1046bd90;

extern "C" int fn_03046fb4() { return data_1046bd90; }

extern "C" void fn_03046fc0() {}

extern "C" void fn_03046fc4() {}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03046fc8(void* storage);

extern "C" const unsigned char data_10259b64[];

extern "C" void* data_1046bd94;

extern "C" Disposer* data_1046bd98;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_10259b64;
    }
};
} // namespace

extern "C" void* fn_03047044(void* heap) {
    if (data_1046bd94 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x1ac, heap, 4));
        data_1046bd98 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03046fc8(instance);
        }
        data_1046bd94 = instance;
    }
    return data_1046bd94;
}

extern "C" void fn_0304cc00(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" int data_1025a7ec;

namespace {
struct Object {
    char padding_0[0x4079C];
    char block_4079c[1];
};
} // namespace

extern "C" void fn_0304cd84(void* object) {
    struct {
        const void* first;
        const void* second;
    } pair;

    pair.second = &data_10263910;
    pair.first = &data_1025a7ec;
    fn_0304cc00(object, ((Object*)object)->block_4079c, &pair.first);
}

typedef int s32;

extern "C" void fn_02ea3a70(void*);

extern "C" void fn_030513f8(void*, void*);

extern "C" void* data_104698f8;

extern "C" s32 data_105481c8;

extern "C" void fn_03051508(void* object) {
    if ((void*)data_104698f8 != 0) {
        fn_02ea3a70(data_104698f8);
    }
    fn_030513f8(object, &data_105481c8);
}

extern "C" void fn_030551a0(void* p) {
    *(unsigned*)((char*)p + 264196) = 3;
    *(unsigned*)((char*)p + 264200) = 1;
}

extern "C" int fn_02e8f654(void*);

extern "C" int fn_03089518(void);

extern "C" void* data_104698d0;

extern "C" unsigned char fn_03055908(void) {
    int result = 0;
    if (fn_02e8f654(data_104698d0) != 0 && fn_03089518() == 0) {
        result = 1;
    }
    return result;
}

typedef unsigned char u8;

typedef float f32;

extern "C" int fn_03078c14(void);

extern "C" float fn_03078c9c(void);

extern "C" f32 data_1025a66c;

extern "C" u8 fn_03056820(void) {
    s32 result = 0;
    if ((fn_03078c14() != 0) && (fn_03078c9c() != data_1025a66c)) {
        result = 1;
    }
    return result;
}

extern "C" void fn_0304796c(void*);

extern "C" void fn_030479bc(void*);

extern "C" void fn_03047a0c(void*);

extern "C" void fn_03047a6c(void*);

extern "C" void fn_03058e40(void* object) {
    fn_0304796c(object);
    fn_030479bc(object);
    fn_03047a0c(object);
    fn_03047a6c(object);
}

extern "C" void fn_03054d98(int, int);

extern "C" void fn_03059300(int value) { fn_03054d98(value, 0); }

extern "C" void fn_0305930c(void* object) { *(int*)((char*)object + 264200) = 8; }

extern "C" void fn_03059320(void* p) {
    *(unsigned*)((char*)p + 264196) = 4;
    *(unsigned*)((char*)p + 264200) = 1;
}

extern "C" bool fn_03059bc0(void* p) {
    int v = *(int*)((char*)p + 265428);
    return v > 0;
}

extern "C" bool fn_03059d18(void* object) {
    return (*(unsigned char*)((char*)object + 265643)) != 0;
}

extern "C" void fn_030509f4(void*, int);

extern "C" void fn_03059d2c(int value) { fn_030509f4((void*)value, 2); }

extern "C" void fn_03059d34(int value) { fn_030509f4((void*)value, 0); }

extern "C" void fn_0305ac8c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_0305b148(void* memory, void* payload) {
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

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" int fn_0305b348(BufferedSafeString* self, const SafeString* source, int copyLength) {
    char* destination = self->string;
    const char* text = safe_string_cstr(source);
    if (destination == text)
        return 0;
    if (copyLength < 0)
        copyLength = safe_string_length(source);
    int size = self->size;
    if (copyLength >= size)
        copyLength = size - 1;
    fn_0434bff8((int)destination, (int)text, copyLength, 0);
    destination[copyLength] = data_10263a00[0];
    return copyLength;
}

extern "C" void fn_0305b4c4(float* output, const float* input) {
    output[0] = input[0];
    output[1] = input[1];
}

extern "C" void fn_0305b588(float* output, const float* input) {
    output[0] = input[0];
    output[1] = input[1];
    output[2] = input[2];
}

extern "C" void fn_0305b678(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0305b68c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0305b760(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0305b834(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0305b9b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0305b9cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0305bb50(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0305bb64(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0305bb78(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f4c3c0(int, int, int, int);

extern "C" void fn_0305bb8c(void* object, int value) {
    fn_02f4c3c0((int)object, value, *(unsigned char*)((char*)object + 166),
                *(unsigned short*)((char*)object + 164));
}

extern "C" void* fn_0305bb98(void* object, int value) { return (char*)object + (value << 2); }

extern "C" void fn_0305bba4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0305bbb8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0305bc8c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0305bd60(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0305bdc8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0305be9c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0305bf70(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0305c044(BufferedSafeString* self, const SafeString* other) {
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

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10485f00, data_10491374, data_10259d60, Token,
                            data_10485ef8, data_10491370, data_10259d40, Token, data_10485ef4,
                            data_10491324, data_10259b98);

extern "C" bool fn_0305c130(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_0305c1ec(void* p) { return 20; }

extern "C" int fn_0305c1f4(void* p) { return 4; }

extern "C" int fn_0305c2f8(void* p) { return 372; }

extern "C" int fn_0305c300(void* p) { return 8192; }

extern "C" int fn_0305c4a8(void* p) { return 372; }

extern "C" int fn_0305c4b0(void* p) { return 8192; }

extern "C" int fn_0305c67c(void* p) { return 208; }

extern "C" int fn_0305c684(void* p) { return 8192; }

extern "C" int fn_0305c82c(void* p) { return 372; }

extern "C" int fn_0305c834(void* p) { return 8192; }

extern "C" int fn_0305c9dc(void* p) { return 208; }

extern "C" int fn_0305c9e4(void* p) { return 8192; }

extern "C" int fn_0305cb8c(void* p) { return 208; }

extern "C" int fn_0305cb94(void* p) { return 8192; }

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0305cd18(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" unsigned fn_0305d268(void* p) { return *(unsigned*)((char*)p + 20); }

extern "C" unsigned fn_0305d498(void* p) { return *(unsigned*)((char*)p + 20); }
