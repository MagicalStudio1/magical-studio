#pragma once
// Magical - Localization (vi, en, es, ko)
// Chu khong dau vi font GD thieu ky tu co dau.
// Them ngon ngu moi: tao Table moi trong table() va them vao kLangs.

#include <Geode/Geode.hpp>
#include <string>
#include <unordered_map>
#include <vector>

namespace magical::loc {

    // Dat true khi mod da kem bitmap font co Hangul.
    constexpr bool kHangulFontAvailable = false;

    inline const std::vector<std::string> kLangs = {"vi", "en", "es", "ko"};

    inline std::string langName(std::string const& l) {
        if (l == "vi") return "Tieng Viet";
        if (l == "es") return "Espanol";
        if (l == "ko") return kHangulFontAvailable ? "한국어" : "Korean";
        return "English";
    }

    using Table = std::unordered_map<std::string, std::string>;

    inline const Table& table(std::string const& lang) {
        static const Table vi = {
            {"ui.title", "Auto Deco Studio"}, {"ui.button", "Deco"},
            {"ui.language", "Ngon ngu"}, {"ui.style", "Phong cach"},
            {"ui.pattern", "Hoa tiet"}, {"ui.bg", "Nen"},
            {"ui.3d", "Do sau 3D"}, {"ui.color", "Mau tuy chinh"},
            {"ui.on", "BAT"}, {"ui.off", "TAT"},
            {"ui.decorate", "Trang tri"}, {"ui.remove", "Xoa Deco"}, {"ui.close", "Dong"},
            {"pattern.auto", "Tu dong"}, {"pattern.clean", "Sach"}, {"pattern.focal", "Tam diem"},
            {"pattern.corners", "Goc"}, {"pattern.stripes", "Soc"}, {"pattern.grid", "Luoi"},
            {"bg.style", "Theo style"}, {"bg.grid", "Luoi"}, {"bg.layered", "Nhieu lop"},
            {"bg.minimal", "Toi gian"}, {"bg.patterned", "Khung"}, {"bg.none", "Khong"},
            {"msg.noselect", "Hay chon khoi hoac gai truoc!"},
            {"msg.done", "Da tao {} doi tuong."},
            {"msg.limit", "Dat gioi han {} doi tuong."},
            {"msg.removed", "Da xoa {} doi tuong."},
            {"msg.nothing", "Khong co gi de xoa."},
        };
        static const Table en = {
            {"ui.title", "Auto Deco Studio"}, {"ui.button", "Deco"},
            {"ui.language", "Language"}, {"ui.style", "Style"},
            {"ui.pattern", "Pattern"}, {"ui.bg", "Background"},
            {"ui.3d", "3D depth"}, {"ui.color", "Custom color"},
            {"ui.on", "ON"}, {"ui.off", "OFF"},
            {"ui.decorate", "Decorate"}, {"ui.remove", "Remove Deco"}, {"ui.close", "Close"},
            {"pattern.auto", "Auto"}, {"pattern.clean", "Clean"}, {"pattern.focal", "Focal"},
            {"pattern.corners", "Corners"}, {"pattern.stripes", "Stripes"}, {"pattern.grid", "Grid"},
            {"bg.style", "Style"}, {"bg.grid", "Grid"}, {"bg.layered", "Layered"},
            {"bg.minimal", "Minimal"}, {"bg.patterned", "Patterned"}, {"bg.none", "None"},
            {"msg.noselect", "Select blocks or spikes first!"},
            {"msg.done", "Created {} objects."},
            {"msg.limit", "Object limit reached ({})."},
            {"msg.removed", "Removed {} objects."},
            {"msg.nothing", "Nothing to remove."},
        };
        static const Table es = {
            {"ui.title", "Auto Deco Studio"}, {"ui.button", "Deco"},
            {"ui.language", "Idioma"}, {"ui.style", "Estilo"},
            {"ui.pattern", "Patron"}, {"ui.bg", "Fondo"},
            {"ui.3d", "Profundidad 3D"}, {"ui.color", "Color propio"},
            {"ui.on", "SI"}, {"ui.off", "NO"},
            {"ui.decorate", "Decorar"}, {"ui.remove", "Quitar Deco"}, {"ui.close", "Cerrar"},
            {"pattern.auto", "Auto"}, {"pattern.clean", "Limpio"}, {"pattern.focal", "Focal"},
            {"pattern.corners", "Esquinas"}, {"pattern.stripes", "Rayas"}, {"pattern.grid", "Rejilla"},
            {"bg.style", "Estilo"}, {"bg.grid", "Rejilla"}, {"bg.layered", "Capas"},
            {"bg.minimal", "Minimo"}, {"bg.patterned", "Marco"}, {"bg.none", "Ninguno"},
            {"msg.noselect", "Selecciona bloques o picos primero!"},
            {"msg.done", "Se crearon {} objetos."},
            {"msg.limit", "Limite de objetos alcanzado ({})."},
            {"msg.removed", "Se quitaron {} objetos."},
            {"msg.nothing", "Nada que quitar."},
        };
        static const Table ko = {
            {"ui.title", "Auto Deco Studio"}, {"ui.button", "Deco"},
            {"ui.language", "언어"}, {"ui.style", "스타일"},
            {"ui.pattern", "패턴"}, {"ui.bg", "배경"},
            {"ui.3d", "3D 깊이"}, {"ui.color", "사용자 색상"},
            {"ui.on", "켜짐"}, {"ui.off", "꺼짐"},
            {"ui.decorate", "장식"}, {"ui.remove", "Deco 제거"}, {"ui.close", "닫기"},
            {"pattern.auto", "자동"}, {"pattern.clean", "깔끔"}, {"pattern.focal", "중앙"},
            {"pattern.corners", "모서리"}, {"pattern.stripes", "줄무늬"}, {"pattern.grid", "격자"},
            {"bg.style", "스타일"}, {"bg.grid", "격자"}, {"bg.layered", "겹침"},
            {"bg.minimal", "최소"}, {"bg.patterned", "프레임"}, {"bg.none", "없음"},
            {"msg.noselect", "먼저 블록이나 가시를 선택하세요!"},
            {"msg.done", "오브젝트 {}개 생성됨."},
            {"msg.limit", "오브젝트 한도 도달 ({})."},
            {"msg.removed", "오브젝트 {}개 제거됨."},
            {"msg.nothing", "제거할 것이 없습니다."},
        };
        if (lang == "en") return en;
        if (lang == "es") return es;
        if (lang == "ko") return kHangulFontAvailable ? ko : en;
        return vi;
    }

    inline std::string current() {
        return geode::Mod::get()->getSettingValue<std::string>("language");
    }

    inline std::string tr(std::string const& key) {
        auto const& t = table(current());
        if (auto it = t.find(key); it != t.end()) return it->second;
        auto const& e = table("en");
        if (auto it = e.find(key); it != e.end()) return it->second;
        return key;
    }

    // tr voi 1 tham so thay cho "{}"
    template <class T>
    inline std::string trf(std::string const& key, T const& v) {
        return fmt::format(fmt::runtime(tr(key)), v);
    }
}
