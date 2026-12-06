#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/heap_manager.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_03ae7894(void* p) { return false; }

extern "C" bool fn_03ae789c(void* p) { return false; }

extern "C" bool fn_03ae78a4(void* p) { return false; }

extern "C" bool fn_03ae78ac(void* p) { return false; }

extern "C" void fn_03ae78b8(void*, void*) {}

extern "C" void fn_03ae78bc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03ae78f8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03ae79cc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03ae7aa0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03ae8458(void* storage);

extern "C" const unsigned char data_1036df90[];

extern "C" void* data_1047ec78;

extern "C" Disposer* data_1047ec7c;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1036df90;
    }
};
} // namespace

extern "C" void* fn_03ae8654(void* heap) {
    if (data_1047ec78 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x398, heap, 4));
        data_1047ec7c = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03ae8458(instance);
        }
        data_1047ec78 = instance;
    }
    return data_1047ec78;
}

namespace {
struct InferredObject {
    unsigned char unknown_0[252];
    unsigned char value;
};
} // namespace

extern "C" bool fn_03ae9688(const InferredObject* object) { return object->value == 1u; }

extern "C" void fn_030bb668(void*);

extern "C" void fn_03aea31c(char* object) { fn_030bb668(object + 816); }

extern "C" void fn_030bb69c(void*);

extern "C" void fn_03aea324(char* object) { fn_030bb69c(object + 816); }

namespace {
struct FirstSecondForwardTarget {
    char unknown_0[0xC];
    void* first;
    char unknown_10[0x10];
    void* second;
};
} // namespace

extern "C" void fn_030c078c(void*, void*, void*);

extern "C" void fn_030c44cc(void*, void*, void*);

extern "C" void fn_03aea874(void* object, void* second, void* third) {
    fn_030c078c(static_cast<FirstSecondForwardTarget*>(object)->first, second, third);
    fn_030c44cc(static_cast<FirstSecondForwardTarget*>(object)->second, second,
                static_cast<FirstSecondForwardTarget*>(object)->first);
}

extern "C" unsigned fn_03aea8c0(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" void fn_03bf66b8(void*);

extern "C" void fn_03aed030(void* object, int value) {
    *(int*)((char*)object + 84) = value;
    fn_03bf66b8((char*)object + 68);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void fn_03aed030(void* object, int value);

extern "C" void fn_03aed03c(void*);

extern "C" void fn_03bf6638(void*);

namespace {
struct Instance {
    char unknown_0[2];
    short flags;
    char unknown_4[0x40];
    char member[1];
};
} // namespace

extern "C" void* fn_03aed070(void* object) {
    Instance* instance;

    instance = (Instance*)object;
    if (instance == 0) {
        instance = (Instance*)fn_0308e578(0x6CU);
    }
    if (instance != 0) {
        instance->flags = 0;
        fn_03bf6638(instance->member);
        fn_03aed030(instance, 16);
        fn_03aed03c(instance);
    }
    return instance;
}

extern "C" void fn_03bf6b2c(void*);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03aed144(char* self, unsigned flags) {
    if (self != 0) {
        fn_03bf6b2c(self + 0x44);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" unsigned fn_03aed6e0(void* p) { return *(unsigned*)((char*)p + 84); }

extern "C" void fn_03bf6918(void*, int, int);

extern "C" void fn_03aed774(void* object, int value) {
    fn_03bf6918((char*)object + 68, *(int*)((char*)object + 80), value);
}

extern "C" void fn_03bf668c(int value, int result);

extern "C" void fn_03aed7c4(int value, int index) { fn_03bf668c(value + 68, index); }

extern "C" unsigned fn_03aed900(void* p) { return *(unsigned*)((char*)p + 76); }

extern "C" unsigned short fn_03aed910(void* object, int value) {
    return *(unsigned short*)(*(char**)((char*)object + (value << 2) + 4) + 12);
}

extern "C" void fn_03aee2cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03a4d6dc(void*);

extern "C" void fn_03aee760(void* object, s32 flags) {
    if (object != 0) {
        fn_03a4d6dc(object);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_03af1534(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03af1548(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03af161c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03af1874(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03af196c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03af1980(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03af1a34(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03af1b08(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03af1bdc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03af1dc0(void* p) { return true; }

extern "C" bool fn_03af1dcc(void* p) { return true; }

extern "C" void fn_03af1df4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03af1e08(void* p) { return true; }

extern "C" int fn_03af6dd8(void* p) { return -1; }

extern "C" void fn_03af6de0(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

extern "C" bool fn_03af6ebc(void* p) { return false; }

extern "C" int fn_03af7be8(void* p) { return -1; }

extern "C" void fn_03af7bf0(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

extern "C" bool fn_03af7ccc(void* p) { return false; }

extern "C" int fn_03af8a60(void* p) { return -1; }

extern "C" void fn_03af8a68(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

extern "C" bool fn_03af8b44(void* p) { return false; }

typedef unsigned int u32;

extern "C" void fn_03a8431c(void*, int, void*);

extern "C" void fn_03a84518(void*, void*, void*, void*);

extern "C" void fn_03a8458c(void*);

extern "C" s32 data_1047ebc0;

extern "C" void fn_03af8e70(u32 address, void* context) {
    fn_03a8431c((void*)(address + 0x1C), 1, context);
    fn_03a84518((void*)(address + 0x1C), 0, (void*)(data_1047ebc0 + 0xC80), 0);
    fn_03a8458c((void*)(address + 0x1C));
}

extern "C" void fn_03af9780(u32 address, void* context) {
    fn_03a8431c((void*)(address + 0x20), 1, context);
    fn_03a84518((void*)(address + 0x20), 0, (void*)(data_1047ebc0 + 0x1914), 0);
    fn_03a8458c((void*)(address + 0x20));
}

extern "C" void fn_03afb2e8(u32 address, void* context) {
    fn_03a8431c((void*)(address + 0x1C), 1, context);
    fn_03a84518((void*)(address + 0x1C), 0, (void*)(data_1047ebc0 + 0x448), 0);
    fn_03a8458c((void*)(address + 0x1C));
}

extern "C" void fn_03afd564(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain, Pointer, data_10486724, data_10493a70, data_1036ee60,
                                    Pointer, data_10486778, data_10493ad8, data_1036ee90, Pointer,
                                    data_10486774, data_10493ad4, data_1036ede8);

extern "C" bool fn_03afd648(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_03afd704(void* p) { return false; }

extern "C" void fn_03afe39c(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

extern "C" bool fn_03afe538(void* p) { return true; }

extern "C" void fn_03aff238(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

extern "C" int fn_03aff3d4(void* p) { return 2; }

extern "C" void fn_03b00c28(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b00cf4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b00d38(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03b00d7c(void* p) { return true; }

extern "C" void fn_03b01294(void*) {}

extern "C" void fn_03b01298(void*, void*) {}

extern "C" void fn_03b05e70(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03b05e84(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03b05f58(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03b06180(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b07154(void*) {}

extern "C" void fn_03b07158(void*, void*) {}

extern "C" void fn_03b09b3c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03b09b50(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03b09c24(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03b09e4c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b0b5c0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b0b5d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b0b684(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03b0b698(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03b0b76c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" unsigned char fn_03b0b9bc(void* p) { return *((unsigned char*)p + 20); }

extern "C" bool fn_03b0b9c4(void* p) { return true; }

extern "C" bool fn_03b0b9d0(void* p) { return true; }

extern "C" void fn_03b0b9f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03b0ba0c(void* p) { return true; }

extern "C" void* fn_03b11080(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" void fn_03b11188(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03b111d8(void* p) { return true; }

extern "C" bool fn_03b111e4(void* p) { return true; }

extern "C" void fn_03b1120c(float* output, const float* matrix) {
    output[0] = matrix[0];
    output[1] = matrix[4];
    output[2] = matrix[8];
    output[3] = matrix[12];
    output[4] = matrix[1];
    output[5] = matrix[5];
    output[6] = matrix[9];
    output[7] = matrix[13];
    output[8] = matrix[2];
    output[9] = matrix[6];
    output[10] = matrix[10];
    output[11] = matrix[14];
    output[12] = matrix[3];
    output[13] = matrix[7];
    output[14] = matrix[11];
    output[15] = matrix[15];
}
