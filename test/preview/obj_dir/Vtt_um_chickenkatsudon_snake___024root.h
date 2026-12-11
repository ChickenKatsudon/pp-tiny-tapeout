// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtt_um_chickenkatsudon_snake.h for the primary calling header

#ifndef VERILATED_VTT_UM_CHICKENKATSUDON_SNAKE___024ROOT_H_
#define VERILATED_VTT_UM_CHICKENKATSUDON_SNAKE___024ROOT_H_  // guard

#include "verilated.h"


class Vtt_um_chickenkatsudon_snake__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vtt_um_chickenkatsudon_snake___024root final : public VerilatedModule {
  public:

    // DESIGN SPECIFIC STATE
    VL_IN8(clk,0,0);
    VL_IN8(ui_in,7,0);
    VL_OUT8(uo_out,7,0);
    VL_IN8(uio_in,7,0);
    VL_OUT8(uio_out,7,0);
    VL_OUT8(uio_oe,7,0);
    VL_IN8(ena,0,0);
    VL_IN8(rst_n,0,0);
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__h_end;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__v_end;
    CData/*5:0*/ tt_um_chickenkatsudon_snake__DOT__btn_s1;
    CData/*5:0*/ tt_um_chickenkatsudon_snake__DOT__btn;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__start_prev;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__start_press;
    CData/*1:0*/ tt_um_chickenkatsudon_snake__DOT__state;
    CData/*1:0*/ tt_um_chickenkatsudon_snake__DOT__dir;
    CData/*1:0*/ tt_um_chickenkatsudon_snake__DOT__next_dir;
    CData/*7:0*/ tt_um_chickenkatsudon_snake__DOT__head;
    CData/*7:0*/ tt_um_chickenkatsudon_snake__DOT__tail;
    CData/*7:0*/ tt_um_chickenkatsudon_snake__DOT__food;
    CData/*6:0*/ tt_um_chickenkatsudon_snake__DOT__len;
    CData/*5:0*/ tt_um_chickenkatsudon_snake__DOT__score;
    CData/*2:0*/ tt_um_chickenkatsudon_snake__DOT__frame_cnt;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__do_step;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__hit;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__food_bad;
    CData/*1:0*/ tt_um_chickenkatsudon_snake__DOT__tail_dir;
    CData/*7:0*/ tt_um_chickenkatsudon_snake__DOT__rnd_pos;
    CData/*7:0*/ tt_um_chickenkatsudon_snake__DOT__new_head;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__wall;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__eat;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__grow;
    CData/*5:0*/ tt_um_chickenkatsudon_snake__DOT__ptr;
    CData/*7:0*/ tt_um_chickenkatsudon_snake__DOT__walk_pos;
    CData/*1:0*/ tt_um_chickenkatsudon_snake__DOT__cur_dir;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__cur_valid;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__cur_is_tail;
    CData/*7:0*/ tt_um_chickenkatsudon_snake__DOT__cur_pos;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__game_init;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__move_slot;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__move;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__cur_match;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__bite;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__step_frame;
    CData/*1:0*/ tt_um_chickenkatsudon_snake__DOT__want;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__want_v;
    CData/*5:0*/ tt_um_chickenkatsudon_snake__DOT__rgb;
    CData/*7:0*/ tt_um_chickenkatsudon_snake__DOT__vga;
    CData/*0:0*/ __VstlFirstIteration;
    CData/*0:0*/ __VicoFirstIteration;
    CData/*0:0*/ __Vtrigprevexpr___TOP__clk__0;
    CData/*0:0*/ __VactContinue;
    SData/*9:0*/ tt_um_chickenkatsudon_snake__DOT__hc;
    SData/*9:0*/ tt_um_chickenkatsudon_snake__DOT__vc;
    SData/*15:0*/ tt_um_chickenkatsudon_snake__DOT__lfsr;
    SData/*15:0*/ tt_um_chickenkatsudon_snake__DOT__rowmask;
    IData/*31:0*/ __VactIterCount;
    VlUnpacked<CData/*1:0*/, 64> tt_um_chickenkatsudon_snake__DOT__ring;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<1> __VicoTriggered;
    VlTriggerVec<1> __VactTriggered;
    VlTriggerVec<1> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtt_um_chickenkatsudon_snake__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtt_um_chickenkatsudon_snake___024root(Vtt_um_chickenkatsudon_snake__Syms* symsp, const char* v__name);
    ~Vtt_um_chickenkatsudon_snake___024root();
    VL_UNCOPYABLE(Vtt_um_chickenkatsudon_snake___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
