// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtt_um_chickenkatsudon_snake.h for the primary calling header

#include "Vtt_um_chickenkatsudon_snake__pch.h"
#include "Vtt_um_chickenkatsudon_snake___024root.h"

VL_INLINE_OPT void Vtt_um_chickenkatsudon_snake___024root___ico_sequent__TOP__0(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___ico_sequent__TOP__0\n"); );
    // Body
    vlSelf->tt_um_chickenkatsudon_snake__DOT__game_init 
        = (1U & ((~ (IData)(vlSelf->rst_n)) | ((2U 
                                                == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__state)) 
                                               & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__start_press))));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__move 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__move_slot) 
           & ((~ ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__wall) 
                  | ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hit) 
                     | (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__game_init)))) 
              & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__do_step)));
}

void Vtt_um_chickenkatsudon_snake___024root___eval_ico(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___eval_ico\n"); );
    // Body
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        Vtt_um_chickenkatsudon_snake___024root___ico_sequent__TOP__0(vlSelf);
    }
}

void Vtt_um_chickenkatsudon_snake___024root___eval_triggers__ico(Vtt_um_chickenkatsudon_snake___024root* vlSelf);

bool Vtt_um_chickenkatsudon_snake___024root___eval_phase__ico(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___eval_phase__ico\n"); );
    // Init
    CData/*0:0*/ __VicoExecute;
    // Body
    Vtt_um_chickenkatsudon_snake___024root___eval_triggers__ico(vlSelf);
    __VicoExecute = vlSelf->__VicoTriggered.any();
    if (__VicoExecute) {
        Vtt_um_chickenkatsudon_snake___024root___eval_ico(vlSelf);
    }
    return (__VicoExecute);
}

void Vtt_um_chickenkatsudon_snake___024root___eval_act(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___eval_act\n"); );
}

extern const VlUnpacked<CData/*7:0*/, 512> Vtt_um_chickenkatsudon_snake__ConstPool__TABLE_hd31901a8_0;
extern const VlUnpacked<CData/*0:0*/, 1024> Vtt_um_chickenkatsudon_snake__ConstPool__TABLE_h269d7b34_0;

VL_INLINE_OPT void Vtt_um_chickenkatsudon_snake___024root___nba_sequent__TOP__0(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___nba_sequent__TOP__0\n"); );
    // Init
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT__in_field;
    tt_um_chickenkatsudon_snake__DOT__in_field = 0;
    CData/*0:0*/ tt_um_chickenkatsudon_snake__DOT____VdfgTmp_h52ffbf81__0;
    tt_um_chickenkatsudon_snake__DOT____VdfgTmp_h52ffbf81__0 = 0;
    CData/*7:0*/ tt_um_chickenkatsudon_snake__DOT____VdfgTmp_h2d6462fd__0;
    tt_um_chickenkatsudon_snake__DOT____VdfgTmp_h2d6462fd__0 = 0;
    CData/*7:0*/ __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__Vfuncout;
    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__p;
    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__p = 0;
    CData/*1:0*/ __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__d;
    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__d = 0;
    CData/*7:0*/ __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__Vfuncout;
    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__p;
    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__p = 0;
    CData/*1:0*/ __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__d;
    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__d = 0;
    CData/*7:0*/ __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__Vfuncout;
    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__Vfuncout = 0;
    CData/*7:0*/ __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__p;
    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__p = 0;
    CData/*1:0*/ __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__d;
    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__d = 0;
    SData/*9:0*/ __Vtableidx1;
    __Vtableidx1 = 0;
    SData/*8:0*/ __Vtableidx2;
    __Vtableidx2 = 0;
    SData/*9:0*/ __Vdly__tt_um_chickenkatsudon_snake__DOT__hc;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__hc = 0;
    SData/*9:0*/ __Vdly__tt_um_chickenkatsudon_snake__DOT__vc;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__vc = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v0;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v0 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v1;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v1 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v2;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v2 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v3;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v3 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v4;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v4 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v5;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v5 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v6;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v6 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v7;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v7 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v8;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v8 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v9;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v9 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v10;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v10 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v11;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v11 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v12;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v12 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v13;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v13 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v14;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v14 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v15;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v15 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v16;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v16 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v17;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v17 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v18;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v18 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v19;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v19 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v20;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v20 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v21;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v21 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v22;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v22 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v23;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v23 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v24;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v24 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v25;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v25 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v26;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v26 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v27;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v27 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v28;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v28 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v29;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v29 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v30;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v30 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v31;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v31 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v32;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v32 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v33;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v33 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v34;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v34 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v35;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v35 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v36;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v36 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v37;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v37 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v38;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v38 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v39;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v39 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v40;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v40 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v41;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v41 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v42;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v42 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v43;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v43 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v44;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v44 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v45;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v45 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v46;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v46 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v47;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v47 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v48;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v48 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v49;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v49 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v50;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v50 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v51;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v51 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v52;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v52 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v53;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v53 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v54;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v54 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v55;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v55 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v56;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v56 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v57;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v57 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v58;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v58 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v59;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v59 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v60;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v60 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v61;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v61 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v62;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v62 = 0;
    CData/*1:0*/ __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v63;
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v63 = 0;
    CData/*0:0*/ __Vdlyvset__tt_um_chickenkatsudon_snake__DOT__ring__v64;
    __Vdlyvset__tt_um_chickenkatsudon_snake__DOT__ring__v64 = 0;
    CData/*5:0*/ __Vdly__tt_um_chickenkatsudon_snake__DOT__ptr;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__ptr = 0;
    CData/*1:0*/ __Vdly__tt_um_chickenkatsudon_snake__DOT__state;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__state = 0;
    CData/*1:0*/ __Vdly__tt_um_chickenkatsudon_snake__DOT__dir;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__dir = 0;
    CData/*7:0*/ __Vdly__tt_um_chickenkatsudon_snake__DOT__head;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__head = 0;
    CData/*7:0*/ __Vdly__tt_um_chickenkatsudon_snake__DOT__tail;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__tail = 0;
    CData/*7:0*/ __Vdly__tt_um_chickenkatsudon_snake__DOT__food;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__food = 0;
    CData/*6:0*/ __Vdly__tt_um_chickenkatsudon_snake__DOT__len;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__len = 0;
    CData/*5:0*/ __Vdly__tt_um_chickenkatsudon_snake__DOT__score;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__score = 0;
    CData/*2:0*/ __Vdly__tt_um_chickenkatsudon_snake__DOT__frame_cnt;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__frame_cnt = 0;
    CData/*0:0*/ __Vdly__tt_um_chickenkatsudon_snake__DOT__do_step;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__do_step = 0;
    CData/*0:0*/ __Vdly__tt_um_chickenkatsudon_snake__DOT__hit;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__hit = 0;
    CData/*0:0*/ __Vdly__tt_um_chickenkatsudon_snake__DOT__food_bad;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__food_bad = 0;
    // Body
    __Vdly__tt_um_chickenkatsudon_snake__DOT__ptr = vlSelf->tt_um_chickenkatsudon_snake__DOT__ptr;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__hc = vlSelf->tt_um_chickenkatsudon_snake__DOT__hc;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__vc = vlSelf->tt_um_chickenkatsudon_snake__DOT__vc;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__food_bad 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__food_bad;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__frame_cnt 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__frame_cnt;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__hit = vlSelf->tt_um_chickenkatsudon_snake__DOT__hit;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__do_step 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__do_step;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__score 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__score;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__tail 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__tail;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__state 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__state;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__food 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__food;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__dir = vlSelf->tt_um_chickenkatsudon_snake__DOT__dir;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__len = vlSelf->tt_um_chickenkatsudon_snake__DOT__len;
    __Vdly__tt_um_chickenkatsudon_snake__DOT__head 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__head;
    __Vdlyvset__tt_um_chickenkatsudon_snake__DOT__ring__v64 = 0U;
    if (vlSelf->rst_n) {
        vlSelf->tt_um_chickenkatsudon_snake__DOT__lfsr 
            = ((0xfffeU & ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__lfsr) 
                           << 1U)) | (1U & VL_REDXOR_16(
                                                        (0xb400U 
                                                         & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__lfsr)))));
        __Vdly__tt_um_chickenkatsudon_snake__DOT__hc 
            = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__h_end)
                ? 0U : (0x3ffU & ((IData)(1U) + (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc))));
        if ((0x31fU == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc))) {
            __Vdly__tt_um_chickenkatsudon_snake__DOT__vc 
                = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__v_end)
                    ? 0U : (0x3ffU & ((IData)(1U) + (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc))));
        }
    } else {
        vlSelf->tt_um_chickenkatsudon_snake__DOT__lfsr = 0xace1U;
        __Vdly__tt_um_chickenkatsudon_snake__DOT__hc = 0U;
        __Vdly__tt_um_chickenkatsudon_snake__DOT__vc = 0U;
    }
    if (vlSelf->tt_um_chickenkatsudon_snake__DOT__game_init) {
        __Vdly__tt_um_chickenkatsudon_snake__DOT__ptr = 0x3fU;
        __Vdly__tt_um_chickenkatsudon_snake__DOT__state = 0U;
        __Vdly__tt_um_chickenkatsudon_snake__DOT__dir = 0U;
        __Vdly__tt_um_chickenkatsudon_snake__DOT__head = 0x65U;
        __Vdly__tt_um_chickenkatsudon_snake__DOT__tail = 0x63U;
        __Vdly__tt_um_chickenkatsudon_snake__DOT__food = 0x6bU;
        __Vdly__tt_um_chickenkatsudon_snake__DOT__len = 2U;
        __Vdly__tt_um_chickenkatsudon_snake__DOT__score = 0U;
        __Vdly__tt_um_chickenkatsudon_snake__DOT__frame_cnt = 0U;
        __Vdly__tt_um_chickenkatsudon_snake__DOT__do_step = 0U;
        __Vdly__tt_um_chickenkatsudon_snake__DOT__hit = 0U;
        __Vdly__tt_um_chickenkatsudon_snake__DOT__food_bad = 0U;
        __Vdlyvset__tt_um_chickenkatsudon_snake__DOT__ring__v64 = 1U;
        vlSelf->tt_um_chickenkatsudon_snake__DOT__next_dir = 0U;
    } else {
        if ((1U & (~ (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__move)))) {
            __Vdly__tt_um_chickenkatsudon_snake__DOT__ptr 
                = (0x3fU & ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__ptr) 
                            - (IData)(1U)));
        }
        if (((0U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__state)) 
             & ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__start_press) 
                | ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__want_v) 
                   & (1U != (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__want)))))) {
            __Vdly__tt_um_chickenkatsudon_snake__DOT__state = 1U;
        }
        if (((0x1e0U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)) 
             & (0U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)))) {
            if (((1U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__state)) 
                 & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__step_frame))) {
                __Vdly__tt_um_chickenkatsudon_snake__DOT__frame_cnt = 0U;
                __Vdly__tt_um_chickenkatsudon_snake__DOT__do_step = 1U;
                __Vdly__tt_um_chickenkatsudon_snake__DOT__dir 
                    = vlSelf->tt_um_chickenkatsudon_snake__DOT__next_dir;
            } else {
                __Vdly__tt_um_chickenkatsudon_snake__DOT__frame_cnt 
                    = (7U & ((IData)(1U) + (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__frame_cnt)));
                __Vdly__tt_um_chickenkatsudon_snake__DOT__do_step = 0U;
            }
        }
        if (((0x40U > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)) 
             & (0x1e1U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)))) {
            __Vdly__tt_um_chickenkatsudon_snake__DOT__hit 
                = ((0U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc))
                    ? (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__bite)
                    : ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hit) 
                       | (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__bite)));
        }
        if (((0x40U > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)) 
             & (0x1e3U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)))) {
            __Vdly__tt_um_chickenkatsudon_snake__DOT__food_bad 
                = ((0U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc))
                    ? ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_match) 
                       | ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__food) 
                          == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__head)))
                    : ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__food_bad) 
                       | (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_match)));
        }
        if (((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__move_slot) 
             & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__do_step))) {
            __Vdly__tt_um_chickenkatsudon_snake__DOT__do_step = 0U;
            if (((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__wall) 
                 | (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hit))) {
                __Vdly__tt_um_chickenkatsudon_snake__DOT__state = 2U;
            } else {
                if (vlSelf->tt_um_chickenkatsudon_snake__DOT__grow) {
                    __Vdly__tt_um_chickenkatsudon_snake__DOT__len 
                        = (0x7fU & ((IData)(1U) + (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__len)));
                } else {
                    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__d 
                        = vlSelf->tt_um_chickenkatsudon_snake__DOT__tail_dir;
                    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__p 
                        = vlSelf->tt_um_chickenkatsudon_snake__DOT__tail;
                    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__Vfuncout 
                        = ((0U == (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__d))
                            ? ((0xf0U & (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__p)) 
                               | (0xfU & ((IData)(1U) 
                                          + (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__p))))
                            : ((1U == (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__d))
                                ? ((0xf0U & (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__p)) 
                                   | (0xfU & ((IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__p) 
                                              - (IData)(1U))))
                                : ((2U == (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__d))
                                    ? ((0xf0U & (((IData)(1U) 
                                                  + 
                                                  ((IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__p) 
                                                   >> 4U)) 
                                                 << 4U)) 
                                       | (0xfU & (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__p)))
                                    : ((0xf0U & ((((IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__p) 
                                                   >> 4U) 
                                                  - (IData)(1U)) 
                                                 << 4U)) 
                                       | (0xfU & (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__p))))));
                    __Vdly__tt_um_chickenkatsudon_snake__DOT__tail 
                        = __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__2__Vfuncout;
                }
                __Vdly__tt_um_chickenkatsudon_snake__DOT__head 
                    = vlSelf->tt_um_chickenkatsudon_snake__DOT__new_head;
                if (vlSelf->tt_um_chickenkatsudon_snake__DOT__eat) {
                    if ((0x3eU != (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__score))) {
                        __Vdly__tt_um_chickenkatsudon_snake__DOT__score 
                            = (0x3fU & ((IData)(1U) 
                                        + (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__score)));
                    }
                    __Vdly__tt_um_chickenkatsudon_snake__DOT__food 
                        = vlSelf->tt_um_chickenkatsudon_snake__DOT__rnd_pos;
                }
            }
        }
        if ((((0x1e5U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)) 
              & (0x64U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc))) 
             & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__food_bad))) {
            __Vdly__tt_um_chickenkatsudon_snake__DOT__food 
                = vlSelf->tt_um_chickenkatsudon_snake__DOT__rnd_pos;
        }
        if (((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__want_v) 
             & ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__want) 
                != (1U ^ (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__dir))))) {
            vlSelf->tt_um_chickenkatsudon_snake__DOT__next_dir 
                = vlSelf->tt_um_chickenkatsudon_snake__DOT__want;
        }
    }
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v0 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x3eU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v1 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x3dU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v2 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x3cU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v3 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x3bU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v4 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x3aU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v5 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x39U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v6 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x38U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v7 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x37U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v8 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x36U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v9 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x35U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v10 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x34U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v11 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x33U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v12 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x32U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v13 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x31U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v14 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x30U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v15 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x2fU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v16 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x2eU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v17 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x2dU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v18 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x2cU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v19 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x2bU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v20 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x2aU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v21 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x29U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v22 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x28U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v23 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x27U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v24 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x26U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v25 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x25U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v26 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x24U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v27 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x23U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v28 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x22U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v29 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x21U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v30 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x20U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v31 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x1fU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v32 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x1eU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v33 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x1dU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v34 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x1cU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v35 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x1bU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v36 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x1aU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v37 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x19U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v38 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x18U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v39 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x17U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v40 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x16U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v41 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x15U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v42 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x14U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v43 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x13U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v44 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x12U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v45 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x11U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v46 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x10U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v47 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0xfU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v48 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0xeU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v49 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0xdU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v50 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0xcU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v51 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0xbU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v52 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0xaU];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v53 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [9U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v54 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [8U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v55 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [7U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v56 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [6U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v57 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [5U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v58 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [4U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v59 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [3U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v60 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [2U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v61 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [1U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v62 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0U];
    __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v63 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__move)
            ? (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__dir)
            : (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_dir));
    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__d 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x3fU];
    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__p 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_pos;
    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__Vfuncout 
        = ((0U == (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__d))
            ? ((0xf0U & (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__p)) 
               | (0xfU & ((IData)(1U) + (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__p))))
            : ((1U == (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__d))
                ? ((0xf0U & (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__p)) 
                   | (0xfU & ((IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__p) 
                              - (IData)(1U)))) : ((2U 
                                                   == (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__d))
                                                   ? 
                                                  ((0xf0U 
                                                    & (((IData)(1U) 
                                                        + 
                                                        ((IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__p) 
                                                         >> 4U)) 
                                                       << 4U)) 
                                                   | (0xfU 
                                                      & (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__p)))
                                                   : 
                                                  ((0xf0U 
                                                    & ((((IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__p) 
                                                         >> 4U) 
                                                        - (IData)(1U)) 
                                                       << 4U)) 
                                                   | (0xfU 
                                                      & (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__p))))));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__walk_pos 
        = __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__1__Vfuncout;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__start_prev 
        = (1U & ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn) 
                 >> 4U));
    __Vtableidx2 = ((0x100U & ((~ ((0x1eaU <= (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)) 
                                   & (0x1ecU > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)))) 
                               << 8U)) | (((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__rgb) 
                                           << 2U) | 
                                          ((2U & ((~ 
                                                   ((0x290U 
                                                     <= (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)) 
                                                    & (0x2f0U 
                                                       > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)))) 
                                                  << 1U)) 
                                           | (IData)(vlSelf->rst_n))));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__vga = 
        Vtt_um_chickenkatsudon_snake__ConstPool__TABLE_hd31901a8_0
        [__Vtableidx2];
    if ((0x27fU == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc))) {
        vlSelf->tt_um_chickenkatsudon_snake__DOT__rowmask = 0U;
    } else if ((((0x2c0U > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)) 
                 & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_valid)) 
                & ((0xfU & ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_pos) 
                            >> 4U)) == (0xfU & ((0x1fU 
                                                 & (((IData)(1U) 
                                                     + (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)) 
                                                    >> 5U)) 
                                                - (IData)(2U)))))) {
        vlSelf->tt_um_chickenkatsudon_snake__DOT__rowmask 
            = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__rowmask) 
               | (0xffffU & ((IData)(1U) << (0xfU & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_pos)))));
    }
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ptr = __Vdly__tt_um_chickenkatsudon_snake__DOT__ptr;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__food_bad 
        = __Vdly__tt_um_chickenkatsudon_snake__DOT__food_bad;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__frame_cnt 
        = __Vdly__tt_um_chickenkatsudon_snake__DOT__frame_cnt;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__do_step 
        = __Vdly__tt_um_chickenkatsudon_snake__DOT__do_step;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__hit = __Vdly__tt_um_chickenkatsudon_snake__DOT__hit;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__score 
        = __Vdly__tt_um_chickenkatsudon_snake__DOT__score;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__tail 
        = __Vdly__tt_um_chickenkatsudon_snake__DOT__tail;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__state 
        = __Vdly__tt_um_chickenkatsudon_snake__DOT__state;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__food 
        = __Vdly__tt_um_chickenkatsudon_snake__DOT__food;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__len = __Vdly__tt_um_chickenkatsudon_snake__DOT__len;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__head 
        = __Vdly__tt_um_chickenkatsudon_snake__DOT__head;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__hc = __Vdly__tt_um_chickenkatsudon_snake__DOT__hc;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__vc = __Vdly__tt_um_chickenkatsudon_snake__DOT__vc;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__rnd_pos 
        = ((0xf0U & (((0xcU <= (0xfU & ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__lfsr) 
                                        >> 4U))) ? 
                      (((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__lfsr) 
                        >> 4U) - (IData)(4U)) : ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__lfsr) 
                                                 >> 4U)) 
                     << 4U)) | (0xfU & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__lfsr)));
    vlSelf->uio_out = (((2U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__state)) 
                        << 7U) | (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__score));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_valid 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__ptr) 
           < (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__len));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__btn = vlSelf->tt_um_chickenkatsudon_snake__DOT__btn_s1;
    vlSelf->uo_out = vlSelf->tt_um_chickenkatsudon_snake__DOT__vga;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__h_end 
        = (0x31fU == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__v_end 
        = (0x20cU == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__move_slot 
        = ((0x1e2U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)) 
           & ((0x40U > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)) 
              & (0x3fU == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__ptr))));
    tt_um_chickenkatsudon_snake__DOT____VdfgTmp_h2d6462fd__0 
        = ((0xf0U & ((((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc) 
                       >> 5U) - (IData)(2U)) << 4U)) 
           | (0xfU & (((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc) 
                       >> 5U) - (IData)(2U))));
    tt_um_chickenkatsudon_snake__DOT__in_field = ((0x40U 
                                                   <= (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)) 
                                                  & ((0x240U 
                                                      > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)) 
                                                     & ((0x40U 
                                                         <= (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)) 
                                                        & (0x1c0U 
                                                           > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)))));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__dir = __Vdly__tt_um_chickenkatsudon_snake__DOT__dir;
    if (vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_is_tail) {
        vlSelf->tt_um_chickenkatsudon_snake__DOT__tail_dir 
            = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
            [0x3fU];
    }
    vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_is_tail 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__ptr) 
           == (0x7fU & ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__len) 
                        - (IData)(1U))));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_pos 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_is_tail)
            ? (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__tail)
            : (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__walk_pos));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x3fU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v0;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x3eU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v1;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x3dU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v2;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x3cU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v3;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x3bU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v4;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x3aU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v5;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x39U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v6;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x38U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v7;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x37U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v8;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x36U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v9;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x35U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v10;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x34U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v11;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x33U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v12;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x32U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v13;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x31U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v14;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x30U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v15;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x2fU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v16;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x2eU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v17;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x2dU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v18;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x2cU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v19;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x2bU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v20;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x2aU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v21;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x29U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v22;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x28U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v23;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x27U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v24;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x26U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v25;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x25U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v26;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x24U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v27;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x23U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v28;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x22U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v29;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x21U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v30;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x20U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v31;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x1fU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v32;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x1eU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v33;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x1dU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v34;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x1cU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v35;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x1bU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v36;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x1aU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v37;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x19U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v38;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x18U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v39;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x17U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v40;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x16U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v41;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x15U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v42;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x14U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v43;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x13U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v44;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x12U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v45;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x11U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v46;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0x10U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v47;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0xfU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v48;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0xeU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v49;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0xdU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v50;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0xcU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v51;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0xbU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v52;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0xaU] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v53;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[9U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v54;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[8U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v55;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[7U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v56;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[6U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v57;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[5U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v58;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[4U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v59;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[3U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v60;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[2U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v61;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[1U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v62;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0U] 
        = __Vdlyvval__tt_um_chickenkatsudon_snake__DOT__ring__v63;
    if (__Vdlyvset__tt_um_chickenkatsudon_snake__DOT__ring__v64) {
        vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[0U] = 0U;
        vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[1U] = 0U;
    }
    tt_um_chickenkatsudon_snake__DOT____VdfgTmp_h52ffbf81__0 
        = ((IData)(tt_um_chickenkatsudon_snake__DOT__in_field) 
           & ((2U <= (0x1fU & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc))) 
              & ((0x1eU > (0x1fU & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc))) 
                 & ((2U <= (0x1fU & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc))) 
                    & (0x1eU > (0x1fU & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)))))));
    __Vtableidx1 = (((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__head) 
                     << 2U) | (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__dir));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__wall 
        = Vtt_um_chickenkatsudon_snake__ConstPool__TABLE_h269d7b34_0
        [__Vtableidx1];
    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__d 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__dir;
    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__p 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__head;
    __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__Vfuncout 
        = ((0U == (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__d))
            ? ((0xf0U & (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__p)) 
               | (0xfU & ((IData)(1U) + (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__p))))
            : ((1U == (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__d))
                ? ((0xf0U & (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__p)) 
                   | (0xfU & ((IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__p) 
                              - (IData)(1U)))) : ((2U 
                                                   == (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__d))
                                                   ? 
                                                  ((0xf0U 
                                                    & (((IData)(1U) 
                                                        + 
                                                        ((IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__p) 
                                                         >> 4U)) 
                                                       << 4U)) 
                                                   | (0xfU 
                                                      & (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__p)))
                                                   : 
                                                  ((0xf0U 
                                                    & ((((IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__p) 
                                                         >> 4U) 
                                                        - (IData)(1U)) 
                                                       << 4U)) 
                                                   | (0xfU 
                                                      & (IData)(__Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__p))))));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__new_head 
        = __Vfunc_tt_um_chickenkatsudon_snake__DOT__step__0__Vfuncout;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_dir 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x3fU];
    vlSelf->tt_um_chickenkatsudon_snake__DOT__btn_s1 
        = (0x3fU & (IData)(vlSelf->ui_in));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__want_v = 1U;
    if ((1U & (~ (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn)))) {
        if ((1U & (~ ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn) 
                      >> 1U)))) {
            if ((1U & (~ ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn) 
                          >> 2U)))) {
                if ((1U & (~ ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn) 
                              >> 3U)))) {
                    vlSelf->tt_um_chickenkatsudon_snake__DOT__want_v = 0U;
                }
            }
        }
    }
    vlSelf->tt_um_chickenkatsudon_snake__DOT__want 
        = ((1U & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn))
            ? 3U : ((2U & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn))
                     ? 2U : ((4U & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn))
                              ? 1U : ((8U & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn))
                                       ? 0U : (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__next_dir)))));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__step_frame 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__frame_cnt) 
           >= ((0x20U & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn))
                ? 3U : 7U));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__start_press 
        = (1U & ((~ (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__start_prev)) 
                 & ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn) 
                    >> 4U)));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__rgb = 
        (((0x280U > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)) 
          & (0x1e0U > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)))
          ? (((IData)(tt_um_chickenkatsudon_snake__DOT____VdfgTmp_h52ffbf81__0) 
              & ((IData)(tt_um_chickenkatsudon_snake__DOT____VdfgTmp_h2d6462fd__0) 
                 == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__head)))
              ? ((2U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__state))
                  ? 0x30U : 0x2cU) : (((IData)(tt_um_chickenkatsudon_snake__DOT____VdfgTmp_h52ffbf81__0) 
                                       & ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__rowmask) 
                                          >> (0xfU 
                                              & (((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc) 
                                                  >> 5U) 
                                                 - (IData)(2U)))))
                                       ? 8U : (((IData)(tt_um_chickenkatsudon_snake__DOT__in_field) 
                                                & (((IData)(tt_um_chickenkatsudon_snake__DOT____VdfgTmp_h2d6462fd__0) 
                                                    == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__food)) 
                                                   & ((8U 
                                                       <= 
                                                       (0x1fU 
                                                        & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc))) 
                                                      & ((0x18U 
                                                          > 
                                                          (0x1fU 
                                                           & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc))) 
                                                         & ((8U 
                                                             <= 
                                                             (0x1fU 
                                                              & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc))) 
                                                            & (0x18U 
                                                               > 
                                                               (0x1fU 
                                                                & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc))))))))
                                                ? 0x31U
                                                : ((IData)(tt_um_chickenkatsudon_snake__DOT__in_field)
                                                    ? 1U
                                                    : 
                                                   (((0x38U 
                                                      <= (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)) 
                                                     & ((0x248U 
                                                         > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)) 
                                                        & ((0x38U 
                                                            <= (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)) 
                                                           & (0x1c8U 
                                                              > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)))))
                                                     ? 
                                                    ((2U 
                                                      == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__state))
                                                      ? 0x30U
                                                      : 
                                                     ((0U 
                                                       == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__state))
                                                       ? 7U
                                                       : 0x2aU))
                                                     : 
                                                    (((0x10U 
                                                       <= (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)) 
                                                      & ((0x28U 
                                                          > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)) 
                                                         & ((0x40U 
                                                             <= (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)) 
                                                            & ((0x240U 
                                                                > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)) 
                                                               & ((6U 
                                                                   > 
                                                                   (7U 
                                                                    & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc))) 
                                                                  & ((0x3fU 
                                                                      & (((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc) 
                                                                          - (IData)(0x40U)) 
                                                                         >> 3U)) 
                                                                     < (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__score)))))))
                                                      ? 0x3fU
                                                      : 0U))))))
          : 0U);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__eat = 
        ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__food) 
         == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__new_head));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_match 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_valid) 
           & ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_pos) 
              == ((0x1e1U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc))
                   ? (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__new_head)
                   : (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__food))));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__game_init 
        = (1U & ((~ (IData)(vlSelf->rst_n)) | ((2U 
                                                == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__state)) 
                                               & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__start_press))));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__grow 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__eat) 
           & (0x40U != (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__len)));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__move 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__move_slot) 
           & ((~ ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__wall) 
                  | ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hit) 
                     | (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__game_init)))) 
              & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__do_step)));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__bite 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_match) 
           & ((~ (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_is_tail)) 
              | (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__grow)));
}

void Vtt_um_chickenkatsudon_snake___024root___eval_nba(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___eval_nba\n"); );
    // Body
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vtt_um_chickenkatsudon_snake___024root___nba_sequent__TOP__0(vlSelf);
    }
}

void Vtt_um_chickenkatsudon_snake___024root___eval_triggers__act(Vtt_um_chickenkatsudon_snake___024root* vlSelf);

bool Vtt_um_chickenkatsudon_snake___024root___eval_phase__act(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___eval_phase__act\n"); );
    // Init
    VlTriggerVec<1> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vtt_um_chickenkatsudon_snake___024root___eval_triggers__act(vlSelf);
    __VactExecute = vlSelf->__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelf->__VactTriggered, vlSelf->__VnbaTriggered);
        vlSelf->__VnbaTriggered.thisOr(vlSelf->__VactTriggered);
        Vtt_um_chickenkatsudon_snake___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vtt_um_chickenkatsudon_snake___024root___eval_phase__nba(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___eval_phase__nba\n"); );
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelf->__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vtt_um_chickenkatsudon_snake___024root___eval_nba(vlSelf);
        vlSelf->__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___dump_triggers__ico(Vtt_um_chickenkatsudon_snake___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___dump_triggers__nba(Vtt_um_chickenkatsudon_snake___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___dump_triggers__act(Vtt_um_chickenkatsudon_snake___024root* vlSelf);
#endif  // VL_DEBUG

void Vtt_um_chickenkatsudon_snake___024root___eval(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___eval\n"); );
    // Init
    IData/*31:0*/ __VicoIterCount;
    CData/*0:0*/ __VicoContinue;
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VicoIterCount = 0U;
    vlSelf->__VicoFirstIteration = 1U;
    __VicoContinue = 1U;
    while (__VicoContinue) {
        if (VL_UNLIKELY((0x64U < __VicoIterCount))) {
#ifdef VL_DEBUG
            Vtt_um_chickenkatsudon_snake___024root___dump_triggers__ico(vlSelf);
#endif
            VL_FATAL_MT("../../src/project.v", 25, "", "Input combinational region did not converge.");
        }
        __VicoIterCount = ((IData)(1U) + __VicoIterCount);
        __VicoContinue = 0U;
        if (Vtt_um_chickenkatsudon_snake___024root___eval_phase__ico(vlSelf)) {
            __VicoContinue = 1U;
        }
        vlSelf->__VicoFirstIteration = 0U;
    }
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Vtt_um_chickenkatsudon_snake___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("../../src/project.v", 25, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelf->__VactIterCount = 0U;
        vlSelf->__VactContinue = 1U;
        while (vlSelf->__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelf->__VactIterCount))) {
#ifdef VL_DEBUG
                Vtt_um_chickenkatsudon_snake___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("../../src/project.v", 25, "", "Active region did not converge.");
            }
            vlSelf->__VactIterCount = ((IData)(1U) 
                                       + vlSelf->__VactIterCount);
            vlSelf->__VactContinue = 0U;
            if (Vtt_um_chickenkatsudon_snake___024root___eval_phase__act(vlSelf)) {
                vlSelf->__VactContinue = 1U;
            }
        }
        if (Vtt_um_chickenkatsudon_snake___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vtt_um_chickenkatsudon_snake___024root___eval_debug_assertions(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___eval_debug_assertions\n"); );
    // Body
    if (VL_UNLIKELY((vlSelf->ena & 0xfeU))) {
        Verilated::overWidthError("ena");}
    if (VL_UNLIKELY((vlSelf->clk & 0xfeU))) {
        Verilated::overWidthError("clk");}
    if (VL_UNLIKELY((vlSelf->rst_n & 0xfeU))) {
        Verilated::overWidthError("rst_n");}
}
#endif  // VL_DEBUG
