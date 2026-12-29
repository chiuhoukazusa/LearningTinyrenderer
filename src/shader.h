#pragma once
#pragma optimize ("", off)
#include <cmath>
#include <string>
#include "myEigen.hpp"
#include "tgaimage.h"
#include "material.h"
#include "geometry.h"

namespace rst 
{
	class Light
	{
	public:
		virtual ~Light() = default;
		virtual std::string getType() = 0;
	};

	class PointLight : public Light
	{
	public:
		myEigen::Vector3f position;
		float intensity;
	public:
		PointLight(const myEigen::Vector3f& position, const float intensity)
			:position(position), intensity(intensity){}
		std::string getType() { return std::string("PointLight"); }
	};

	class DirectionalLight : public Light
	{
	public:
		myEigen::Vector3f direction;
		float intensity;
	public:
		DirectionalLight(const myEigen::Vector3f& direction, const float intensity)
			:direction(direction), intensity(intensity) {}
		std::string getType() { return std::string("DirectionalLight"); }
	};

	inline TGAColor bilinearInterpolate(const TGAImage& texture, float u, float v)
	{
		if (texture.empty() || texture.width() <= 0 || texture.height() <= 0)
			return TGAColor(0, 0, 0, 255);
		if (!std::isfinite(u) || !std::isfinite(v))
			return TGAColor(0, 0, 0, 255);

		int tw = texture.width();
		int th = texture.height();
		float fw = static_cast<float>(tw);
		float fh = static_cast<float>(th);

		u = std::fmod(u, fw);
		if (u < 0.0f) u += fw;
		v = std::fmod(v, fh);
		if (v < 0.0f) v += fh;

		float uu = u - 0.5f;
		float vv = v - 0.5f;

		int fx = static_cast<int>(std::floor(uu));
		int fy = static_cast<int>(std::floor(vv));
		float tx = uu - static_cast<float>(fx);
		float ty = vv - static_cast<float>(fy);

		auto wrapIdx = [](int idx, int size) -> int {
			int m = idx % size;
			return m < 0 ? m + size : m;
		};
		int x0 = wrapIdx(fx, tw);
		int x1 = wrapIdx(fx + 1, tw);
		int y0 = wrapIdx(fy, th);
		int y1 = wrapIdx(fy + 1, th);

		TGAColor u_interpolated1 = ColorLerp(texture.get(x0, y0), texture.get(x1, y0), tx);
		TGAColor u_interpolated2 = ColorLerp(texture.get(x0, y1), texture.get(x1, y1), tx);

		return ColorLerp(u_interpolated1, u_interpolated2, ty);
	}

	class IShader {
	public:
		virtual void setmtl(Material& material) = 0;
		virtual void setddx(const float ddx) = 0;
		virtual void setddy(const float ddy) = 0;
		virtual void VertexShader(Triangle& primitive) = 0;
		virtual TGAColor FragmentShader(Vertex& vertex) = 0;
	};
}
#pragma optimize ("", on)