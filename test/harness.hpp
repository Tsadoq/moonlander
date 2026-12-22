// Presses keys by their physical position and records every report as text.
#include <map>
#include <string>
#include <vector>
#include "test_common.hpp"
using testing::_;
using testing::Invoke;

static os_variant_t fake_os = OS_LINUX;
extern "C" os_variant_t detected_host_os(void) { return fake_os; }

typedef std::pair<int, int> Pos; // row, column
static const Pos LRED{5, 3}, RRED{11, 3}, H{8, 1}, J{8, 2}, C_{3, 3}, D_{2, 3}, S_{2, 2}, W_{1, 2}, E_{1, 3}, A_{2, 1}, U_{7, 2}, Q_{1, 1}, TWO{0, 2},
    LSHIFT{3, 0}, QUOTE{8, 6}, LEFT_OF_A{2, 0}, NAVTHUMB{5, 2}, TABTHUMB{11, 5}, RTHUMB_IN{11, 4}, RTHUMB_OUT{11, 6}, Y{7, 1}, O{7, 4}, P{7, 5}, N{9, 1}, DOT{9, 4},
    TOP_RIGHT_IN{6, 0}, ACC{7, 0}, SIX{6, 1}, SEVEN{6, 2}, EIGHT{6, 3}, SEMI{8, 5}, ONE{0, 1}, THREE{0, 3}, F_{2, 4}, LCORNER{4, 0}, RCORNER{10, 6}, X_{3, 2};

class Keys : public TestFixture {
   public:
    TestDriver               driver;
    std::vector<std::string> log;
    std::map<Pos, KeymapKey> slots;

    static std::string text(const report_keyboard_t &r) {
        static const char *mod[] = {"LCtl", "LSft", "LAlt", "LGui", "RCtl", "RSft", "RAlt", "RGui"};
        std::string        s;
        for (int i = 0; i < 8; i++)
            if (r.mods & (1 << i)) s += (s.empty() ? "" : "+") + std::string(mod[i]);
        for (uint8_t k : r.keys)
            if (k) {
                static const std::map<int, std::string> names = {{KC_TAB, "Tab"}, {KC_ESC, "Esc"}, {KC_LEFT, "Left"}, {KC_RGHT, "Right"}, {KC_DOWN, "Down"}, {KC_UP, "Up"}, {KC_HOME, "Home"}, {KC_END, "End"}, {KC_PSCR, "Print"}, {KC_GRV, "`"}, {KC_QUOT, "'"}, {KC_SPC, "Space"}, {KC_SCLN, ";"}};
                std::string n = k >= KC_A && k <= KC_Z ? std::string(1, char('a' + k - KC_A)) : k >= KC_1 && k <= KC_0 ? std::string(1, "1234567890"[k - KC_1]) : names.count(k) ? names.at(k) : "#" + std::to_string(k);
                s += (s.empty() ? "" : "+") + n;
            }
        return s.empty() ? "-" : s;
    }

    void SetUp() override {
        eeconfig_update_user(0);
        mode_setting = 0;
        super_count = app_count = 0;
        app_tab_down = false;
        EXPECT_CALL(driver, send_keyboard_mock(_)).WillRepeatedly(Invoke([this](report_keyboard_t &r) {
            std::string t = text(r);
            if (log.empty() || log.back() != t) log.push_back(t);
        }));
    }
    void TearDown() override {
        testing::Mock::VerifyAndClearExpectations(&driver);
    }
    // Map every used position on every layer from the real keymap.
    void use(std::initializer_list<Pos> positions) {
        int i = 0;
        for (Pos p : positions) {
            for (size_t l = 0; l < sizeof(real_keymaps) / sizeof(real_keymaps[0]); l++) {
                KeymapKey k(l, i % 10, i / 10, real_keymaps[l][p.first][p.second]);
                add_key(k);
                if (l == 0) slots.emplace(p, k);
            }
            i++;
        }
    }
    void down(Pos p) { slots.at(p).press(); run_one_scan_loop(); }
    void up(Pos p) { slots.at(p).release(); run_one_scan_loop(); }
    void tap(Pos p) { down(p); up(p); }
    std::string sent() {
        std::string s;
        for (auto &e : log) s += (s.empty() ? "" : " ") + e;
        log.clear();
        return s;
    }
    std::string hold_tap(Pos a, Pos b) { down(a); idle_for(5); tap(b); up(a); return sent(); }
};
