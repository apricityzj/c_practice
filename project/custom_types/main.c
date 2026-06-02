#include <stdio.h>
#include "struct_demo.h"
#include "enum_demo.h"
#include "typedef_demo.h"

int main(void) {

    demo_struct_definition();
    demo_struct_anonymous();
    demo_struct_nested();
    demo_struct_init_access();
    demo_struct_pointer();
    demo_struct_array();
    demo_struct_as_param();
    demo_struct_size();

    /* ===== 枚举 ===== */
    printf("\n########################################\n\n");
    demo_enum_basic();
    demo_enum_custom_value();
    demo_enum_pointer_array();
    demo_enum_as_param();
    demo_enum_switch();

    /* ===== typedef ===== */
    printf("\n########################################\n\n");
    demo_typedef_basic();
    demo_typedef_pointer();
    demo_typedef_struct();
    demo_typedef_anonymous();

    printf("\n========================================\n");
    printf("  演示完毕\n");
    printf("========================================\n");
    return 0;
}
