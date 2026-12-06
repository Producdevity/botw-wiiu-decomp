extern "C" bool fn_02aa9b14(void* p) { return false; }

extern "C" bool fn_02aa9b1c(void* p) { return false; }

extern "C" bool fn_02aa9b24(void* p) { return true; }

extern "C" bool fn_02aa9b2c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02aa9b38(void* storage) {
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

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" const unsigned char data_101a19dc[];

namespace {

struct Object {
    unsigned char unknown_0[12];
    const void* vtable;
};

typedef char ObjectSize[sizeof(Object) == 16 ? 1 : -1];

} // namespace

extern "C" void* fn_02aa9b78(void* object, void* argument) {
    if (!object) {
        object = fn_0308e578(sizeof(Object));
        if (!object)
            return 0;
    }
    fn_0379468c(object, argument);
    static_cast<Object*>(object)->vtable = data_101a19dc;
    return object;
}
