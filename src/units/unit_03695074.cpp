#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

struct Opaque_03693c24_Record {
    unsigned char unknown_00[4];
    const unsigned short* key;
};

struct Opaque_03693c24 {
    unsigned char unknown_00[20];
    Opaque_03693c24_Record* record;
};

extern "C" Opaque_03693c24_Record* fn_03693c24(const Opaque_03693c24* holder) {
    return holder->record;
}

extern "C" unsigned fn_03693c94(void* p) { return *(unsigned*)((char*)p + 16); }

extern "C" unsigned fn_03693c9c(void* p) { return *(unsigned*)((char*)p + 16); }

extern "C" unsigned fn_0369410c(void* p) { return *(unsigned*)((char*)p + 20); }

extern "C" unsigned short fn_03695044(void* object) {
    return *(unsigned short*)(*(char**)(*(char**)((char*)object + 20) + 4));
}

extern "C" const float data_103045e8;

extern "C" bool fn_03695054(void* p) {
    return *(float*)(*(char**)((char*)p + 20) + 144) > data_103045e8;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_036952ac(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03695380(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct Node {
    unsigned char unknown_0[24];
    Node* next;
};
} // namespace

extern "C" void* fn_03695394(void* context) {
    Node* node = static_cast<Node*>(context);
    while (node->next)
        node = node->next;
    return node;
}
