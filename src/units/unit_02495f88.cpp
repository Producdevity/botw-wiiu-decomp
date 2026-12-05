#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_02494894(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03793ad8(void* object);

extern "C" void fn_03c700b0(void* a, void* b, float x, float y, float z);

extern "C" void fn_02495c0c(void* p) {
    char* self = (char*)p;
    fn_03793ad8(self + 48);
    fn_03c700b0(p, p, *(float*)(self + 72), *(float*)(self + 76), *(float*)(self + 80));
}

extern "C" void fn_02495d3c(float* output, const float* input) {
    output[0] = input[0];
    output[1] = input[1];
    output[2] = input[2];
    output[4] = input[3];
    output[5] = input[4];
    output[6] = input[5];
    output[8] = input[6];
    output[9] = input[7];
    output[10] = input[8];
}

extern "C" void fn_024961c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_024962b0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" unsigned data_104879b8;

extern "C" RuntimeTag data_1048aa60;

extern "C" const RuntimeVTable data_100c3640;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_100c3640; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_1048aa60;
    if (data_104879b8 == 0) {
        data_104879b8 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_02496384(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
