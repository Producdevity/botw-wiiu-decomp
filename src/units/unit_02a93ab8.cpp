extern "C" bool fn_02a93a54(void* p) { return false; }

extern "C" bool fn_02a93a5c(void* p) { return false; }

extern "C" bool fn_02a93a64(void* p) { return true; }

extern "C" bool fn_02a93a6c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a93a78(void* storage) {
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
