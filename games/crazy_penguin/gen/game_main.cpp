// generated
#include "game.h"
void game_clinit_all() {
    G_e::clinit();
    G_DCTuxedo::clinit();
    G_a::clinit();
    G_b::clinit();
    G_c::clinit();
    G_d::clinit();
    G_f::clinit();
    G_g::clinit();
    G_h::clinit();
    G_i::clinit();
    G_j::clinit();
    G_k::clinit();
    G_l::clinit();
    G_m::clinit();
}
jref game_new_midlet() {
    jref m(new G_DCTuxedo());
    ((G_DCTuxedo*)m.get())->m_init____V();
    return m;
}
