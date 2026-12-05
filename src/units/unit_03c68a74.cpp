extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03c67334(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(Storage));
        if (!storage)
            return storage;
    }
    Storage* result = static_cast<Storage*>(storage);
    result->first = 0;
    result->second = 0;
    return result;
}

extern "C" void* fn_03c68f38(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(Storage));
        if (!storage)
            return storage;
    }
    Storage* result = static_cast<Storage*>(storage);
    result->first = 0;
    result->second = 0;
    return result;
}
