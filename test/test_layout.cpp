#include "test_common.hpp"
extern "C" {
#include "os_detection.h"
}
#define QMK_KEYBOARD_H "shim.h"
#pragma push_macro("MATRIX_ROWS")
#pragma push_macro("MATRIX_COLS")
#undef MATRIX_ROWS
#undef MATRIX_COLS
#define MATRIX_ROWS 12
#define MATRIX_COLS 7
#define keymaps real_keymaps
#include "keymap/keymap.c"
#undef keymaps
#pragma pop_macro("MATRIX_ROWS")
#pragma pop_macro("MATRIX_COLS")
#include "harness.hpp"

TEST_F(Keys, EscapeAndControl) {
    for (os_variant_t os : {OS_LINUX, OS_MACOS}) {
        fake_os = os;
        if (slots.empty()) use({LEFT_OF_A, D_, W_});
        tap(LEFT_OF_A); EXPECT_EQ(sent(), "Esc -");
        // Fast Ctrl+d and Ctrl+w must never send Esc.
        EXPECT_EQ(hold_tap(LEFT_OF_A, D_), "RCtl RCtl+d RCtl -");
        EXPECT_EQ(hold_tap(LEFT_OF_A, W_), "RCtl RCtl+w RCtl -");
    }
}
TEST_F(Keys, SuperAndApp) {
    use({LRED, RRED, LCORNER, RCORNER, H, C_, TABTHUMB, TWO});
    fake_os = OS_LINUX;
    for (Pos s : {LRED, RCORNER}) EXPECT_EQ(hold_tap(s, H), "LGui LGui+h LGui -");
    for (Pos a : {RRED, LCORNER}) EXPECT_EQ(hold_tap(a, C_), "LCtl LCtl+c LCtl -");
    EXPECT_EQ(hold_tap(RRED, TABTHUMB), "LCtl LCtl+Tab LCtl -");
    fake_os = OS_MACOS;
    for (Pos s : {LRED, RCORNER}) EXPECT_EQ(hold_tap(s, TWO), "LCtl+LAlt LCtl+LAlt+2 LCtl+LAlt -");
    for (Pos a : {RRED, LCORNER}) EXPECT_EQ(hold_tap(a, C_), "RGui RGui+c RGui -");
    EXPECT_EQ(hold_tap(RRED, TABTHUMB), "RGui - LCtl LCtl+Tab LCtl - RGui -");
}
TEST_F(Keys, SymbolsUnderRightThumb) {
    fake_os = OS_MACOS;
    use({TABTHUMB, D_, F_, S_, J, SEMI, LSHIFT});
    tap(TABTHUMB); EXPECT_EQ(sent(), "Tab -");
    idle_for(300);
    EXPECT_EQ(hold_tap(TABTHUMB, D_), "LSft LSft+9 LSft -");
    EXPECT_EQ(hold_tap(TABTHUMB, F_), "LSft LSft+0 LSft -");
    EXPECT_EQ(hold_tap(TABTHUMB, J), "4 -");
    down(LSHIFT); tap(SEMI); up(LSHIFT); EXPECT_EQ(sent(), "LSft LSft+; LSft -");
}
TEST_F(Keys, Navigation) {
    use({NAVTHUMB, H, J, Y, O, N, DOT, F_, D_});
    fake_os = OS_LINUX;
    EXPECT_EQ(hold_tap(NAVTHUMB, H), "Left -");
    EXPECT_EQ(hold_tap(NAVTHUMB, Y), "LCtl LCtl+Left LCtl -");
    EXPECT_EQ(hold_tap(NAVTHUMB, N), "Home -");
    EXPECT_EQ(hold_tap(NAVTHUMB, DOT), "End -");
    fake_os = OS_MACOS;
    EXPECT_EQ(hold_tap(NAVTHUMB, J), "Down -");
    EXPECT_EQ(hold_tap(NAVTHUMB, O), "LAlt LAlt+Right LAlt -");
    EXPECT_EQ(hold_tap(NAVTHUMB, N), "LGui LGui+Left LGui -");
    down(NAVTHUMB); down(F_); tap(O); up(F_); up(NAVTHUMB);
    EXPECT_EQ(sent(), "LSft LSft+LAlt LSft+LAlt+Right LSft+LAlt LSft -");
}
TEST_F(Keys, Accents) {
    use({ACC, A_, E_, W_, Q_, S_, X_, LSHIFT, H, U_, Y, P});
    auto accent = [&](Pos p) { tap(ACC); tap(p); return sent(); };
    fake_os = OS_MACOS;
    EXPECT_EQ(accent(A_), "LAlt LAlt+` LAlt - a -");
    EXPECT_EQ(accent(W_), "LAlt LAlt+e LAlt - e -");
    EXPECT_EQ(accent(Q_), "LAlt LAlt+u LAlt - a -");
    EXPECT_EQ(accent(S_), "LAlt LAlt+s LAlt -");
    EXPECT_EQ(accent(U_), "LAlt LAlt+` LAlt - u -"); // u gives ù, its neighbours ü and ö
    EXPECT_EQ(accent(Y), "LAlt LAlt+u LAlt - u -");
    EXPECT_EQ(accent(P), "LAlt LAlt+u LAlt - o -");
    tap(H); EXPECT_EQ(sent(), "h -"); // the accent layer is gone after one letter
    tap(A_); EXPECT_EQ(sent(), "a -");
    EXPECT_EQ(accent(X_), "x -");
    tap(A_); EXPECT_EQ(sent(), "a -");
    // Capital: the accent goes out without Shift, the letter with it, then Shift is held again.
    tap(ACC); down(LSHIFT); tap(A_); up(LSHIFT);
    EXPECT_EQ(sent(), "LSft LAlt LAlt+` LAlt - LSft LSft+a LSft - LSft -");
    fake_os = OS_LINUX;
    EXPECT_EQ(accent(E_), "RAlt RAlt+` RAlt - e -");
    EXPECT_EQ(accent(W_), "RAlt RAlt+e RAlt -");
    EXPECT_EQ(accent(Q_), "RAlt RAlt+q RAlt -");
}
TEST_F(Keys, PrintAndForce) {
    use({TOP_RIGHT_IN, NAVTHUMB, SIX, SEVEN, EIGHT, LRED, H});
    fake_os = OS_LINUX; tap(TOP_RIGHT_IN); EXPECT_EQ(sent(), "Print -");
    fake_os = OS_MACOS; tap(TOP_RIGHT_IN); EXPECT_EQ(sent(), "LCtl+LSft+LAlt LCtl+LSft+LAlt+s LCtl+LSft+LAlt -");
    hold_tap(NAVTHUMB, SEVEN); EXPECT_EQ(hold_tap(LRED, H), "LGui LGui+h LGui -");
    fake_os = OS_LINUX;
    hold_tap(NAVTHUMB, SIX); EXPECT_EQ(hold_tap(LRED, H), "LCtl+LAlt LCtl+LAlt+h LCtl+LAlt -");
    hold_tap(NAVTHUMB, EIGHT); EXPECT_EQ(mode_setting, 0);
}
TEST_F(Keys, IpadStyleStartIsMacAndUnsureIsLinux) {
    use({LRED, H});
    fake_os = OS_IOS;    EXPECT_EQ(hold_tap(LRED, H), "LCtl+LAlt LCtl+LAlt+h LCtl+LAlt -");
    fake_os = OS_UNSURE; EXPECT_EQ(hold_tap(LRED, H), "LGui LGui+h LGui -");
}
TEST_F(Keys, ForcedModeSurvivesUnplugging) {
    fake_os = OS_LINUX;
    use({LRED, H, NAVTHUMB, SIX});
    hold_tap(NAVTHUMB, SIX);
    mode_setting = 0; mode_load();
    EXPECT_EQ(mode_setting, 1);
    EXPECT_EQ(hold_tap(LRED, H), "LCtl+LAlt LCtl+LAlt+h LCtl+LAlt -");
}
TEST_F(Keys, ModeChangeWhileHeldLeavesNothingStuck) {
    fake_os = OS_LINUX;
    use({LRED, RRED, H});
    down(LRED); down(RRED); fake_os = OS_MACOS; up(LRED); up(RRED); tap(H);
    EXPECT_EQ(sent(), "LGui LCtl+LGui LCtl - h -");
}
