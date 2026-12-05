extern "C" void fn_02b38984(void*, void*, void*);

struct ProcAccessor;

extern "C" void* fn_030e0414(const ProcAccessor*);

extern "C" void fn_02b38a20(void* object, struct ProcAccessor* accessor, void* extra) {
    fn_02b38984(object, fn_030e0414(accessor), extra);
}

extern "C" void fn_02b38bb0(void*, void*, void*);

extern "C" void fn_02b38da0(void* object, struct ProcAccessor* accessor, void* extra) {
    fn_02b38bb0(object, fn_030e0414(accessor), extra);
}

extern "C" unsigned data_1050b048;

extern "C" float data_1050b04c;

extern "C" float data_1050b050;

extern "C" unsigned data_1050b054;

extern "C" const float data_101ad878;

extern "C" const float data_101ad87c;

extern "C" void fn_02b38ee8() {
    data_1050b048 = 0;
    data_1050b04c = data_101ad878;
    data_1050b050 = data_101ad87c;
    data_1050b054 = 0x8004efu;
}
