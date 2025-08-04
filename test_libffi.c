#include <stdio.h>
#include <ffi.h>

// 被调用的函数
int add(int a, int b) {
    return a + b;
}

int main() {
    // 定义参数数量
    const unsigned int NUM_ARGS = 2;

    ffi_cif cif;
    ffi_type *args[NUM_ARGS];
    void *values[NUM_ARGS];
    int result;

    // 指定参数类型
    args[0] = &ffi_type_sint; // int类型
    args[1] = &ffi_type_sint;

    // 准备函数调用接口
    if (ffi_prep_cif(&cif, FFI_DEFAULT_ABI, NUM_ARGS, &ffi_type_sint, args) != FFI_OK) {
        fprintf(stderr, "ffi_prep_cif failed\n");
        return 1;
    }

    // 赋值参数
    int a = 10;
    int b = 20;
    values[0] = &a;
    values[1] = &b;

    // 通过 ffi_call 调用函数
    ffi_call(&cif, FFI_FN(add), &result, values);

    printf("Result: %d\n", result);

    return 0;
}
