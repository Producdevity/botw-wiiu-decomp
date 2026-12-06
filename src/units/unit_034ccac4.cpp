#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_034c8384(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034c8398(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034c840c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034c8554(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_034c8608(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_034c86dc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034c87b0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_034c87c4(void* p) { return true; }

extern "C" bool fn_034c87d0(void* p) { return true; }

extern "C" bool fn_034c87f8(void* p) { return true; }

extern "C" void fn_034c8828(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_034c96f0(void* p) { return true; }

extern "C" bool fn_034c9720(void* p) { return true; }

extern "C" bool fn_034c972c(void* p) { return true; }

extern "C" void fn_034c9754(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034ceea0(void* object, unsigned flags);

extern "C" void fn_034c98c8(void* object, unsigned flags) {
    teardown::destroy<fn_034ceea0, 0, 0>(object, flags);
}

struct FlagIndex {
    int value;
};
typedef char FlagIndexSize[sizeof(FlagIndex) == 4 ? 1 : -1];

struct FlagWords {
    unsigned char unknown_0[0x48];
    unsigned words[2];
};

extern "C" unsigned fn_0332ebe4(FlagIndex flag);

extern "C" unsigned fn_0332ec0c(FlagIndex flag);

extern "C" bool fn_034c9b08(FlagWords* flags, unsigned word, FlagIndex flag);

extern "C" void fn_034c9b4c(FlagWords* flags, FlagIndex flag) {
    int first = 0;
    unsigned word = fn_0332ebe4(flag);
    if (fn_034c9b08(flags, word, flag)) {
        unsigned mask = fn_0332ec0c(flag);
        unsigned* target = &flags->words[first];
        if (word < 2)
            target = &flags->words[word];
        *target |= mask;
    }
}

extern "C" void fn_034c9d94(void* p, const void* q) {
    *(unsigned*)((char*)p + 28) = *(const unsigned*)((const char*)q + 0);
}

extern "C" unsigned fn_034c9da0(void* p) { return *(unsigned*)((char*)p + 28); }

extern "C" void fn_034c9da8(void* p, const void* q) {
    *(unsigned*)((char*)p + 140) = *(const unsigned*)((const char*)q + 0);
}

extern "C" void fn_034c9db4(void* p, unsigned char v) { *((unsigned char*)p + 106) = v; }

extern "C" void fn_034c9dbc(float* output, const float* input) {
    output[0] = input[0];
    output[1] = input[1];
    output[2] = input[2];
}

extern "C" void fn_034c9dd8(float* output, const float* input) {
    output[3] = input[0];
    output[4] = input[1];
    output[5] = input[2];
}

extern "C" void fn_034c9f54(void* object, int value) {
    if ((*(int*)((char*)object + 80)) != 1) {
        *(int*)((char*)object + 100) = value;
    }
}

extern "C" void fn_034ca034(const float* input, float* output) {
    output[0] = input[9];
    output[1] = input[10];
    output[2] = input[11];
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0333bcec(void*, unsigned);

namespace {
struct MemberDestroyTarget {
    char unknown_0[0x58];
    char member[1];
};
} // namespace

extern "C" void fn_034ca8a0(void* object, unsigned int flags) {
    if (object != 0) {
        fn_0333bcec(static_cast<MemberDestroyTarget*>(object)->member, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWord {
    unsigned value;
};
} // namespace

extern "C" void* fn_034cc1b8(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWord));
        if (!storage)
            return storage;
    }
    static_cast<ZeroedWord*>(storage)->value = 0;
    return storage;
}

extern "C" void fn_034ca8a0(void* object, unsigned flags);

extern "C" void fn_034cc278(void* object, unsigned flags) {
    teardown::destroy<fn_034ca8a0, 0, 0>(object, flags);
}

extern "C" void fn_034cc2f0(void* p, unsigned v) { *(unsigned*)((char*)p + 148) = v; }

extern "C" void fn_034cc628(int, void*);

extern "C" void fn_034cc350(int object) {
    int value = *(int*)(object + 148);
    *(int*)(object + 136) = 0;
    fn_034cc628(value, (void*)object);
}

typedef int s32;

extern "C" void fn_031ff300(void*, int, void*);

extern "C" unsigned char fn_0341d958(void);

extern "C" void* data_1046d59c;

extern "C" void fn_034cc770(s32 base) {
    if (fn_0341d958() == 0) {
        fn_031ff300(data_1046d59c, 5, (void*)(base + 0x58));
    }
}
