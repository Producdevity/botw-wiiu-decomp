#include "botw/teardown.h"
#include "botw/string_index_table.h"

extern "C" void fn_03bf6b14(void*);

extern "C" void fn_03bf7418(char* self) {
    fn_03bf6b14(self + 0x14);
    *(unsigned short*)(self + 4) &= 0xFFFE;
}

extern "C" void fn_03bf9d88(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_03bfa88c(void* object) {
    return ((*(unsigned char*)((char*)object + 11)) * (*(unsigned char*)((char*)object + 10))) << 8;
}

extern "C" void fn_03bfaac4(char* self) {
    unsigned int remaining = (unsigned char)self[0xA];
    if (remaining != 0) {
        int offset = 0;
        do {
            fn_03bf6b14(*(char**)(self + 0xC) + offset);
            remaining -= 1;
            offset += 0x14;
        } while (remaining != 0);
    }
    *(int*)(self + 4) &= 0xFFFFFFFE;
}

extern "C" void fn_03bfc2a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03c01178(char* self) {
    fn_03bf6b14(self + 0x18);
    *(unsigned short*)(self + 4) &= 0xFFFE;
}

extern "C" void fn_03c051f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03c05b8c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03c06ecc(void*, int, int);

extern "C" void fn_03c07048(void* object, int value) {
    fn_03c06ecc((char*)object + 4, *(int*)object, value);
}

extern "C" StringIndexNode* fn_03c06ef4(StringIndexTable* table, const char* name, int length);

namespace {

inline int stringLength(const char* string) {
    const char* end = string;
    while (*end++) {
    }
    end--;
    return end - string;
}

} // namespace

extern "C" int fn_03c071b4(StringIndexTable* table, const char* name) {
    if (!table)
        return -1;
    StringIndexNode* node = fn_03c06ef4(table, name, stringLength(name));
    if (node) {
        StringIndexNode* first = table->nodes;
        return node - first;
    }
    return -1;
}

extern "C" void fn_03c07520() {}

extern "C" void fn_03c0aa80(void*) {}

extern "C" void fn_03c0b088(void* p) { *(int*)((char*)p + 28) = 0; }

extern "C" void fn_03c0b2d0(void* p) { *(int*)((char*)p + 52) = 0; }

extern "C" void fn_03bf6608(void*, int, int);

extern "C" void fn_03bf6b24(void*);

extern "C" void fn_03c0be80(char* self) {
    char* member = self + 4;
    fn_03bf6608(member, 0, 0);
    fn_03bf6b24(member);
}

extern "C" void fn_03c0bf98(void* p) { *(int*)((char*)p + 4) = 0; }

extern "C" void* fn_0434c588(void* context);

extern "C" bool fn_03c0d4cc(void* context) { return fn_0434c588(context) != 0; }

typedef float f32;

namespace {
struct Matrix {
    f32 value_0, value_4, value_8, unknown_c;
    f32 value_10, value_14, value_18, unknown_1c;
    f32 value_20, value_24, value_28;
};

struct Vec3 {
    f32 x, y, z;
};
} // namespace

extern "C" void fn_03c0d6b8(void* result, void* first, void* second, void* third) {
    Matrix* out = reinterpret_cast<Matrix*>(result);
    const Vec3* a = reinterpret_cast<const Vec3*>(first);
    const Vec3* b = reinterpret_cast<const Vec3*>(second);
    const Vec3* c = reinterpret_cast<const Vec3*>(third);
    out->value_0 = a->x;
    out->value_4 = b->x;
    out->value_8 = c->x;
    out->value_10 = a->y;
    out->value_14 = b->y;
    out->value_18 = c->y;
    out->value_20 = a->z;
    out->value_24 = b->z;
    out->value_28 = c->z;
}
