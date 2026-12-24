/**
 * Matches, but only when func_801B1008 takes no argument and returns a local instead. That local sits in $a0 and is
 * unset when D_801DCC04 isn't 0, so tools/portability/arg_check.py reports it. Passing func_801B1008 a value that is
 * never set adds instructions here. It belongs in effect_264.c; 57 other overlays have the same function.
 */
void func_801B0DBC(void) {
    if (D_801DCC04 == 0 && func_801B0F7C() == 0) {
        D_801DBD3C -= 2;
        if (func_801B1008() == 0) {
            return;
        }
    }
    D_801DBD20->unk3E = D_801DBD38->unkC8;
}
