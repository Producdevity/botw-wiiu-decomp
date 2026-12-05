extern "C" bool fn_02a9847c(void* p) { return false; }

extern "C" bool fn_02a98484(void* p) { return false; }

extern "C" bool fn_02a9848c(void* p) { return true; }

extern "C" bool fn_02a98494(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a984a0(void* storage) {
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
