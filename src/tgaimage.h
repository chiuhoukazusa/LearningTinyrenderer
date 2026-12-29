#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

#pragma pack(push,1)
struct TGAHeader {
    std::uint8_t  idlength{};
    std::uint8_t  colormaptype{};
    std::uint8_t  datatypecode{};
    std::uint16_t colormaporigin{};
    std::uint16_t colormaplength{};
    std::uint8_t  colormapdepth{};
    std::uint16_t x_origin{};
    std::uint16_t y_origin{};
    std::uint16_t width{};
    std::uint16_t height{};
    std::uint8_t  bitsperpixel{};
    std::uint8_t  imagedescriptor{};
};
#pragma pack(pop)

struct TGAColor {
    std::uint8_t bgra[4] = { 0,0,0,0 };
    std::uint8_t bytespp = { 0 };

    TGAColor() = default;
    TGAColor(const std::uint8_t R, const std::uint8_t G, const std::uint8_t B, const std::uint8_t A = 255) : bgra{ B,G,R,A }, bytespp(4) { }
    TGAColor(const std::uint8_t* p, const std::uint8_t bpp) : bytespp(bpp) {
        for (int i = bpp; i--; bgra[i] = p[i]);
    }
    std::uint8_t& operator[](const int i) { return bgra[i]; }

    static inline std::uint8_t clampByte(float v) {
        if (!(v > 0.0f)) return 0; // catches negative and NaN
        if (v >= 255.0f) return 255;
        return static_cast<std::uint8_t>(v + 0.5f);
    }
    inline TGAColor operator+(const TGAColor& color) const {
        return TGAColor(
            clampByte(static_cast<float>(bgra[2]) + static_cast<float>(color.bgra[2])),
            clampByte(static_cast<float>(bgra[1]) + static_cast<float>(color.bgra[1])),
            clampByte(static_cast<float>(bgra[0]) + static_cast<float>(color.bgra[0])),
            clampByte(static_cast<float>(bgra[3]) + static_cast<float>(color.bgra[3])));
    }
    inline TGAColor operator*(const TGAColor& color) const {
        constexpr float inv255 = 1.0f / 255.0f;
        return TGAColor(
            clampByte(static_cast<float>(bgra[2]) * static_cast<float>(color.bgra[2]) * inv255),
            clampByte(static_cast<float>(bgra[1]) * static_cast<float>(color.bgra[1]) * inv255),
            clampByte(static_cast<float>(bgra[0]) * static_cast<float>(color.bgra[0]) * inv255),
            clampByte(static_cast<float>(bgra[3]) * static_cast<float>(color.bgra[3]) * inv255));
    }
    inline TGAColor operator*(const float t) const {
        return TGAColor(
            clampByte(static_cast<float>(bgra[2]) * t),
            clampByte(static_cast<float>(bgra[1]) * t),
            clampByte(static_cast<float>(bgra[0]) * t),
            clampByte(static_cast<float>(bgra[3]) * t));
    }
};

inline TGAColor ColorLerp(const TGAColor& color1, const TGAColor& color2, float t) {
    float s = 1.0f - t;
    return TGAColor(
        TGAColor::clampByte(static_cast<float>(color1.bgra[2]) * s + static_cast<float>(color2.bgra[2]) * t),
        TGAColor::clampByte(static_cast<float>(color1.bgra[1]) * s + static_cast<float>(color2.bgra[1]) * t),
        TGAColor::clampByte(static_cast<float>(color1.bgra[0]) * s + static_cast<float>(color2.bgra[0]) * t),
        TGAColor::clampByte(static_cast<float>(color1.bgra[3]) * s + static_cast<float>(color2.bgra[3]) * t));
}

struct TGAImage {
    enum Format { GRAYSCALE = 1, RGB = 3, RGBA = 4 };

    TGAImage() = default;
    TGAImage(const int w, const int h, const int bpp);
    bool  read_tga_file(const std::string filename);
    bool write_tga_file(const std::string filename, const bool vflip = true, const bool rle = true) const;
    void flip_horizontally();
    void flip_vertically();
    TGAColor get(const int x, const int y) const;
    void set(const int x, const int y, const TGAColor& c);
    int width()  const;
    int height() const;
    int bytespp() const { return bpp; }
    bool empty() const;
private:
    bool   load_rle_data(std::ifstream& in);
    bool unload_rle_data(std::ofstream& out) const;

    int w = 0;
    int h = 0;
    int bpp = 0;
    std::vector<std::uint8_t> data = {};
};

