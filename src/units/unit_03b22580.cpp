#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_03b11d18(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b11d2c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b11d54(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03b11e64(void* p) { return true; }

extern "C" bool fn_03b11e70(void* p) { return true; }

extern "C" void fn_03b11ec0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

// Inferred address-word storage preserves aliasing between elements and the header.
struct AddressArray {
    unsigned capacity;
    unsigned storageAddress;

    unsigned& at(unsigned index) {
        if (index < capacity)
            return reinterpret_cast<unsigned*>(storageAddress)[index];
        return reinterpret_cast<unsigned*>(storageAddress)[0];
    }
};

extern "C" void fn_03b135b4(AddressArray* self, unsigned left, unsigned right) {
    unsigned temporary = self->at(left);
    self->at(left) = self->at(right);
    self->at(right) = temporary;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03b14da4(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

namespace {
struct Owner {
    unsigned char unknown_0[0x144];
    void* buffer;
};
} // namespace

extern "C" void fn_03ac4e2c(void*, void*);

extern "C" void* data_1047eb9c;

extern "C" void fn_03b15664(void* object) {
    void* buffer = ((Owner*)object)->buffer;
    if (buffer != 0) {
        fn_03ac4e2c(data_1047eb9c, buffer);
        ((Owner*)object)->buffer = 0;
    }
}

extern "C" void fn_03b17710(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03b177e8(void* p) { return true; }

extern "C" bool fn_03b177f4(void* p) { return true; }

extern "C" int fn_03b193c8(int value, int index, int count) {
    return count ? ((index << 1) + 1) : (index << 1);
}

namespace {
struct InferredObject {
    unsigned char unknown_0[972];
    unsigned int value;
};
} // namespace

extern "C" bool fn_03b1b778(const InferredObject* object) { return object->value != 0; }

extern "C" void fn_03b1d5f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b1d6a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_03b1d6bc(void* memory, void* payload) {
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

extern "C" void* fn_03b1d70c(void* context) {
    if (!context)
        context = fn_0308e578(16);
    return context;
}

extern "C" void fn_03b1d738(float* output, const float* input) {
    output[0] = input[0];
    output[1] = input[1];
    output[2] = input[2];
    output[3] = input[3];
}

extern "C" unsigned char* fn_03b1d794(unsigned char* object) { return object + 12; }

extern "C" bool fn_03b1d8fc(void* p) { return true; }

extern "C" bool fn_03b1d908(void* p) { return true; }

extern "C" void fn_03b1d930(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b2275c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
