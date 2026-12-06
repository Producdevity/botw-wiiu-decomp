#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"

namespace {
struct Source {
    int first;
    unsigned short second;
};
} // namespace

extern "C" void fn_039961e0(int* out_first, unsigned short* out_second, void* data) {
    Source* source = (Source*)data;
    if (out_first != 0) {
        *out_first = source->first;
    }
    if (out_second != 0) {
        *out_second = source->second;
    }
}

extern "C" unsigned short fn_03998a10(void* object) {
    return *(unsigned short*)(*(char**)(*(char**)((char*)object + 156)) + 8);
}

extern "C" void fn_0399e108(void* object, unsigned flags);

extern "C" void fn_0399974c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0399e108, 0, 0>(object, release_flags);
}

extern "C" bool fn_039997a0(void* p) { return true; }

extern "C" int fn_039997a8(void* p) { return -1; }

extern "C" bool fn_03999814(void* p) { return false; }

extern "C" bool fn_03999820(void* p) { return true; }

extern "C" bool fn_0399997c(void* p) { return true; }

extern "C" bool fn_03999984(void* p) { return false; }

extern "C" bool fn_039999b8(void* p) { return false; }

extern "C" bool fn_039999c0(void* p) { return true; }

extern "C" int fn_039999c8(void* p) { return 2; }

extern "C" bool fn_039999d0(void* p) { return true; }

extern "C" int fn_039999d8(void* object) { return (*(int*)((char*)object + 28)) & 1; }

extern "C" void fn_0399e6e4(void* object, unsigned flags);

extern "C" void fn_03999d04(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0399e6e4, 0, 0>(object, release_flags);
}

extern "C" bool fn_03999e94(void* p) { return false; }

extern "C" unsigned fn_03999e9c(void* p) { return *(unsigned*)((char*)p + 280); }

extern "C" void fn_03999ef8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03999f0c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03999fe0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0399a0b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0399a188(void* p, unsigned char v) { *((unsigned char*)p + 37) = v; }

extern "C" void fn_0399a190(void* p, unsigned v) { *(unsigned*)((char*)p + 44) = v; }

extern "C" void fn_0399a700(void* object, unsigned flags);

extern "C" void fn_0399a7a0(void* object, unsigned flags) {
    teardown::destroy<fn_0399a700, 0, 0>(object, flags);
}

extern "C" void fn_0399aa0c(void* p, unsigned char v) { *((unsigned char*)p + 33) = v; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ValueFieldsInitTarget {
    int value;
    int value_4;
    int value_8;
    int value_c;
};
} // namespace

extern "C" void fn_0399be4c(void* object, int value) {
    void* self = object;
    if (self != 0 || (self = fn_0308e578(0x10)) != 0) {
        ValueFieldsInitTarget* fields = static_cast<ValueFieldsInitTarget*>(self);
        fields->value = value;
        fields->value_8 = 0;
        fields->value_c = 0;
    }
}

extern "C" void fn_0399c2dc(void* object, int value, float x, float y) {
    *(float*)((char*)object + (value << 3) + 364) = x;
    *(float*)((char*)object + (value << 3) + 360) = y;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_0399c2f0(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(8));
    if (context) {
        context[0] = 8;
        context[1] = 1;
    }
    return context;
}

extern "C" unsigned char data_1034b490[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030dfefc(void* object, unsigned flags);

extern "C" void fn_0399cc74(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 8)) = data_1034b490;
        fn_0308e6d0((*(void**)((char*)object + 24)));
        fn_030dfefc(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_0399cd38(unsigned int* output) {
    output[9] = 0u;
    output[5] = 0u;
    output[4] = 0u;
}

extern "C" void fn_0399d738(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0399e108(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_0399e11c(void* object, int value, int index) {
    *(int*)object = value;
    *(unsigned short*)((char*)object + 8) = index;
    *(unsigned short*)((char*)object + 10) = index;
    return 1;
}

extern "C" bool fn_0399e334(void* p) { return true; }

extern "C" bool fn_0399e33c(void* p) { return true; }

extern "C" bool fn_0399e344(void* p) { return false; }

extern "C" bool fn_0399e378(void* p) { return false; }

extern "C" bool fn_0399e380(void* p) { return true; }

extern "C" void fn_0399e828(void* p, unsigned char v) { *((unsigned char*)p + 28) = v; }
