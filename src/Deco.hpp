#pragma once
#include <Geode/Geode.hpp>
#include <algorithm>
#include <vector>
#include <string>

using namespace geode::prelude;

namespace magical::deco {

    struct StyleDef { char const* id; ccColor3B color; };

    inline const std::vector<StyleDef> kStyles = {
        {"modern", {200,200,210}}, {"tech", {0,200,255}},   {"hell", {220,30,20}},
        {"cyberglow", {255,0,200}},{"cyber", {0,255,160}},  {"void", {90,0,160}},
        {"abyssal", {0,60,120}},   {"glow", {255,240,120}}, {"circuit", {0,220,90}},
        {"moonlit", {150,170,255}},{"skyline", {255,140,60}},{"fortress", {130,120,110}},
        {"frost", {150,230,255}},  {"voltage", {255,230,0}},{"candy", {255,120,190}},
        {"neon", {57,255,20}},     {"nightmare", {120,0,40}},{"reactor", {140,255,0}},
        {"gilded", {230,180,40}},  {"stone", {120,120,120}},{"solar", {255,170,0}},
        {"inferno", {255,80,0}},   {"thorn", {60,140,50}},
    };

    // Kenh mau dung rieng cho deco (hy vong chua dung trong level)
    constexpr int kMain = 901, kDark = 902, kBG = 903;

    inline std::vector<Ref<GameObject>> g_lastPass;

    inline ccColor3B scaleColor(ccColor3B c, float k) {
        return {(GLubyte)std::min(255.f, c.r * k), (GLubyte)std::min(255.f, c.g * k), (GLubyte)std::min(255.f, c.b * k)};
    }

    // Dat mau cho mot kenh mau cua level.
    // Dung requires: neu ten API khac o ban Geode cua ban, dong do tu bo qua thay vi bao loi.
    template <class L>
    inline void setChannel(L* lel, int ch, ccColor3B c) {
        if constexpr (requires { lel->m_effectManager->getColorAction(ch); }) {
            auto fx = lel->m_effectManager;
            if (!fx) return;
            auto act = fx->getColorAction(ch);
            if (!act) return;
            if constexpr (requires { act->m_color = c; }) act->m_color = c;
            if constexpr (requires { act->m_fromColor = c; }) act->m_fromColor = c;
            if constexpr (requires { act->m_toColor = c; }) act->m_toColor = c;
        }
    }

    // Thiet lap thuoc tinh cho object deco (bo qua thuoc tinh khong ton tai).
    template <class O>
    inline void tweak(O* o, int ch, int z) {
        if constexpr (requires { o->m_baseColor->m_colorID = ch; }) {
            if (o->m_baseColor) o->m_baseColor->m_colorID = ch;
        }
        if constexpr (requires { o->m_isNoTouch = true; }) o->m_isNoTouch = true;   // khong va cham
        if constexpr (requires { o->m_zOrder = z; }) o->m_zOrder = z;
    }

    template <class O>
    inline void setObjScale(O* o, float sx, float sy) {
        if constexpr (requires { o->updateCustomScaleX(sx); o->updateCustomScaleY(sy); }) {
            o->updateCustomScaleX(sx);
            o->updateCustomScaleY(sy);
        } else {
            o->setScaleX(sx);
            o->setScaleY(sy);
        }
    }

    struct Params {
        std::string style, pattern, bg;
        bool use3d = true, custom = false;
        ccColor3B customColor{246, 136, 8};
        int maxObjects = 3000;
    };

    inline int styleIndex(std::string const& id) {
        for (size_t i = 0; i < kStyles.size(); ++i) if (id == kStyles[i].id) return (int)i;
        return 0;
    }

    // Tra ve so doi tuong da tao. hitLimit = true neu bi chan boi gioi han.
    inline int apply(LevelEditorLayer* lel, CCArray* sel, Params const& P, bool& hitLimit) {
        hitLimit = false;
        g_lastPass.clear();
        if (!lel || !sel || sel->count() == 0) return 0;

        int si = styleIndex(P.style);
        ccColor3B base = P.custom ? P.customColor : kStyles[si].color;
        setChannel(lel, kMain, base);
        setChannel(lel, kDark, scaleColor(base, 0.45f));
        setChannel(lel, kBG, scaleColor(base, 0.2f));

        int count = 0;
        auto put = [&](CCPoint p, float sx, float sy, int ch, int z) -> bool {
            if (count >= P.maxObjects) { hitLimit = true; return false; }
            auto o = lel->createObject(1, p, false);
            if (!o) return false;
            setObjScale(o, sx, sy);
            tweak(o, ch, z);
            g_lastPass.push_back(Ref<GameObject>(o));
            ++count;
            return true;
        };

        std::string pat = P.pattern;
        if (pat == "auto") {
            static const char* opts[] = {"focal", "corners", "stripes", "grid", "clean"};
            pat = opts[si % 5];
        }

        float minX = 1e9f, minY = 1e9f, maxX = -1e9f, maxY = -1e9f;

        for (auto o : CCArrayExt<GameObject*>(sel)) {
            if (!o) continue;
            bool solid = o->m_objectType == GameObjectType::Solid;
            bool hazard = o->m_objectType == GameObjectType::Hazard;
            if (!solid && !hazard) continue;

            CCPoint p = o->getPosition();
            float k = std::max(0.1f, o->getScaleX());
            float u = 30.f * k;   // kich thuoc 1 o
            minX = std::min(minX, p.x - u / 2); maxX = std::max(maxX, p.x + u / 2);
            minY = std::min(minY, p.y - u / 2); maxY = std::max(maxY, p.y + u / 2);

            if (P.use3d && solid) if (!put(p + CCPoint{-0.14f * u, -0.14f * u}, k, k, kDark, -3)) break;

            if (hazard) { if (!put(p, 0.2f * k, 0.2f * k, kMain, 2)) break; continue; }

            if (!put(p, 0.7f * k, 0.7f * k, kDark, 1)) break;

            bool ok = true;
            if (pat == "focal") ok = put(p, 0.3f * k, 0.3f * k, kMain, 2);
            else if (pat == "corners") {
                for (int sx : {-1, 1}) for (int sy : {-1, 1})
                    ok = ok && put(p + CCPoint{sx * 0.28f * u, sy * 0.28f * u}, 0.18f * k, 0.18f * k, kMain, 2);
            } else if (pat == "stripes") {
                for (int i = -1; i <= 1; ++i)
                    ok = ok && put(p + CCPoint{0, i * 0.18f * u}, 0.6f * k, 0.08f * k, kMain, 2);
            } else if (pat == "grid") {
                for (int ix = -1; ix <= 1; ++ix) for (int iy = -1; iy <= 1; ++iy)
                    ok = ok && put(p + CCPoint{ix * 0.22f * u, iy * 0.22f * u}, 0.1f * k, 0.1f * k, kMain, 2);
            }
            if (!ok) break;
        }

        // Nen (BG) quanh vung chon
        if (P.bg != "none" && minX < maxX && !hitLimit) {
            float w = maxX - minX, h = maxY - minY;
            CCPoint c{(minX + maxX) / 2, (minY + maxY) / 2};
            auto rect = [&](float margin, int ch, int z) {
                return put(c, (w + 2 * margin) / 30.f, (h + 2 * margin) / 30.f, ch, z);
            };
            if (P.bg == "style") rect(60, kBG, -10);
            else if (P.bg == "minimal") rect(120, kBG, -10);
            else if (P.bg == "layered") { rect(90, kBG, -12); rect(45, kDark, -11); }
            else if (P.bg == "grid") {
                if (rect(60, kBG, -12)) {
                    for (float x = minX - 60; x <= maxX + 60; x += 60)
                        if (!put({x, c.y}, 0.05f, (h + 120) / 30.f, kDark, -11)) break;
                    for (float y = minY - 60; y <= maxY + 60; y += 60)
                        if (!put({c.x, y}, (w + 120) / 30.f, 0.05f, kDark, -11)) break;
                }
            } else if (P.bg == "patterned") {
                if (rect(60, kBG, -12)) {
                    float m = 60;
                    put({c.x, maxY + m - 4}, (w + 2 * m) / 30.f, 0.15f, kMain, -11);
                    put({c.x, minY - m + 4}, (w + 2 * m) / 30.f, 0.15f, kMain, -11);
                    put({minX - m + 4, c.y}, 0.15f, (h + 2 * m) / 30.f, kMain, -11);
                    put({maxX + m - 4, c.y}, 0.15f, (h + 2 * m) / 30.f, kMain, -11);
                }
            }
        }
        return count;
    }

    // Xoa luot deco gan nhat
    inline int removeLast(LevelEditorLayer* lel) {
        int n = 0;
        if (!lel) return 0;
        for (auto& o : g_lastPass) {
            if (o && o->getParent()) { lel->removeObject(o, true); ++n; }
        }
        g_lastPass.clear();
        return n;
    }
}
