extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_038edd2c(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_038ee0f8(void* storage) {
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

extern "C" void fn_038ee174(int, void*) {}

extern "C" void fn_038ee178() {}
