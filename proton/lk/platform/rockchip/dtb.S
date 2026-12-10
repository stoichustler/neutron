#include <lk/asm.h>

.section .rodata.rk3566_dtb, "a"
.balign 8
DATA(rk3566_dtb)
    .incbin "platform/rockchip/rk3566.dtb"
END_DATA(rk3566_dtb)
DATA(rk3566_dtb_end)
END_DATA(rk3566_dtb_end)
