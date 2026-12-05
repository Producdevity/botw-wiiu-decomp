#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_02d46b60() { return 1; }

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_02d4618c(void*);

extern "C" s32 data_101e43a0;

extern "C" s32** fn_02d46b68(s32** object) {
    s32** result;

    result = object;
    if ((result != 0) || (result = (s32**)(fn_0308e578(4U)), ((result == 0) == 0))) {
        fn_02d4618c(result);
        *result = &data_101e43a0;
    }
    return result;
}

extern "C" void fn_02d461cc(void* object, unsigned flags);

extern "C" void fn_02d46bbc(void* object, unsigned flags) {
    teardown::destroy<fn_02d461cc, 0, 0>(object, flags);
}

extern "C" s32 data_101e43b8;

extern "C" s32** fn_02d46c10(s32** object) {
    s32** result;

    result = object;
    if ((result != 0) || (result = (s32**)(fn_0308e578(4U)), ((result == 0) == 0))) {
        fn_02d4618c(result);
        *result = &data_101e43b8;
    }
    return result;
}

extern "C" void fn_02d46c64(void* object, unsigned flags) {
    teardown::destroy<fn_02d461cc, 0, 0>(object, flags);
}

extern "C" void fn_02d49044(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02d49058(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02d4906c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02d49140(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02d49228(void* storage) {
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

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487000, data_10487e94, data_101e4470, Token,
                            data_104867b0, data_104868dc, data_101e4460, Token, data_104867ac,
                            data_104868d8, data_101e43d8);

extern "C" bool fn_02d492f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
