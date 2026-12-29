#include "objLoader.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

namespace rst
{
	namespace
	{
		void stripCR(std::string& line)
		{
			if (!line.empty() && line.back() == '\r')
				line.pop_back();
		}

		std::string trimWhitespace(const std::string& s)
		{
			size_t start = s.find_first_not_of(" \t");
			if (start == std::string::npos) return "";
			size_t end = s.find_last_not_of(" \t");
			return s.substr(start, end - start + 1);
		}

		bool resolveIndex(int raw, size_t count, int& outIdx)
		{
			if (raw > 0)
			{
				if (static_cast<size_t>(raw) > count) return false;
				outIdx = raw - 1;
				return true;
			}
			if (raw < 0)
			{
				long long idx = static_cast<long long>(count) + static_cast<long long>(raw);
				if (idx < 0 || static_cast<size_t>(idx) >= count) return false;
				outIdx = static_cast<int>(idx);
				return true;
			}
			return false;
		}

		struct FaceIndex
		{
			int v = -1;
			int vt = -1;
			int vn = -1;
			bool hasVt = false;
			bool hasVn = false;
		};

		bool parseFaceToken(const std::string& tok, size_t vCount, size_t vtCount, size_t vnCount, FaceIndex& out)
		{
			size_t s1 = tok.find('/');
			std::string vStr = (s1 == std::string::npos) ? tok : tok.substr(0, s1);
			if (vStr.empty()) return false;
			int rawV = 0;
			try { rawV = std::stoi(vStr); } catch (...) { return false; }
			if (!resolveIndex(rawV, vCount, out.v)) return false;

			if (s1 == std::string::npos) return true;

			size_t s2 = tok.find('/', s1 + 1);
			std::string vtStr = (s2 == std::string::npos) ? tok.substr(s1 + 1) : tok.substr(s1 + 1, s2 - s1 - 1);
			if (!vtStr.empty())
			{
				int rawVt = 0;
				try { rawVt = std::stoi(vtStr); } catch (...) { return false; }
				if (!resolveIndex(rawVt, vtCount, out.vt)) return false;
				out.hasVt = true;
			}

			if (s2 != std::string::npos)
			{
				std::string vnStr = tok.substr(s2 + 1);
				if (!vnStr.empty())
				{
					int rawVn = 0;
					try { rawVn = std::stoi(vnStr); } catch (...) { return false; }
					if (!resolveIndex(rawVn, vnCount, out.vn)) return false;
					out.hasVn = true;
				}
			}
			return true;
		}
	}

	Model::Model(const std::string& root, const std::string& filename)
	{
		std::ifstream obj;
		std::string mtlfilename;
		obj.open(root + filename, std::ifstream::in);
		if (obj.fail())
		{
			std::cerr << "Cannot open:" << filename << std::endl;
			return;
		}
		std::string objLine;
		while (std::getline(obj, objLine))
		{
			stripCR(objLine);
			std::istringstream s(objLine);
			std::string header;
			int cur_obj = static_cast<int>(objects.size()) - 1;
			int cur_mesh = -1;
			if (cur_obj >= 0) cur_mesh = static_cast<int>(objects[cur_obj].meshes.size()) - 1;

			if (objLine.compare(0, 7, "mtllib ") == 0)
			{
				mtlfilename = trimWhitespace(objLine.substr(7));
			}
			else if (objLine.compare(0, 2, "o ") == 0)
			{
				objects.emplace_back();
			}
			else if (objLine.compare(0, 2, "v ") == 0)
			{
				if (objects.empty())
				{
					objects.emplace_back();
				}
				float x = 0.0f, y = 0.0f, z = 0.0f;
				if (s >> header >> x >> y >> z)
					verts.emplace_back(x, y, z);
			}
			else if (objLine.compare(0, 3, "vt ") == 0)
			{
				float x = 0.0f, y = 0.0f;
				if (s >> header >> x >> y)
					texcoords.emplace_back(x, y);
			}
			else if (objLine.compare(0, 3, "vn ") == 0)
			{
				float x = 0.0f, y = 0.0f, z = 0.0f;
				if (s >> header >> x >> y >> z)
					normals.emplace_back(x, y, z);
			}
			else if (objLine.compare(0, 7, "usemtl ") == 0)
			{
				if (objects.empty())
				{
					objects.emplace_back();
					cur_obj = 0;
				}
				std::string materialName = trimWhitespace(objLine.substr(7));
				objects[cur_obj].meshes.emplace_back(mtlfilename, root, materialName);
			}
			else if (objLine.compare(0, 2, "f ") == 0)
			{
				if (objects.empty())
				{
					objects.emplace_back();
					cur_obj = 0;
				}
				if (objects[cur_obj].meshes.empty())
				{
					objects[cur_obj].meshes.emplace_back(mtlfilename, root, "");
					cur_mesh = 0;
				}
				s >> header;
				std::vector<FaceIndex> face;
				std::string tok;
				bool valid = true;
				while (s >> tok)
				{
					FaceIndex fi;
					if (!parseFaceToken(tok, verts.size(), texcoords.size(), normals.size(), fi))
					{
						valid = false;
						break;
					}
					face.push_back(fi);
				}
				if (!valid || face.size() < 3) continue;

				for (size_t i = 1; i + 1 < face.size(); i++)
				{
					const FaceIndex& f0 = face[0];
					const FaceIndex& f1 = face[i];
					const FaceIndex& f2 = face[i + 1];

					myEigen::Vector3f p0 = verts[f0.v];
					myEigen::Vector3f p1 = verts[f1.v];
					myEigen::Vector3f p2 = verts[f2.v];
					myEigen::Vector3f flatN = myEigen::crossProduct(p1 - p0, p2 - p0);
					flatN.Normalize();

					myEigen::Vector3f n0 = f0.hasVn ? normals[f0.vn] : flatN;
					myEigen::Vector3f n1 = f1.hasVn ? normals[f1.vn] : flatN;
					myEigen::Vector3f n2 = f2.hasVn ? normals[f2.vn] : flatN;

					myEigen::Vector2f uv0 = f0.hasVt ? texcoords[f0.vt] : myEigen::Vector2f(0.0f, 0.0f);
					myEigen::Vector2f uv1 = f1.hasVt ? texcoords[f1.vt] : myEigen::Vector2f(0.0f, 0.0f);
					myEigen::Vector2f uv2 = f2.hasVt ? texcoords[f2.vt] : myEigen::Vector2f(0.0f, 0.0f);

					objects[cur_obj].meshes[cur_mesh].primitives.emplace_back(
						Vertex(p0, TGAColor(255, 255, 255), n0, uv0),
						Vertex(p1, TGAColor(255, 255, 255), n1, uv1),
						Vertex(p2, TGAColor(255, 255, 255), n2, uv2));
				}
			}
		}
		obj.close();
	}
}
