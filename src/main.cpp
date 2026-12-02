// Magical Language - mod phu tro doi ngon ngu cho mod Magical (magical.studio).
// 1 file duy nhat: bang dich + hook CCLabelBMFont (setString + create).
// Moi chu tieng Viet cua Magical duoc dich theo setting "language" (Tieng Viet / English).

#include <Geode/Geode.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include <chrono>

// Magical Language - bang dich (khong phu thuoc Geode, de kiem tra rieng).
// Dich cac chu tieng Viet khong dau cua mod Magical (magical.studio) sang English.

#include <algorithm>
#include <cctype>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace magical::lang {

    struct Entry { const char* vi; const char* en; };

    inline int langIndex(std::string const& l) {
        return (l == "English" || l == "en") ? 1 : 0;
    }

    inline const char* pick(Entry const& e, int idx) {
        return idx == 1 ? e.en : e.vi;
    }

    // Chuoi day du (da bo khoang trang dau/cuoi). {} = so.
    inline const std::vector<Entry>& exactList() {
        static const std::vector<Entry> v = {
            // --- Ten setting trong Settings for Magical ---
            {"Bat Auto Deco", "Enable Auto Deco"},
            {"Phong cach trang tri mac dinh", "Default decoration style"},
            {"Hoa tiet ben trong mac dinh", "Default inner pattern"},
            {"Bien the nen mac dinh", "Default background variant"},
            {"Dung mau tuy chinh", "Use custom color"},
            {"Mau RGB tuy chinh", "Custom RGB color"},
            {"Bat do sau 3D (Extrusion)", "Enable 3D depth (Extrusion)"},
            {"So doi tuong toi da moi lan chay", "Max objects per run"},
            {"Bat hoac tat Auto Deco.", "Turn Auto Deco on or off."},
            {"Mau mac dinh duoc chon trong cua so Auto Deco.", "Default style selected in the Auto Deco window."},
            {"Hoa tiet chi tiet ben trong cac khoi.", "Detailed pattern inside blocks."},
            {"Kieu nen duoc dung khi bat BG.", "Background style used when BG is on."},
            {"Ghi de bang mau mac dinh cua phong cach bang mau ban tu chon.", "Override the style's default color with your own color."},
            {"Mau RGB co ban tuy chinh, chon qua nut Mau tuy chinh trong Cai dat Studio.", "Your custom base RGB color, picked via the Custom color button in Studio Settings."},
            {"Them bong do do sau 3D dang cu cho cac cau truc duoc trang tri.", "Adds extruded 3D depth shadows to decorated structures."},
            {"Gioi han an toan de tranh giat lag hoac crash trinh chinh sua.", "Safety limit to avoid lag or editor crashes."},
            {"Ngon ngu", "Language"},
            {"Ngon ngu giao dien cua Magical. Can mod Magical Language de chuyen sang English.", "Interface language of Magical. Requires the Magical Language mod to switch to English."},
            {"Tieng Viet", "Vietnamese"},

            // --- Auto Deco Studio ---
            {"Trang tri", "Decorate"},
            {"Xoa Deco", "Clear Deco"},
            {"Cai dat", "Settings"},
            {"Cai dat Studio", "Studio Settings"},
            {"Kieu nen", "Background style"},
            {"Mau tuy chinh", "Custom color"},
            {"Moi phong cach", "Each style"},
            {"Bang mau phong cach", "Style palette"},
            {"Ban dau", "Original"},
            {"Bong hinh nhieu lop", "Layered shadows"},
            {"Cac goc", "Corners"},
            {"Cac soc", "Stripes"},
            {"Hoa van / Khung nhan", "Pattern / Frame"},
            {"Luoi / Ma tran", "Grid / Matrix"},
            {"Toi gian / Khong khi", "Minimal / Atmospheric"},
            {"BG: Hop kieu", "BG: Style-matched"},
            {"BG: ON", "BG: ON"},
            {"BG: OFF", "BG: OFF"},
            {"Do sau 3D: ON", "3D depth: ON"},
            {"Do sau 3D: OFF", "3D depth: OFF"},
            {"An khoi: ON", "Hide blocks: ON"},
            {"An khoi: OFF", "Hide blocks: OFF"},
            {"An doc: ON", "Hide slopes: ON"},
            {"An doc: OFF", "Hide slopes: OFF"},
            {"An nguy hiem: ON", "Hide hazards: ON"},
            {"An nguy hiem: OFF", "Hide hazards: OFF"},
            {"Chi tiet: Du", "Detail: Full"},
            {"Chi tiet: Gon", "Detail: Compact"},
            {"Hoa van: Auto", "Pattern: Auto"},
            {"Lop: Auto", "Layer: Auto"},
            {"Cai_dat_Studio", "Studio Settings"},
            {"Khoi", "Blocks"},
            {"Doc", "Slopes"},
            {"Gai", "Spikes"},
            {"Cua", "Saws"},
            {"Orb", "Orbs"},
            {"Chon khoi trong editor de xem thu!", "Select blocks in the editor to preview!"},
            {"Hay chon it nhat 1 khoi, gai, cua, banh rang, doc, orb hoac cong!", "Select at least 1 block, spike, saw, gear, slope, orb or portal!"},
            {"Khong co deco de xoa", "No deco to clear"},
            {"Khong co doi tuong nao khop bo loc loai dang bat!", "No objects match the enabled type filter!"},
            {"Da xoa {} vat deco!", "Cleared {} deco objects!"},
            {"Chon:{}/{} -> Lenh:{} -> Tao:{}", "Sel:{}/{} -> Cmds:{} -> Made:{}"},

            // --- Mo ta tung phong cach ---
            {"Modern: Tam vang am, vien dong & anh kinh bong", "Modern: Warm gold panels, bronze trim & glass shine"},
            {"Tech: Tam coban, vat canh doi & nut dan dien", "Tech: Cobalt panels, chamfered edges & circuit nodes"},
            {"Hell: Vo obsidian do tham, vet nut than & nhiet", "Hell: Dark red obsidian shell, coal cracks & heat"},
            {"Abyssal: Tam bien sau, vien an mon & bot khi", "Abyssal: Deep-sea panels, corroded trim & bubbles"},
            {"Candy: Tam hong tim & soc keo cheo", "Candy: Pink-purple panels & diagonal candy stripes"},
            {"Circuit: PCB xanh, vet dong & chan tiep xuc", "Circuit: Green PCB, copper traces & contact pads"},
            {"Cyber: Khung laser xanh, tia quet mo & den LED", "Cyber: Green laser frame, faint scan lines & LED lights"},
            {"Fortress: Tuong gach xep & lo chau mai (giu nguyen)", "Fortress: Stacked brick walls & arrow slits (unchanged)"},
            {"Frost: Xanh bang, tuyet, nhu bang & mat cat", "Frost: Icy blue, snow, icicles & cut facets"},
            {"Gilded: Tam do ruou vang, khung vang & hoa hong", "Gilded: Wine-red panels, gold frame & roses"},
            {"Glow: Loi den, vien phat sang & thanh den tam", "Glow: Dark core, glowing trim & light bars"},
            {"Inferno: Da chay xem, mach dung nham nong", "Inferno: Scorched rock, hot lava veins"},
            {"Moonlit: Cham nua dem, tia trang & bui sao", "Moonlit: Midnight dots, white rays & star dust"},
            {"Neon: Den hong tran, den xanh san & chan troi", "Neon: Pink lights, teal lights & horizon"},
            {"Nightmare: Tim bong dem, vet vuot & mat do", "Nightmare: Night-shadow purple, claw marks & red eyes"},
            {"Reactor: Thanh nhien lieu doc & san soc canh bao", "Reactor: Toxic fuel rods & warning-stripe floor"},
            {"Skyline: Thap xam, mai nha & cua so ho phach", "Skyline: Gray towers, rooftops & amber windows"},
            {"Solar: Ho phach ruc ro, tia nang & quang sang", "Solar: Bright amber, sun rays & halo"},
            {"Thorn: Xanh rung, day gai & canh cay", "Thorn: Forest green, thorny vines & branches"},
            {"Void: Khoi den thui, vien bac & cac vi sao", "Void: Pitch-black blocks, silver trim & stars"},
            {"Voltage: Tam than chi & tia set zigzag", "Voltage: Graphite panels & zigzag lightning"},
        };
        return v;
    }

    // Tu / nhan chi dung ben trong cau dang "Nhan: Gia tri" hoac cac doan cach nhau boi " | ".
    inline const std::vector<Entry>& partList() {
        static const std::vector<Entry> v = {
            {"Hoa van", "Pattern"},
            {"Do sau 3D", "3D depth"},
            {"Chi tiet", "Detail"},
            {"Mau", "Color"},
            {"Kieu", "Style"},
            {"Lop", "Layer"},
            {"Du", "Full"},
            {"Gon", "Compact"},
            {"Rieng", "Custom"},
            {"Hop kieu", "Style-matched"},
            {"An khoi", "Hide blocks"},
            {"An doc", "Hide slopes"},
            {"An nguy hiem", "Hide hazards"},
            {"ON", "ON"},
            {"OFF", "OFF"},
        };
        return v;
    }

    inline std::unordered_map<std::string, Entry const*> const& exactMap() {
        static const auto m = [] {
            std::unordered_map<std::string, Entry const*> r;
            for (auto const& e : exactList()) r[e.vi] = &e;
            return r;
        }();
        return m;
    }

    inline std::unordered_map<std::string, Entry const*> const& partMap() {
        static const auto m = [] {
            std::unordered_map<std::string, Entry const*> r;
            for (auto const& e : partList()) r[e.vi] = &e;
            return r;
        }();
        return m;
    }

    inline std::string trim(std::string const& s) {
        size_t a = 0, b = s.size();
        while (a < b && std::isspace((unsigned char)s[a])) ++a;
        while (b > a && std::isspace((unsigned char)s[b - 1])) --b;
        return s.substr(a, b - a);
    }

    // Tra cuu chuoi day du, co ho tro so (thay so bang {} roi dien lai).
    inline std::optional<std::string> translateCore(std::string const& core, int idx) {
        auto const& ex = exactMap();
        if (auto it = ex.find(core); it != ex.end()) return std::string(pick(*it->second, idx));

        bool hasDigit = std::any_of(core.begin(), core.end(), [](char c) { return std::isdigit((unsigned char)c) != 0; });
        if (!hasDigit) return std::nullopt;

        std::string tmpl;
        std::vector<std::string> nums;
        for (size_t i = 0; i < core.size();) {
            if (std::isdigit((unsigned char)core[i])) {
                size_t j = i;
                while (j < core.size() && std::isdigit((unsigned char)core[j])) ++j;
                nums.push_back(core.substr(i, j - i));
                tmpl += "{}";
                i = j;
            } else {
                tmpl += core[i++];
            }
        }
        auto it = ex.find(tmpl);
        if (it == ex.end()) return std::nullopt;

        std::string src = pick(*it->second, idx), out;
        size_t k = 0;
        for (size_t i = 0; i < src.size();) {
            if (src[i] == '{' && i + 1 < src.size() && src[i + 1] == '}' && k < nums.size()) {
                out += nums[k++];
                i += 2;
            } else {
                out += src[i++];
            }
        }
        return out;
    }

    inline std::optional<std::string> lookupPart(std::string const& s, int idx) {
        if (auto it = partMap().find(s); it != partMap().end()) return std::string(pick(*it->second, idx));
        if (auto it = exactMap().find(s); it != exactMap().end()) return std::string(pick(*it->second, idx));
        return std::nullopt;
    }

    // Mot doan: chuoi day du, hoac dang "Nhan: Gia tri".
    inline std::optional<std::string> translateSegment(std::string const& core, int idx) {
        if (auto r = translateCore(core, idx)) return r;
        auto pos = core.find(':');
        if (pos == std::string::npos) return std::nullopt;
        std::string sep = (pos + 1 < core.size() && core[pos + 1] == ' ') ? ": " : ":";
        std::string key = trim(core.substr(0, pos));
        std::string val = trim(core.substr(pos + 1));
        auto k = lookupPart(key, idx);
        auto v = lookupPart(val, idx);
        if (!k && !v) return std::nullopt;
        return (k ? *k : key) + sep + (v ? *v : val);
    }

    // Tra ve chuoi da dich, hoac nullopt neu khong can doi.
    inline std::optional<std::string> translateUncached(std::string const& in, int idx) {
        if (idx == 0) return std::nullopt;
        if (in.size() < 3 || in.size() > 300) return std::nullopt;
        if (!std::any_of(in.begin(), in.end(), [](char c) { return std::isalpha((unsigned char)c) != 0; })) return std::nullopt;

        // Giu nguyen khoang trang dau/cuoi
        size_t a = 0, b = in.size();
        while (a < b && std::isspace((unsigned char)in[a])) ++a;
        while (b > a && std::isspace((unsigned char)in[b - 1])) --b;
        std::string lead = in.substr(0, a), tail = in.substr(b), core = in.substr(a, b - a);

        if (auto r = translateCore(core, idx)) return lead + *r + tail;

        // Cau gom nhieu doan cach nhau boi '|'
        std::string out;
        bool changed = false;
        size_t start = 0;
        while (true) {
            size_t bar = core.find('|', start);
            std::string piece = core.substr(start, bar == std::string::npos ? std::string::npos : bar - start);
            size_t pa = 0, pb = piece.size();
            while (pa < pb && std::isspace((unsigned char)piece[pa])) ++pa;
            while (pb > pa && std::isspace((unsigned char)piece[pb - 1])) --pb;
            std::string pcore = piece.substr(pa, pb - pa);
            if (auto r = translateSegment(pcore, idx)) {
                out += piece.substr(0, pa) + *r + piece.substr(pb);
                changed = true;
            } else {
                out += piece;
            }
            if (bar == std::string::npos) break;
            out += '|';
            start = bar + 1;
        }
        if (!changed) return std::nullopt;
        return lead + out + tail;
    }

    inline std::optional<std::string> translate(std::string const& in, std::string const& lang) {
        int idx = langIndex(lang);
        if (idx == 0) return std::nullopt;
        // Loc nhanh: bo qua chuoi ngan / khong co chu cai (so, thoi gian...) truoc khi dung cache.
        if (in.size() < 3 || in.size() > 300) return std::nullopt;
        if (!std::any_of(in.begin(), in.end(), [](char c) { return std::isalpha((unsigned char)c) != 0; })) return std::nullopt;
        static std::unordered_map<std::string, std::optional<std::string>> cache;
        if (cache.size() > 4000) cache.clear();
        std::string key = std::to_string(idx) + '\x1f' + in;
        if (auto it = cache.find(key); it != cache.end()) return it->second;
        auto r = translateUncached(in, idx);
        cache.emplace(std::move(key), r);
        return r;
    }
}

#define MAGICAL_LANG_INIT_HOOK 1

using namespace geode::prelude;

// Doc setting "language" cua mod Magical (magical.studio) toi da 2 lan/giay.
static std::string const& currentLang() {
    static std::string cached = "Tieng Viet";
    static std::chrono::steady_clock::time_point last{};
    auto now = std::chrono::steady_clock::now();
    if (last.time_since_epoch().count() == 0 || now - last > std::chrono::milliseconds(500)) {
        last = now;
        std::string value = "Tieng Viet";
        bool loaded = false, has = false;
        if (auto m = Loader::get()->getLoadedMod("magical.studio")) {
            loaded = true;
            if (m->hasSetting("language")) {
                has = true;
                value = m->getSettingValue<std::string>("language");
            }
        }
        if (value != cached) {
            log::info("[MagicalLang] language = {} (magical.studio loaded: {}, has setting: {})", value, loaded, has);
            cached = value;
        }
    }
    return cached;
}

// Tra ve chuoi da dich neu dang o English va co ban dich, nguoc lai nullopt.
static std::optional<std::string> maybeTranslate(char const* str) {
    if (!str) return std::nullopt;
    auto const& lang = currentLang();
    if (lang != "English" && lang != "en") return std::nullopt;
    return magical::lang::translate(str, lang);
}

class $modify(MagicalLangLabel, CCLabelBMFont) {
    // Khi chu duoc doi sau khi nhan da tao.
    void setString(char const* str, bool needUpdateLabel) {
        if (auto t = maybeTranslate(str)) {
            CCLabelBMFont::setString(t->c_str(), needUpdateLabel);
            return;
        }
        CCLabelBMFont::setString(str, needUpdateLabel);
    }

    // Nhan tao truc tiep bang CCLabelBMFont::create (tieu de, ten setting...) khong qua setString,
    // nen hook them initWithString. Neu build loi, doi MAGICAL_LANG_INIT_HOOK thanh 0.
#if MAGICAL_LANG_INIT_HOOK
    bool initWithString(char const* str, char const* fnt, float width, CCTextAlignment align, CCPoint offset) {
        if (auto t = maybeTranslate(str)) {
            return CCLabelBMFont::initWithString(t->c_str(), fnt, width, align, offset);
        }
        return CCLabelBMFont::initWithString(str, fnt, width, align, offset);
    }
#endif
};
