extern "C" bool fn_039060c8(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_039060d4(void* storage) {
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

extern "C" void* fn_0308e578(unsigned);

extern "C" int data_10337788;

namespace {
struct Object {
    int* vtable;
    int first;
    int second;
};
} // namespace

extern "C" void fn_03906114(void* memory) {
    Object* self = (Object*)memory;
    if (self == 0) {
        self = (Object*)fn_0308e578(0xC);
    }
    if (self != 0) {
        self->vtable = &data_10337788;
        self->first = 0;
        self->second = 0;
    }
}

namespace {
struct InferredObject {
    unsigned char unknown_0[4];
    unsigned int value;
};
} // namespace

extern "C" void fn_03906160(InferredObject* object) { object->value += 1u; }
