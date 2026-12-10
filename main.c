#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>

typedef HMODULE lib_handle;

#define LIB_ARRAY  "arraylib.dll"
#define LIB_MATRIX "matrixlib.dll"

static lib_handle load_lib(const char *name)
{
    return LoadLibraryA(name);
}

static void *get_sym(lib_handle h, const char *name)
{
    return (void *)GetProcAddress(h, name);
}

static void free_lib(lib_handle h)
{
    FreeLibrary(h);
}

static const char *lib_error(void)
{
    return "ошибка LoadLibrary/GetProcAddress";
}

#else
#include <dlfcn.h>

typedef void *lib_handle;

#define LIB_ARRAY  "./libarray.so"
#define LIB_MATRIX "./libmatrix.so"

static lib_handle load_lib(const char *name)
{
    return dlopen(name, RTLD_LAZY);
}

static void *get_sym(lib_handle h, const char *name)
{
    return dlsym(h, name);
}

static void free_lib(lib_handle h)
{
    dlclose(h);
}

static const char *lib_error(void)
{
    return dlerror();
}

#endif

typedef void (*run_func)(void);

static int call_run(const char *libname, const char *symname)
{
    lib_handle h;
    run_func f;

    h = load_lib(libname);
    if (!h) {
        printf("unadle to load lib%s: %s\n",
               libname, lib_error());
        return 1;
    }

    f = (run_func)get_sym(h, symname);
    if (!f) {
        printf("unable to load function %s in lib %s\n",
               symname, libname);
        free_lib(h);
        return 1;
    }

    f();
    free_lib(h);
    return 0;
}

int main(void)
{
    int choice;

    for (;;) {
        printf("\nmenu:\n");
        printf("1 - massive A(35)\n");
        printf("2 - matrix B(8x5)\n");
        printf("3 - exit\n");
        printf("choice: ");

        if (scanf("%d", &choice) != 1)
            break;

        switch (choice) {
        case 1:
            call_run(LIB_ARRAY, "run_array");
            break;
        case 2:
            call_run(LIB_MATRIX, "run_matrix");
            break;
        case 3:
            return 0;
        default:
            printf("wrond choice, try again.\n");
            break;
        }
    }

    return 0;
}