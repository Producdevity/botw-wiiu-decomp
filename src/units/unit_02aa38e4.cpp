extern "C" bool fn_02aa3870(void* p) { return false; }

extern "C" bool fn_02aa3878(void* p) { return false; }

extern "C" bool fn_02aa3880(void* p) { return true; }

extern "C" bool fn_02aa3890(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02aa389c(void* storage) {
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

extern "C" bool fn_02aa38dc(void* p) { return false; }
