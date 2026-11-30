// Magical Language - mod phu tro doi ngon ngu cho mod Magical (magical.studio).
// 1 file duy nhat: bang dich + hook CCLabelBMFont::setString.
// Moi chu tieng Viet cua Magical duoc dich theo setting "language" (vi / en / es / ko).

#include <Geode/Geode.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include <chrono>

// Magical Language - bang dich (khong phu thuoc Geode, de kiem tra rieng).
// Dich cac chu tieng Viet khong dau cua mod Magical (magical.studio) sang en / es / ko.

#include <algorithm>
#include <cctype>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace magical::lang {

    // Font GD khong co Hangul. De false: tieng Han tu dong hien tieng Anh.
    // Dat true neu sau nay them bitmap font co Hangul.
    constexpr bool kHangulFontAvailable = false;

    struct Entry { const char* vi; const char* en; const char* es; const char* ko; };

    inline int langIndex(std::string const& l) {
        if (l == "en") return 1;
        if (l == "es") return 2;
        if (l == "ko") return kHangulFontAvailable ? 3 : 1;
        return 0;
    }

    inline const char* pick(Entry const& e, int idx) {
        switch (idx) { case 1: return e.en; case 2: return e.es; case 3: return e.ko; default: return e.vi; }
    }

    // Chuoi day du (da bo khoang trang dau/cuoi). {} = so.
    inline const std::vector<Entry>& exactList() {
        static const std::vector<Entry> v = {
            // --- Ten setting trong Settings for Magical ---
            {"Bat Auto Deco", "Enable Auto Deco", "Activar Auto Deco", "Auto Deco 켜기"},
            {"Phong cach trang tri mac dinh", "Default decoration style", "Estilo de decoracion predeterminado", "기본 장식 스타일"},
            {"Hoa tiet ben trong mac dinh", "Default inner pattern", "Patron interior predeterminado", "기본 내부 패턴"},
            {"Bien the nen mac dinh", "Default background variant", "Variante de fondo predeterminada", "기본 배경 변형"},
            {"Dung mau tuy chinh", "Use custom color", "Usar color personalizado", "사용자 색상 사용"},
            {"Mau RGB tuy chinh", "Custom RGB color", "Color RGB personalizado", "사용자 RGB 색상"},
            {"Bat do sau 3D (Extrusion)", "Enable 3D depth (Extrusion)", "Activar profundidad 3D (Extrusion)", "3D 깊이 켜기 (Extrusion)"},
            {"So doi tuong toi da moi lan chay", "Max objects per run", "Maximo de objetos por ejecucion", "실행당 최대 오브젝트 수"},

            // --- Auto Deco Studio ---
            {"Trang tri", "Decorate", "Decorar", "장식"},
            {"Xoa Deco", "Clear Deco", "Quitar Deco", "Deco 제거"},
            {"Cai dat", "Settings", "Ajustes", "설정"},
            {"Cai dat Studio", "Studio Settings", "Ajustes del Studio", "Studio 설정"},
            {"Kieu nen", "Background style", "Estilo de fondo", "배경 스타일"},
            {"Mau tuy chinh", "Custom color", "Color personalizado", "사용자 색상"},
            {"Moi phong cach", "Each style", "Cada estilo", "스타일별"},
            {"Bang mau phong cach", "Style palette", "Paleta de estilos", "스타일 팔레트"},
            {"Ban dau", "Original", "Original", "원본"},
            {"Bong hinh nhieu lop", "Layered shadows", "Sombras en capas", "겹친 그림자"},
            {"Cac goc", "Corners", "Esquinas", "모서리"},
            {"Cac soc", "Stripes", "Rayas", "줄무늬"},
            {"Hoa van / Khung nhan", "Pattern / Frame", "Patron / Marco", "패턴 / 프레임"},
            {"Luoi / Ma tran", "Grid / Matrix", "Rejilla / Matriz", "격자 / 매트릭스"},
            {"Toi gian / Khong khi", "Minimal / Atmospheric", "Minimo / Ambiental", "미니멀 / 분위기"},
            {"BG: Hop kieu", "BG: Style-matched", "BG: Segun estilo", "BG: 스타일 맞춤"},
            {"BG: ON", "BG: ON", "BG: SI", "BG: 켜짐"},
            {"BG: OFF", "BG: OFF", "BG: NO", "BG: 꺼짐"},
            {"Do sau 3D: ON", "3D depth: ON", "Profundidad 3D: SI", "3D 깊이: 켜짐"},
            {"Do sau 3D: OFF", "3D depth: OFF", "Profundidad 3D: NO", "3D 깊이: 꺼짐"},
            {"An khoi: ON", "Hide blocks: ON", "Ocultar bloques: SI", "블록 숨김: 켜짐"},
            {"An khoi: OFF", "Hide blocks: OFF", "Ocultar bloques: NO", "블록 숨김: 꺼짐"},
            {"An doc: ON", "Hide slopes: ON", "Ocultar rampas: SI", "경사 숨김: 켜짐"},
            {"An doc: OFF", "Hide slopes: OFF", "Ocultar rampas: NO", "경사 숨김: 꺼짐"},
            {"An nguy hiem: ON", "Hide hazards: ON", "Ocultar peligros: SI", "위험물 숨김: 켜짐"},
            {"An nguy hiem: OFF", "Hide hazards: OFF", "Ocultar peligros: NO", "위험물 숨김: 꺼짐"},
            {"Chi tiet: Du", "Detail: Full", "Detalle: Completo", "세부: 전체"},
            {"Chi tiet: Gon", "Detail: Compact", "Detalle: Compacto", "세부: 간결"},
            {"Hoa van: Auto", "Pattern: Auto", "Patron: Auto", "패턴: 자동"},
            {"Lop: Auto", "Layer: Auto", "Capa: Auto", "레이어: 자동"},
            {"Chon khoi trong editor de xem thu!", "Select blocks in the editor to preview!", "Selecciona bloques en el editor para previsualizar!", "에디터에서 블록을 선택해 미리보세요!"},
            {"Hay chon it nhat 1 khoi, gai, cua, banh rang, doc, orb hoac cong!", "Select at least 1 block, spike, saw, gear, slope, orb or portal!", "Selecciona al menos 1 bloque, pico, sierra, engranaje, rampa, orbe o portal!", "블록, 가시, 톱, 기어, 경사, 오브, 포털을 1개 이상 선택하세요!"},
            {"Khong co deco de xoa", "No deco to clear", "No hay deco que quitar", "제거할 Deco가 없습니다"},
            {"Khong co doi tuong nao khop bo loc loai dang bat!", "No objects match the enabled type filter!", "Ningun objeto coincide con el filtro de tipo activo!", "켜진 유형 필터와 일치하는 오브젝트가 없습니다!"},
            {"Da xoa {} vat deco!", "Cleared {} deco objects!", "Se quitaron {} objetos deco!", "Deco 오브젝트 {}개 제거됨!"},
            {"Chon:{}/{} -> Lenh:{} -> Tao:{}", "Sel:{}/{} -> Cmds:{} -> Made:{}", "Sel:{}/{} -> Cmds:{} -> Creados:{}", "선택:{}/{} -> 명령:{} -> 생성:{}"},

            // --- Mo ta tung phong cach ---
            {"Modern: Tam vang am, vien dong & anh kinh bong", "Modern: Warm gold panels, bronze trim & glass shine", "Modern: Paneles dorados calidos, borde bronce y brillo de cristal", "Modern: 따뜻한 금빛 패널, 청동 테두리, 유리 광택"},
            {"Tech: Tam coban, vat canh doi & nut dan dien", "Tech: Cobalt panels, chamfered edges & circuit nodes", "Tech: Paneles cobalto, bordes biselados y nodos de circuito", "Tech: 코발트 패널, 모따기 모서리, 회로 노드"},
            {"Hell: Vo obsidian do tham, vet nut than & nhiet", "Hell: Dark red obsidian shell, coal cracks & heat", "Hell: Casco de obsidiana rojo oscuro, grietas de carbon y calor", "Hell: 짙은 붉은 흑요석 외피, 석탄 균열, 열기"},
            {"Abyssal: Tam bien sau, vien an mon & bot khi", "Abyssal: Deep-sea panels, corroded trim & bubbles", "Abyssal: Paneles de mar profundo, borde corroido y burbujas", "Abyssal: 심해 패널, 부식된 테두리, 기포"},
            {"Candy: Tam hong tim & soc keo cheo", "Candy: Pink-purple panels & diagonal candy stripes", "Candy: Paneles rosa-morado y rayas de caramelo diagonales", "Candy: 분홍보라 패널, 대각선 사탕 줄무늬"},
            {"Circuit: PCB xanh, vet dong & chan tiep xuc", "Circuit: Green PCB, copper traces & contact pads", "Circuit: PCB verde, pistas de cobre y puntos de contacto", "Circuit: 녹색 PCB, 구리 배선, 접점 패드"},
            {"Cyber: Khung laser xanh, tia quet mo & den LED", "Cyber: Green laser frame, faint scan lines & LED lights", "Cyber: Marco laser verde, lineas de escaneo tenues y luces LED", "Cyber: 녹색 레이저 프레임, 희미한 스캔 라인, LED 조명"},
            {"Fortress: Tuong gach xep & lo chau mai (giu nguyen)", "Fortress: Stacked brick walls & arrow slits (unchanged)", "Fortress: Muros de ladrillo apilados y troneras (sin cambios)", "Fortress: 쌓은 벽돌 벽과 화살 구멍 (변경 없음)"},
            {"Frost: Xanh bang, tuyet, nhu bang & mat cat", "Frost: Icy blue, snow, icicles & cut facets", "Frost: Azul helado, nieve, carambanos y facetas talladas", "Frost: 얼음 푸른색, 눈, 고드름, 컷 면"},
            {"Gilded: Tam do ruou vang, khung vang & hoa hong", "Gilded: Wine-red panels, gold frame & roses", "Gilded: Paneles rojo vino, marco dorado y rosas", "Gilded: 와인색 패널, 금색 프레임, 장미"},
            {"Glow: Loi den, vien phat sang & thanh den tam", "Glow: Dark core, glowing trim & light bars", "Glow: Nucleo oscuro, borde brillante y barras de luz", "Glow: 어두운 중심, 빛나는 테두리, 조명 바"},
            {"Inferno: Da chay xem, mach dung nham nong", "Inferno: Scorched rock, hot lava veins", "Inferno: Roca chamuscada, venas de lava caliente", "Inferno: 그을린 바위, 뜨거운 용암 줄기"},
            {"Moonlit: Cham nua dem, tia trang & bui sao", "Moonlit: Midnight dots, white rays & star dust", "Moonlit: Puntos de medianoche, rayos blancos y polvo de estrellas", "Moonlit: 한밤의 점, 흰 광선, 별 먼지"},
            {"Neon: Den hong tran, den xanh san & chan troi", "Neon: Pink lights, teal lights & horizon", "Neon: Luces rosas, luces turquesa y horizonte", "Neon: 분홍 조명, 청록 조명, 지평선"},
            {"Nightmare: Tim bong dem, vet vuot & mat do", "Nightmare: Night-shadow purple, claw marks & red eyes", "Nightmare: Morado sombra nocturna, marcas de garras y ojos rojos", "Nightmare: 밤그림자 보라색, 할퀸 자국, 붉은 눈"},
            {"Reactor: Thanh nhien lieu doc & san soc canh bao", "Reactor: Toxic fuel rods & warning-stripe floor", "Reactor: Barras de combustible toxicas y suelo de rayas de advertencia", "Reactor: 독성 연료봉, 경고 줄무늬 바닥"},
            {"Skyline: Thap xam, mai nha & cua so ho phach", "Skyline: Gray towers, rooftops & amber windows", "Skyline: Torres grises, tejados y ventanas ambar", "Skyline: 회색 탑, 지붕, 호박색 창문"},
            {"Solar: Ho phach ruc ro, tia nang & quang sang", "Solar: Bright amber, sun rays & halo", "Solar: Ambar brillante, rayos de sol y halo", "Solar: 찬란한 호박색, 햇살, 후광"},
            {"Thorn: Xanh rung, day gai & canh cay", "Thorn: Forest green, thorny vines & branches", "Thorn: Verde bosque, enredaderas espinosas y ramas", "Thorn: 숲 녹색, 가시덩굴, 나뭇가지"},
            {"Void: Khoi den thui, vien bac & cac vi sao", "Void: Pitch-black blocks, silver trim & stars", "Void: Bloques negro azabache, borde plateado y estrellas", "Void: 새까만 블록, 은색 테두리, 별"},
            {"Voltage: Tam than chi & tia set zigzag", "Voltage: Graphite panels & zigzag lightning", "Voltage: Paneles de grafito y rayos en zigzag", "Voltage: 흑연 패널, 지그재그 번개"},
        };
        return v;
    }

    // Tu / nhan chi dung ben trong cau dang "Nhan: Gia tri" hoac cac doan cach nhau boi " | ".
    inline const std::vector<Entry>& partList() {
        static const std::vector<Entry> v = {
            {"Hoa van", "Pattern", "Patron", "패턴"},
            {"Do sau 3D", "3D depth", "Profundidad 3D", "3D 깊이"},
            {"Chi tiet", "Detail", "Detalle", "세부"},
            {"Mau", "Color", "Color", "색상"},
            {"Kieu", "Style", "Estilo", "스타일"},
            {"Lop", "Layer", "Capa", "레이어"},
            {"Du", "Full", "Completo", "전체"},
            {"Gon", "Compact", "Compacto", "간결"},
            {"Hop kieu", "Style-matched", "Segun estilo", "스타일 맞춤"},
            {"An khoi", "Hide blocks", "Ocultar bloques", "블록 숨김"},
            {"An doc", "Hide slopes", "Ocultar rampas", "경사 숨김"},
            {"An nguy hiem", "Hide hazards", "Ocultar peligros", "위험물 숨김"},
            {"ON", "ON", "SI", "켜짐"},
            {"OFF", "OFF", "NO", "꺼짐"},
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
        static std::unordered_map<std::string, std::optional<std::string>> cache;
        if (cache.size() > 4000) cache.clear();
        std::string key = std::to_string(idx) + '\x1f' + in;
        if (auto it = cache.find(key); it != cache.end()) return it->second;
        auto r = translateUncached(in, idx);
        cache.emplace(std::move(key), r);
        return r;
    }
}

using namespace geode::prelude;

// Doc setting toi da 2 lan/giay de khong lam cham game.
static std::string const& currentLang() {
    static std::string cached = "vi";
    static std::chrono::steady_clock::time_point last{};
    auto now = std::chrono::steady_clock::now();
    if (last.time_since_epoch().count() == 0 || now - last > std::chrono::milliseconds(500)) {
        last = now;
        cached = Mod::get()->getSettingValue<std::string>("language");
    }
    return cached;
}

class $modify(MagicalLangLabel, CCLabelBMFont) {
    void setString(char const* str, bool needUpdateLabel) {
        if (str) {
            auto const& lang = currentLang();
            if (lang != "vi") {
                if (auto translated = magical::lang::translate(str, lang)) {
                    CCLabelBMFont::setString(translated->c_str(), needUpdateLabel);
                    return;
                }
            }
        }
        CCLabelBMFont::setString(str, needUpdateLabel);
    }
};
