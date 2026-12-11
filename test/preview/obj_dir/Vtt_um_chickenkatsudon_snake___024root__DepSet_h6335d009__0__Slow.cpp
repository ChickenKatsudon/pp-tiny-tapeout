// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtt_um_chickenkatsudon_snake.h for the primary calling header

#include "Vtt_um_chickenkatsudon_snake__pch.h"
#include "Vtt_um_chickenkatsudon_snake___024root.h"

VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___eval_static(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___eval_static\n"); );
}

VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___eval_initial__TOP(Vtt_um_chickenkatsudon_snake___024root* vlSelf);

VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___eval_initial(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___eval_initial\n"); );
    // Body
    Vtt_um_chickenkatsudon_snake___024root___eval_initial__TOP(vlSelf);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = vlSelf->clk;
}

VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___eval_initial__TOP(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___eval_initial__TOP\n"); );
    // Body
    vlSelf->uio_oe = 0xffU;
}

VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___eval_final(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___eval_final\n"); );
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___dump_triggers__stl(Vtt_um_chickenkatsudon_snake___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vtt_um_chickenkatsudon_snake___024root___eval_phase__stl(Vtt_um_chickenkatsudon_snake___024root* vlSelf);

VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___eval_settle(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___eval_settle\n"); );
    // Init
    IData/*31:0*/ __VstlIterCount;
    CData/*0:0*/ __VstlContinue;
    // Body
    __VstlIterCount = 0U;
    vlSelf->__VstlFirstIteration = 1U;
    __VstlContinue = 1U;
    while (__VstlContinue) {
        if (VL_UNLIKELY((0x64U < __VstlIterCount))) {
#ifdef VL_DEBUG
            Vtt_um_chickenkatsudon_snake___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("../../src/project.v", 25, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vtt_um_chickenkatsudon_snake___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelf->__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___dump_triggers__stl(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VstlTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

extern const VlUnpacked<CData/*0:0*/, 1024> Vtt_um_chickenkatsudon_snake__ConstPool__TABLE_h269d7b34_0;

VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___stl_sequent__TOP__0(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___stl_sequent__TOP__0\n"); );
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
    SData/*9:0*/ __Vtableidx1;
    __Vtableidx1 = 0;
    // Body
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
    vlSelf->uo_out = vlSelf->tt_um_chickenkatsudon_snake__DOT__vga;
    vlSelf->tt_um_chickenkatsudon_snake__DOT__h_end 
        = (0x31fU == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__v_end 
        = (0x20cU == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__rnd_pos 
        = ((0xf0U & (((0xcU <= (0xfU & ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__lfsr) 
                                        >> 4U))) ? 
                      (((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__lfsr) 
                        >> 4U) - (IData)(4U)) : ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__lfsr) 
                                                 >> 4U)) 
                     << 4U)) | (0xfU & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__lfsr)));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_dir 
        = vlSelf->tt_um_chickenkatsudon_snake__DOT__ring
        [0x3fU];
    vlSelf->tt_um_chickenkatsudon_snake__DOT__want 
        = ((1U & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn))
            ? 3U : ((2U & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn))
                     ? 2U : ((4U & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn))
                              ? 1U : ((8U & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn))
                                       ? 0U : (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__next_dir)))));
    vlSelf->uio_out = (((2U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__state)) 
                        << 7U) | (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__score));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__step_frame 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__frame_cnt) 
           >= ((0x20U & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn))
                ? 3U : 7U));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__move_slot 
        = ((0x1e2U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)) 
           & ((0x40U > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)) 
              & (0x3fU == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__ptr))));
    __Vtableidx1 = (((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__head) 
                     << 2U) | (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__dir));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__wall 
        = Vtt_um_chickenkatsudon_snake__ConstPool__TABLE_h269d7b34_0
        [__Vtableidx1];
    vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_valid 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__ptr) 
           < (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__len));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__start_press 
        = (1U & ((~ (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__start_prev)) 
                 & ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__btn) 
                    >> 4U)));
    tt_um_chickenkatsudon_snake__DOT____VdfgTmp_h2d6462fd__0 
        = ((0xf0U & ((((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc) 
                       >> 5U) - (IData)(2U)) << 4U)) 
           | (0xfU & (((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc) 
                       >> 5U) - (IData)(2U))));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_is_tail 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__ptr) 
           == (0x7fU & ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__len) 
                        - (IData)(1U))));
    tt_um_chickenkatsudon_snake__DOT__in_field = ((0x40U 
                                                   <= (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)) 
                                                  & ((0x240U 
                                                      > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc)) 
                                                     & ((0x40U 
                                                         <= (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)) 
                                                        & (0x1c0U 
                                                           > (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)))));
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
    vlSelf->tt_um_chickenkatsudon_snake__DOT__game_init 
        = (1U & ((~ (IData)(vlSelf->rst_n)) | ((2U 
                                                == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__state)) 
                                               & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__start_press))));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_pos 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_is_tail)
            ? (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__tail)
            : (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__walk_pos));
    tt_um_chickenkatsudon_snake__DOT____VdfgTmp_h52ffbf81__0 
        = ((IData)(tt_um_chickenkatsudon_snake__DOT__in_field) 
           & ((2U <= (0x1fU & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc))) 
              & ((0x1eU > (0x1fU & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hc))) 
                 & ((2U <= (0x1fU & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc))) 
                    & (0x1eU > (0x1fU & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc)))))));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__eat = 
        ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__food) 
         == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__new_head));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__move 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__move_slot) 
           & ((~ ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__wall) 
                  | ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__hit) 
                     | (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__game_init)))) 
              & (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__do_step)));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_match 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_valid) 
           & ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_pos) 
              == ((0x1e1U == (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__vc))
                   ? (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__new_head)
                   : (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__food))));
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
    vlSelf->tt_um_chickenkatsudon_snake__DOT__grow 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__eat) 
           & (0x40U != (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__len)));
    vlSelf->tt_um_chickenkatsudon_snake__DOT__bite 
        = ((IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_match) 
           & ((~ (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_is_tail)) 
              | (IData)(vlSelf->tt_um_chickenkatsudon_snake__DOT__grow)));
}

VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___eval_stl(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___eval_stl\n"); );
    // Body
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vtt_um_chickenkatsudon_snake___024root___stl_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___eval_triggers__stl(Vtt_um_chickenkatsudon_snake___024root* vlSelf);

VL_ATTR_COLD bool Vtt_um_chickenkatsudon_snake___024root___eval_phase__stl(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___eval_phase__stl\n"); );
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vtt_um_chickenkatsudon_snake___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelf->__VstlTriggered.any();
    if (__VstlExecute) {
        Vtt_um_chickenkatsudon_snake___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___dump_triggers__ico(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VicoTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___dump_triggers__act(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VactTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge clk)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___dump_triggers__nba(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___dump_triggers__nba\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VnbaTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge clk)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtt_um_chickenkatsudon_snake___024root___ctor_var_reset(Vtt_um_chickenkatsudon_snake___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtt_um_chickenkatsudon_snake__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtt_um_chickenkatsudon_snake___024root___ctor_var_reset\n"); );
    // Body
    vlSelf->ui_in = VL_RAND_RESET_I(8);
    vlSelf->uo_out = VL_RAND_RESET_I(8);
    vlSelf->uio_in = VL_RAND_RESET_I(8);
    vlSelf->uio_out = VL_RAND_RESET_I(8);
    vlSelf->uio_oe = VL_RAND_RESET_I(8);
    vlSelf->ena = VL_RAND_RESET_I(1);
    vlSelf->clk = VL_RAND_RESET_I(1);
    vlSelf->rst_n = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__hc = VL_RAND_RESET_I(10);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__vc = VL_RAND_RESET_I(10);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__h_end = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__v_end = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__btn_s1 = VL_RAND_RESET_I(6);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__btn = VL_RAND_RESET_I(6);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__start_prev = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__start_press = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__state = VL_RAND_RESET_I(2);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__dir = VL_RAND_RESET_I(2);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__next_dir = VL_RAND_RESET_I(2);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__head = VL_RAND_RESET_I(8);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__tail = VL_RAND_RESET_I(8);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__food = VL_RAND_RESET_I(8);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__len = VL_RAND_RESET_I(7);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__score = VL_RAND_RESET_I(6);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__frame_cnt = VL_RAND_RESET_I(3);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__do_step = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__hit = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__food_bad = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__tail_dir = VL_RAND_RESET_I(2);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__lfsr = VL_RAND_RESET_I(16);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__rnd_pos = VL_RAND_RESET_I(8);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__new_head = VL_RAND_RESET_I(8);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__wall = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__eat = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__grow = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 64; ++__Vi0) {
        vlSelf->tt_um_chickenkatsudon_snake__DOT__ring[__Vi0] = VL_RAND_RESET_I(2);
    }
    vlSelf->tt_um_chickenkatsudon_snake__DOT__ptr = VL_RAND_RESET_I(6);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__walk_pos = VL_RAND_RESET_I(8);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_dir = VL_RAND_RESET_I(2);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_valid = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_is_tail = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_pos = VL_RAND_RESET_I(8);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__game_init = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__move_slot = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__move = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__cur_match = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__bite = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__rowmask = VL_RAND_RESET_I(16);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__step_frame = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__want = VL_RAND_RESET_I(2);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__want_v = VL_RAND_RESET_I(1);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__rgb = VL_RAND_RESET_I(6);
    vlSelf->tt_um_chickenkatsudon_snake__DOT__vga = VL_RAND_RESET_I(8);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = VL_RAND_RESET_I(1);
}
