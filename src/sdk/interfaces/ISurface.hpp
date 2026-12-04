#pragma once

#include "../../context.hpp"

#include "../../util/mem.hpp"

#include "../cvector.hpp"

enum EFontDrawType {

    // Use the "additive" value from the scheme file
    FONT_DRAW_DEFAULT = 0,

    // Overrides
    FONT_DRAW_NONADDITIVE,
    FONT_DRAW_ADDITIVE,

    FONT_DRAW_TYPE_COUNT = 2,

};

enum EFontFlags {

    FONTFLAG_NONE,
    FONTFLAG_ITALIC = 0x001,
    FONTFLAG_UNDERLINE = 0x002,
    FONTFLAG_STRIKEOUT = 0x004,
    FONTFLAG_SYMBOL = 0x008,
    FONTFLAG_ANTIALIAS = 0x010,
    FONTFLAG_GAUSSIANBLUR = 0x020,
    FONTFLAG_ROTARY = 0x040,
    FONTFLAG_DROPSHADOW = 0x080,
    FONTFLAG_ADDITIVE = 0x100,
    FONTFLAG_OUTLINE = 0x200,
    FONTFLAG_CUSTOM = 0x400,  // custom generated font -
                              // never fall back to asian compatibility mode
};

struct Vertex {
    Vertex() {
    }
    Vertex(const CVector2D& pos, const CVector2D& coord = CVector2D(0, 0)) {
        m_Position = pos;
        m_TexCoord = coord;
    }
    void Init(const CVector2D& pos, const CVector2D& coord = CVector2D(0, 0)) {
        m_Position = pos;
        m_TexCoord = coord;
    }

    CVector2D m_Position;
    CVector2D m_TexCoord;
};

class ISurface {
public:
    inline void UnlockCursor() {
        return mem::callVFunc<void>(this, 58);
    }
};