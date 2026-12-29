#include "tgaimage.h"
#include "rasterizer.hpp"
#include <iostream>
#include "myEigen.hpp"
#include "transform.h"
#include "geometry.h"
#include <array>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <limits>

namespace rst {
	rasterizer::rasterizer(const std::string& f, const TGAImage& img, const PointLight& light)
		:filename(f), width(img.width()), height(img.height()), image(img),
		rotateAxis(0, 1, 0), zneardis(0.1f), zfardis(50), fovY(45), aspect(1), theta(0.0f), light(light),
		z_buffer(static_cast<size_t>(img.width()) * static_cast<size_t>(img.height()), -std::numeric_limits<float>::infinity())
	{
		eye_pos = myEigen::Vector3f(0, 0, 0);
		gaze_dir = myEigen::Vector3f(0, 0, -1);
		view_up = myEigen::Vector3f(0, 1, 0);
	}

	rasterizer::rasterizer(const std::string& f, int w, int h, int bpp, const PointLight& light)
		:filename(f), width(w), height(h), image(w, h, bpp),
		rotateAxis(0, 1, 0), zneardis(0.1f), zfardis(50), fovY(45), aspect(1), theta(0.0f), light(light),
		z_buffer(static_cast<size_t>(w) * static_cast<size_t>(h), -std::numeric_limits<float>::infinity())
	{
		eye_pos = myEigen::Vector3f(0, 0, 0);
		gaze_dir = myEigen::Vector3f(0, 0, -1);
		view_up = myEigen::Vector3f(0, 1, 0);
	}

	void rasterizer::draw_line(const myEigen::Vector2i& v0, const myEigen::Vector2i& v1) {
		int x, y, dx, dy, dxa, dya, px, py, xb, yb, i;
		x = v0.x;
		y = v0.y;
		dx = v1.x - v0.x;
		dy = v1.y - v0.y;
		dxa = abs(dx);
		dya = abs(dy);
		px = 2 * dya - dxa;
		py = 2 * dxa - dya;
		image.set(x, y, white);
		if (dya < dxa) {
			if (dx > 0) {
				x = v0.x;
				y = v0.y;
				xb = v1.x;
			}
			else
			{
				x = v1.x;
				y = v1.y;
				xb = v0.x;
			}
			for (i = 0; x < xb; i++) {
				x++;
				if (px > 0) {
					if ((dx > 0 && dy > 0) || (dx < 0 && dy < 0)) {
						y++;
					}
					else
					{
						y--;
					}
					px += 2 * dya - 2 * dxa;
				}
				else
				{
					px += 2 * dya;
				}
				image.set(x, y, white);
			}
		}
		else
		{
			if (dy > 0) {
				x = v0.x;
				y = v0.y;
				yb = v1.y;
			}
			else
			{
				x = v1.x;
				y = v1.y;
				yb = v0.y;
			}
			for (i = 0; y < yb; i++) {
				y++;
				if (py > 0) {
					if ((dx > 0 && dy > 0) || (dx < 0 && dy < 0)) {
						x++;
					}
					else
					{
						x--;
					}
					py += 2 * dxa - 2 * dya;
				}
				else
				{
					py += 2 * dxa;
				}
				image.set(x, y, white);
			}
		}
	}

	bool rasterizer::output() {
		std::filesystem::path outPath(filename + ".tga");
		if (outPath.has_parent_path()) {
			std::error_code ec;
			std::filesystem::create_directories(outPath.parent_path(), ec);
			if (ec) {
				std::cerr << "Failed to create output directory: " << outPath.parent_path() << " (" << ec.message() << ")" << std::endl;
				return false;
			}
		}
		return image.write_tga_file(outPath.string());
	}

	void rasterizer::SetCamera(const myEigen::Vector3f& eye_pos)
	{
		this->eye_pos = eye_pos;
	}
	void rasterizer::SetGaze(const myEigen::Vector3f& gaze_dir)
	{
		this->gaze_dir = gaze_dir;
	}
	void rasterizer::SetViewUp(const myEigen::Vector3f& view_up)
	{
		this->view_up = view_up;
	}
	void rasterizer::SetTheta(float theta)
	{
		this->theta = theta;
	}
	void rasterizer::SetRotateAxis(const myEigen::Vector3f& rotateAxis)
	{
		this->rotateAxis = rotateAxis;
	}
	void rasterizer::TurnOnBackCulling()
	{
		this->backCulling = true;
	}
	void rasterizer::TurnOffBackCulling()
	{
		this->backCulling = false;
	}
	void rasterizer::SetVertexOrder(const TriangleVertexOrder& t)
	{
		this->vertexOrder = t;
	}
	TriangleVertexOrder rasterizer::GetVertexOrder()
	{
		auto v = this->vertexOrder;
		return v;
	}
	int rasterizer::get_index(int x, int y)
	{
		return y * width + x;
	}

	static std::vector<Vertex> clipPolygonAgainstPlane(
		const std::vector<Vertex>& input,
		const std::function<float(const Vertex&)>& planeDist)
	{
		if (input.empty()) return {};
		std::vector<Vertex> output;
		output.reserve(input.size() + 1);
		for (size_t i = 0; i < input.size(); i++)
		{
			const Vertex& prev = input[(i + input.size() - 1) % input.size()];
			const Vertex& curr = input[i];
			float dPrev = planeDist(prev);
			float dCurr = planeDist(curr);
			bool prevIn = dPrev >= 0.0f;
			bool currIn = dCurr >= 0.0f;
			if (currIn)
			{
				if (!prevIn)
				{
					float denom = dPrev - dCurr;
					float t = (std::fabs(denom) > 1e-8f) ? (dPrev / denom) : 0.0f;
					output.push_back(lerp(prev, curr, t));
				}
				output.push_back(curr);
			}
			else if (prevIn)
			{
				float denom = dPrev - dCurr;
				float t = (std::fabs(denom) > 1e-8f) ? (dPrev / denom) : 0.0f;
				output.push_back(lerp(prev, curr, t));
			}
		}
		return output;
	}

	static std::vector<Vertex> clipHomogeneous(const Triangle& tri, float zneardis)
	{
		std::vector<Vertex> poly{ tri.vertex[0], tri.vertex[1], tri.vertex[2] };
		// Perspective() yields clip.w = z_cam < 0 for points in front of the camera.
		poly = clipPolygonAgainstPlane(poly, [zneardis](const Vertex& v) { return -v.vertex.w - zneardis; });
		poly = clipPolygonAgainstPlane(poly, [](const Vertex& v) { return -v.vertex.x - v.vertex.w; });
		poly = clipPolygonAgainstPlane(poly, [](const Vertex& v) { return  v.vertex.x - v.vertex.w; });
		poly = clipPolygonAgainstPlane(poly, [](const Vertex& v) { return -v.vertex.y - v.vertex.w; });
		poly = clipPolygonAgainstPlane(poly, [](const Vertex& v) { return  v.vertex.y - v.vertex.w; });
		poly = clipPolygonAgainstPlane(poly, [](const Vertex& v) { return -v.vertex.z - v.vertex.w; });
		poly = clipPolygonAgainstPlane(poly, [](const Vertex& v) { return  v.vertex.z - v.vertex.w; });
		return poly;
	}

	void rasterizer::draw(std::vector<std::shared_ptr<rst::Mesh>>& MeshList, IShader& shader)
	{
		Transform viewport = Viewport(width, height);

		for (const auto& m : MeshList)
		{
			shader.setmtl((*m).material);

			for (const auto& t : (*m).primitives)
			{
				Triangle NewTriangle = t;

				shader.VertexShader(NewTriangle);

				// Homogeneous Sutherland-Hodgman clipping against near w and 6 frustum planes
				std::vector<Vertex> clipped = clipHomogeneous(NewTriangle, zneardis);
				if (clipped.size() < 3) continue;

				std::vector<myEigen::Vector4f> clippedClipPos;
				clippedClipPos.reserve(clipped.size());
				for (auto& v : clipped)
				{
					clippedClipPos.push_back(v.vertex);
					v.vertex /= v.vertex.w;
					v.vertex = viewport(v.vertex);
				}

				shader.setddx(-1);
				shader.setddy(-1);

				for (size_t i = 0; i < clipped.size() - 2; i++)
				{
					if (backCulling)
					{
						const auto& p0 = clipped[0].vertex;
						const auto& p1 = clipped[1 + i].vertex;
						const auto& p2 = clipped[2 + i].vertex;
						float signedArea = (p1.x - p0.x) * (p2.y - p0.y) - (p1.y - p0.y) * (p2.x - p0.x);
						bool isCCW = signedArea >= 0.0f;
						if ((vertexOrder == TriangleVertexOrder::counterclockwise && !isCCW) ||
							(vertexOrder == TriangleVertexOrder::clockwise && isCCW))
						{
							continue;
						}
					}
					std::array<myEigen::Vector4f, 3> triClipPos{
						clippedClipPos[0],
						clippedClipPos[1 + i],
						clippedClipPos[2 + i]
					};
					rasterize_edge_equation(Triangle(clipped[0], clipped[1 + i], clipped[2 + i]), shader, triClipPos);
				}
			}
		}
	}

	void rasterizer::rasterize_wireframe(const Triangle& m)
	{
		myEigen::Vector2i a(std::floor(m.vertex[0].vertex.x + 0.5), std::floor(m.vertex[0].vertex.y + 0.5));
		myEigen::Vector2i b(std::floor(m.vertex[1].vertex.x + 0.5), std::floor(m.vertex[1].vertex.y + 0.5));
		myEigen::Vector2i c(std::floor(m.vertex[2].vertex.x + 0.5), std::floor(m.vertex[2].vertex.y + 0.5));

		draw_line(a, b);
		draw_line(b, c);
		draw_line(c, a);
	}

	static inline bool edgePassTopLeft(const float side, const myEigen::Vector4f& v1, const myEigen::Vector4f& v2, bool ccw)
	{
		float dx = v2.x - v1.x;
		float dy = v2.y - v1.y;
		float manhattan = std::fabs(dx) + std::fabs(dy);
		float eps = 1e-6f * std::max(1.0f, manhattan);
		if (ccw)
		{
			// Fast path avoids checking edge orientation when clearly inside/outside.
			if (side < -eps) return true;
			if (side > eps) return false;
			bool isTopLeft = (v1.y > v2.y) || (v1.y == v2.y && v1.x > v2.x);
			return isTopLeft;
		}
		else
		{
			if (side > eps) return true;
			if (side < -eps) return false;
			bool isTopLeft = (v1.y < v2.y) || (v1.y == v2.y && v1.x < v2.x);
			return isTopLeft;
		}
	}

	bool rasterizer::insideTriangle(const Triangle& m, const float x, const float y)
	{
		myEigen::Vector4f v1 = m.vertex[0].vertex;
		myEigen::Vector4f v2 = m.vertex[1].vertex;
		myEigen::Vector4f v3 = m.vertex[2].vertex;

		float signedArea = (v2.x - v1.x) * (v3.y - v1.y) - (v2.y - v1.y) * (v3.x - v1.x);
		if (std::fabs(signedArea) < 1e-8f) return false;
		bool triCCW = signedArea > 0.0f;

		float side1 = (v2.y - v1.y) * x + (v1.x - v2.x) * y + v2.x * v1.y - v1.x * v2.y;
		float side2 = (v3.y - v2.y) * x + (v2.x - v3.x) * y + v3.x * v2.y - v2.x * v3.y;
		float side3 = (v1.y - v3.y) * x + (v3.x - v1.x) * y + v1.x * v3.y - v3.x * v1.y;

		return edgePassTopLeft(side1, v1, v2, triCCW) &&
			   edgePassTopLeft(side2, v2, v3, triCCW) &&
			   edgePassTopLeft(side3, v3, v1, triCCW);
	}

	void rasterizer::rasterize_edge_equation(const Triangle& m, IShader& shader, const std::array<myEigen::Vector4f, 3>& clipSpacePos)
	{
		int boundingTop = std::min(height, static_cast<int>(std::ceil(std::max({ m.vertex[0].vertex.y, m.vertex[1].vertex.y, m.vertex[2].vertex.y }))));
		int boundingBottom = std::max(0, static_cast<int>(std::floor(std::min({ m.vertex[0].vertex.y, m.vertex[1].vertex.y, m.vertex[2].vertex.y }))));
		int boundingRight = std::min(width, static_cast<int>(std::ceil(std::max({ m.vertex[0].vertex.x, m.vertex[1].vertex.x, m.vertex[2].vertex.x }))));
		int boundingLeft = std::max(0, static_cast<int>(std::floor(std::min({ m.vertex[0].vertex.x, m.vertex[1].vertex.x, m.vertex[2].vertex.x }))));

		for (int y = boundingBottom; y < boundingTop; y += 2)
		{
			for (int x = boundingLeft; x < boundingRight; x += 2) 
			{
				Vertex pixel[2][2];
				for (int a : {x, x + 1})
				{
					for (int b : {y, y + 1})
					{
						if (a < 0 || a >= width || b < 0 || b >= height) continue;
						if (insideTriangle(m, (float)a + 0.5, (float)b + 0.5))
						{
							pixel[a - x][b - y] =
								barycentricPerspectiveLerp(m, myEigen::Vector2f(a + 0.5, b + 0.5), clipSpacePos);
						}
					}
				}

				float ddx = -1;
				float ddy = -1;

				for (int i : {0, 1})
				{
					// pixel[dx][dy]: varying index 0 is ddx (x-direction), varying index 1 is ddy (y-direction).
					if (!pixel[0][i].empty() && !pixel[1][i].empty())
					{
						ddx = std::max((pixel[1][i].texcoord - pixel[0][i].texcoord).Length(), ddx);
					}
					if (!pixel[i][0].empty() && !pixel[i][1].empty())
					{
						ddy = std::max((pixel[i][1].texcoord - pixel[i][0].texcoord).Length(), ddy);
					}
				}

				shader.setddx(ddx);
				shader.setddy(ddy);

				for (int a : {0, 1})
				{
					for (int b : {0, 1})
					{
						int px = x + a;
						int py = y + b;
						if (px < 0 || px >= width || py < 0 || py >= height) continue;
						if (pixel[a][b].empty()) continue;
						int zIdx = get_index(px, py);
						if (!(pixel[a][b].vertex.z > z_buffer[zIdx])) continue;
						pixel[a][b].vertexColor = shader.FragmentShader(pixel[a][b]);
						image.set(px, py, pixel[a][b].vertexColor);
						z_buffer[zIdx] = pixel[a][b].vertex.z;
					}
				}
			}
		}
	}


}
