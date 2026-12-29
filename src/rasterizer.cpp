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
		:filename(f), image(img), width(img.width()), height(img.height()),
		rotateAxis(0, 1, 0), zneardis(0.1f), zfardis(50), fovY(45), aspect(1), theta(0.0f), light(light),
		z_buffer(static_cast<size_t>(img.width()) * static_cast<size_t>(img.height()), -std::numeric_limits<float>::infinity())
	{
		eye_pos = myEigen::Vector3f(0, 0, 0);
		gaze_dir = myEigen::Vector3f(0, 0, -1);
		view_up = myEigen::Vector3f(0, 1, 0);
	}

	rasterizer::rasterizer(const std::string& f, int w, int h, int bpp, const PointLight& light)
		:filename(f), image(w, h, bpp), width(w), height(h),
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

	static Vertex clip_vert(const Vertex& _v1, const Vertex& _v2, int& code1, const int& code2,
		const int leftBound, const int rightBound, const int bottomBound, const int topBound, 
		const std::array<myEigen::Vector4f, 2>& clipSpacePos)
	{
		const int left = 1;
		const int right = 2;
		const int bottom = 4;
		const int top = 8;

		auto v1 = _v1;
		auto& v2 = _v2;
		if ((left & code1) != 0)
		{
			float lerpNumber = (leftBound - v1.vertex.x) / (v2.vertex.x - v1.vertex.x);
			v1 = perspectiveLerp(_v1, _v2, lerpNumber, clipSpacePos[0], clipSpacePos[1]);
			v1.vertex = lerp(_v1.vertex, _v2.vertex, lerpNumber);
			v1.vertex.x += 0.001f;
		}
		else if ((right & code1) != 0)
		{
			float lerpNumber = (v1.vertex.x - rightBound) / (v1.vertex.x - v2.vertex.x);
			v1 = perspectiveLerp(_v1, _v2, lerpNumber, clipSpacePos[0], clipSpacePos[1]);
			v1.vertex = lerp(_v1.vertex, _v2.vertex, lerpNumber);
			v1.vertex.x -= 0.001f;
		}
		else if ((bottom & code1) != 0)
		{
			float lerpNumber = (bottomBound - v1.vertex.y) / (v2.vertex.y - v1.vertex.y);
			v1 = perspectiveLerp(_v1, _v2, lerpNumber, clipSpacePos[0], clipSpacePos[1]);
			v1.vertex = lerp(_v1.vertex, _v2.vertex, lerpNumber);
			v1.vertex.y += 0.001f;
		}
		else if ((top & code1) != 0)
		{
			float lerpNumber = (v1.vertex.y - topBound) / (v1.vertex.y - v2.vertex.y);
			v1 = perspectiveLerp(_v1, _v2, lerpNumber, clipSpacePos[0], clipSpacePos[1]);
			v1.vertex = lerp(_v1.vertex, _v2.vertex, lerpNumber);
			v1.vertex.y -= 0.001f;
		}

		code1 = 0;
		if (v1.vertex.x < leftBound) code1 = (code1 | left);
		if (v1.vertex.x > rightBound) code1 = (code1 | right);
		if (v1.vertex.y < bottomBound) code1 = (code1 | bottom);
		if (v1.vertex.y > topBound) code1 = (code1 | top);

		return v1;
	}

	Line rasterizer::clip_line(const Line& line,
		const std::array<myEigen::Vector4f, 2>& clipSpacePos)
	{
		Vertex v[2];
		v[0] = line.v1, v[1] = line.v2;
		int code[2];
		code[0] = 0, code[1] = 0;
		const int left = 1;
		const int right = 2;
		const int bottom = 4;
		const int top = 8;

		auto vert1 = v[0];
		auto vert2 = v[1];

		for (size_t i = 0; i < 2; i++)
		{
			if (v[i].vertex.x < 0) code[i] = code[i] | 1;
			if (v[i].vertex.x > width) code[i] = code[i] | 2;
			if (v[i].vertex.y < 0) code[i] = code[i] | 4;
			if (v[i].vertex.y > height) code[i] = code[i] | 8;
		}

		while (code[0] != 0 || code[1] != 0)
		{
			if ((code[0] & code[1]) != 0) return Line();
			vert1 = clip_vert(vert1, vert2, code[0], code[1], 0, width, 0, height, { clipSpacePos[0], clipSpacePos[1] });
			vert2 = clip_vert(vert2, vert1, code[1], code[0], 0, width, 0, height, { clipSpacePos[1], clipSpacePos[0] });
		}
		return Line(vert1, vert2);
	}

	std::vector<Vertex> rasterizer::clip_Cohen_Sutherland(const Triangle& t,
		const std::array<myEigen::Vector4f, 3>& clipSpacePos)
	{
		auto v = t.vertex;

		std::array<Line, 3> line
		{
			Line(v[0], v[1]),
			Line(v[1], v[2]),
			Line(v[2], v[0])
		};

		line[0] = clip_line(line[0], { clipSpacePos[0], clipSpacePos[1] });
		line[1] = clip_line(line[1], { clipSpacePos[1], clipSpacePos[2] });
		line[2] = clip_line(line[2], { clipSpacePos[2], clipSpacePos[0] });

		int cnt = 0;
		for (auto& i : line) { if (i.empty()) cnt++; }

		if (cnt == 3) return {};
		if (cnt == 2)
		{
			return {};
		}
		else if (cnt == 1)
		{
			for (size_t i = 0; i < 3; i++)
			{
				if (line[i].empty())
				{
					if (i == 0) {
						line[i].v1 = line[2].v2;
						line[i].v2 = line[1].v1;
					}
					else if (i == 1)
					{
						line[i].v1 = line[0].v2;
						line[i].v2 = line[2].v1;
					}
					else if (i == 2)
					{
						line[i].v1 = line[1].v2;
						line[i].v2 = line[0].v1;
					}
				}
			}
		}


		std::vector<Vertex> newVert;
		newVert.reserve(6);

		if (fabs(line[2].v2.vertex.x - line[0].v1.vertex.x) < 0.0001f && fabs(line[2].v2.vertex.y - line[0].v1.vertex.y) < 0.0001f)
		{
			newVert.emplace_back(line[0].v1);
		}
		else
		{
			newVert.emplace_back(line[2].v2);
			newVert.emplace_back(line[0].v1);
		}
		if (fabs(line[0].v2.vertex.x - line[1].v1.vertex.x) < 0.0001f && fabs(line[0].v2.vertex.y - line[1].v1.vertex.y) < 0.0001f)
		{
			newVert.emplace_back(line[1].v1);
		}
		else
		{
			newVert.emplace_back(line[0].v2);
			newVert.emplace_back(line[1].v1);
		}
		if (fabs(line[1].v2.vertex.x - line[2].v1.vertex.x) < 0.0001f && fabs(line[1].v2.vertex.y - line[2].v1.vertex.y) < 0.0001f)
		{
			newVert.emplace_back(line[2].v1);
		}
		else
		{
			newVert.emplace_back(line[1].v2);
			newVert.emplace_back(line[2].v1);
		}

		return newVert;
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

	void rasterizer::rasterize_edge_walking(const Triangle& m, IShader& shader,
		const std::array<myEigen::Vector4f, 3>& clipSpacePos)
	{
		Triangle t = m;
		auto csp = clipSpacePos;
		if (t.vertex[0].vertex.y > t.vertex[1].vertex.y) {
			std::swap(t.vertex[0], t.vertex[1]);
			std::swap(csp[0], csp[1]);
		}
		if (t.vertex[0].vertex.y > t.vertex[2].vertex.y) {
			std::swap(t.vertex[0], t.vertex[2]);
			std::swap(csp[0], csp[2]);
		}
		if (t.vertex[1].vertex.y > t.vertex[2].vertex.y) {
			std::swap(t.vertex[1], t.vertex[2]);
			std::swap(csp[1], csp[2]);
		}
		float longEdge = t.vertex[2].vertex.y - t.vertex[0].vertex.y;
		if (longEdge == 0) { return; }

		Vertex pixel;

		//scan the bottom triangle
		float shortEdgeBottom = t.vertex[1].vertex.y - t.vertex[0].vertex.y;
		if (shortEdgeBottom != 0)
		{
			for (int y = std::ceil(t.vertex[0].vertex.y - 0.5f); y < std::ceil(t.vertex[1].vertex.y - 0.5f); y++)
			{
				if (y < 0 || y >= height) continue;

				float shortLerp = ((float)y + 0.5f - t.vertex[0].vertex.y) / shortEdgeBottom;
				float longLerp = ((float)y + 0.5f - t.vertex[0].vertex.y) / longEdge;
				
				auto interpClipW = [](float w0, float w1, float t) -> float {
					float invW = (1.0f - t) / w0 + t / w1;
					return (std::fabs(invW) > 1e-8f) ? (1.0f / invW) : w0;
				};
				Vertex shortVertex = perspectiveLerp(t.vertex[0], t.vertex[1], shortLerp, csp[0], csp[1]);
				Vertex longVertex = perspectiveLerp(t.vertex[0], t.vertex[2], longLerp, csp[0], csp[2]);
				shortVertex.vertex = lerp(t.vertex[0].vertex, t.vertex[1].vertex, shortLerp);
				longVertex.vertex = lerp(t.vertex[0].vertex, t.vertex[2].vertex, longLerp);
				myEigen::Vector4f shortClip(0, 0, 0, interpClipW(csp[0].w, csp[1].w, shortLerp));
				myEigen::Vector4f longClip(0, 0, 0, interpClipW(csp[0].w, csp[2].w, longLerp));

				if (shortVertex.vertex.x > longVertex.vertex.x)
				{
					std::swap(shortVertex, longVertex);
					std::swap(shortClip, longClip);
				}

				float spanWidth = longVertex.vertex.x - shortVertex.vertex.x;
				if (spanWidth == 0) continue;

				for (int i = std::ceil(shortVertex.vertex.x - 0.5f); i < std::ceil(longVertex.vertex.x - 0.5f); i++)
				{
					if (i < 0 || i >= width) continue;
					float lerpNumber = ((float)i + 0.5f - shortVertex.vertex.x) / spanWidth;
					pixel = perspectiveLerp(shortVertex, longVertex, lerpNumber, shortClip, longClip);
					pixel.vertex = lerp(shortVertex.vertex, longVertex.vertex, lerpNumber);

					pixel.vertexColor = shader.FragmentShader(pixel);

					if (pixel.vertex.z > z_buffer[get_index(i, y)])
					{
						image.set(i, y, pixel.vertexColor);
						z_buffer[get_index(i, y)] = pixel.vertex.z;
					}
				}
			}
		}

		//scan the top triangle
		float shortEdgeTop = t.vertex[2].vertex.y - t.vertex[1].vertex.y;
		if (shortEdgeTop != 0)
		{
			for (int y = std::ceil(t.vertex[1].vertex.y - 0.5f); y < std::ceil(t.vertex[2].vertex.y - 0.5f); y++)
			{
				if (y < 0 || y >= height) continue;

				float shortLerp = ((float)y + 0.5f - t.vertex[1].vertex.y) / shortEdgeTop;
				float longLerp = ((float)y + 0.5f - t.vertex[0].vertex.y) / longEdge;
				
				auto interpClipW = [](float w0, float w1, float t) -> float {
					float invW = (1.0f - t) / w0 + t / w1;
					return (std::fabs(invW) > 1e-8f) ? (1.0f / invW) : w0;
				};
				Vertex shortVertex = perspectiveLerp(t.vertex[1], t.vertex[2], shortLerp, csp[1], csp[2]);
				Vertex longVertex = perspectiveLerp(t.vertex[0], t.vertex[2], longLerp, csp[0], csp[2]);
				shortVertex.vertex = lerp(t.vertex[1].vertex, t.vertex[2].vertex, shortLerp);
				longVertex.vertex = lerp(t.vertex[0].vertex, t.vertex[2].vertex, longLerp);
				myEigen::Vector4f shortClip(0, 0, 0, interpClipW(csp[1].w, csp[2].w, shortLerp));
				myEigen::Vector4f longClip(0, 0, 0, interpClipW(csp[0].w, csp[2].w, longLerp));
				
				if (shortVertex.vertex.x > longVertex.vertex.x)
				{
					std::swap(shortVertex, longVertex);
					std::swap(shortClip, longClip);
				}

				float spanWidth = longVertex.vertex.x - shortVertex.vertex.x;
				if (spanWidth == 0) continue;

				for (int i = std::ceil(shortVertex.vertex.x - 0.5f); i < std::ceil(longVertex.vertex.x - 0.5f); i++)
				{
					if (i < 0 || i >= width) continue;
					float lerpNumber = ((float)i + 0.5f - shortVertex.vertex.x) / spanWidth;
					pixel = perspectiveLerp(shortVertex, longVertex, lerpNumber, shortClip, longClip);
					pixel.vertex = lerp(shortVertex.vertex, longVertex.vertex, lerpNumber);

					pixel.vertexColor = shader.FragmentShader(pixel);

					if (pixel.vertex.z > z_buffer[get_index(i, y)])
					{
						image.set(i, y, pixel.vertexColor);
						z_buffer[get_index(i, y)] = pixel.vertex.z;
					}
				}
			}
		}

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
