#include "botw/paired_subtract.h"

extern "C" void fn_0425590c(__vec2x32float__* output, float x, float y, float z, float w) {
    const __vec2x32float__ first = {x, y};
    const __vec2x32float__ second = {z, w};
    output[0] = first;
    output[1] = second;
}

extern "C" void* fn_04255920(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

extern "C" void* fn_04255b88(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" unsigned fn_04255b98(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_04255f08(void* context, unsigned value1) {
    if (!context)
        context = fn_0308e578(1);
    if (context) {
        *static_cast<unsigned char*>(context) = value1;
    }
    return context;
}

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" void fn_04255f4c(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" void* fn_04255f5c(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" unsigned fn_04257424(void* p) { return *(unsigned*)((char*)p + 8); }

extern "C" void fn_0425766c(void* self, int tag, void* source) {
    void* object = self;
    if (object != 0 || (object = fn_0308e578(0xC)) != 0) {
        *(int*)((char*)object + 0) = tag;
        *(int*)((char*)object + 4) = *(int*)((char*)source + 0);
        int* field = (int*)((char*)object + 8);
        *field = *(int*)((char*)source + 4);
    }
}

extern "C" void* fn_04260624(void* p, int i) { return *(char**)((char*)p + 0) + i * 8; }
