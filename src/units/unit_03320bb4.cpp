extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0331ed8c(void* storage) {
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

extern "C" unsigned data_1054dedc;

extern "C" float data_1054dee0;

extern "C" float data_1054dee4;

extern "C" unsigned data_1054dee8;

extern "C" const float data_102af368;

extern "C" const float data_102af36c;

extern "C" void fn_03320bb4() {
    data_1054dedc = 0;
    data_1054dee0 = data_102af368;
    data_1054dee4 = data_102af36c;
    data_1054dee8 = 0x8004efu;
}
