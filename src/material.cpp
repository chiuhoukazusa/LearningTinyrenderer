#include "material.h"
#include <algorithm>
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

		std::vector<TGAImage> loadTextureMipmap(const std::string& root, const std::string& textureName)
		{
			if (textureName.empty()) return {};
			TGAImage map;
			if (!map.read_tga_file(root + textureName) || map.empty())
				return {};
			// TGAImage::read_tga_file normalizes files to top-left origin; flip once to bottom-left to match OBJ UV v=0 at bottom.
			map.flip_vertically();
			return generateMipmap(map);
		}

		std::string parseMapBumpFilename(std::istringstream& iss)
		{
			std::string tok;
			while (iss >> tok)
			{
				if (tok == "-bm" || tok == "-boost" || tok == "-clamp" ||
					tok == "-imfchan" || tok == "-blendu" || tok == "-blendv" || tok == "-texres")
				{
					std::string arg;
					iss >> arg;
				}
				else if (tok == "-mm")
				{
					std::string a, b;
					iss >> a >> b;
				}
				else if (tok == "-o" || tok == "-s" || tok == "-t")
				{
					std::string a, b, c;
					iss >> a >> b >> c;
				}
				else
				{
					std::string rest;
					std::getline(iss, rest);
					return trimWhitespace(tok + rest);
				}
			}
			return "";
		}
	}

	Material::Material(const std::string& filename, const std::string& root, const std::string& materialName)
	{
		name = materialName;
		if (filename.empty()) return;

		std::ifstream mtl;
		mtl.open(root + filename, std::ifstream::in);
		if (mtl.fail())
		{
			std::cerr << "Cannot open:" << filename << std::endl;
			return;
		}
		std::string mtlLine;
		std::vector<std::string> mtlDescribe;
		bool isWrite = false;
		while (std::getline(mtl, mtlLine))
		{
			stripCR(mtlLine);

			if (mtlLine.compare(0, 7, "newmtl ") == 0)
			{
				std::string foundName = trimWhitespace(mtlLine.substr(7));
				if (isWrite)
					break;
				if (foundName == materialName)
				{
					isWrite = true;
					continue;
				}
			}

			if (isWrite)
			{
				if (mtlLine.empty()) break;
				mtlDescribe.push_back(mtlLine);
			}
		}
		for (auto& s : mtlDescribe)
		{
			std::istringstream iss(s);
			std::string header;
			if (s.compare(0, 3, "Ns ") == 0)
			{
				iss >> header >> Ns;
			}
			else if (s.compare(0, 3, "Ke ") == 0)
			{
				iss >> header >> Ke.x >> Ke.y >> Ke.z;
			}
			else if (s.compare(0, 3, "Ka ") == 0)
			{
				iss >> header >> Ka.x >> Ka.y >> Ka.z;
			}
			else if (s.compare(0, 3, "Kd ") == 0)
			{
				iss >> header >> Kd.x >> Kd.y >> Kd.z;
			}
			else if (s.compare(0, 3, "Ks ") == 0)
			{
				iss >> header >> Ks.x >> Ks.y >> Ks.z;
			}
			else if (s.compare(0, 2, "d ") == 0)
			{
				iss >> header >> d;
			}
			else if (s.compare(0, 3, "Ni ") == 0)
			{
				iss >> header >> Ni;
			}
			else if (s.compare(0, 6, "illum ") == 0)
			{
				iss >> header >> illum;
			}
			else if (s.compare(0, 7, "map_Ke ") == 0)
			{
				std::string textureName = trimWhitespace(s.substr(7));
				map_Ke = loadTextureMipmap(root, textureName);
			}
			else if (s.compare(0, 7, "map_Ka ") == 0)
			{
				std::string textureName = trimWhitespace(s.substr(7));
				map_Ka = loadTextureMipmap(root, textureName);
			}
			else if (s.compare(0, 7, "map_Kd ") == 0)
			{
				std::string textureName = trimWhitespace(s.substr(7));
				map_Kd = loadTextureMipmap(root, textureName);
			}
			else if (s.compare(0, 7, "map_Ks ") == 0)
			{
				std::string textureName = trimWhitespace(s.substr(7));
				map_Ks = loadTextureMipmap(root, textureName);
			}
			else if (s.compare(0, 7, "map_Ns ") == 0)
			{
				std::string textureName = trimWhitespace(s.substr(7));
				map_Ns = loadTextureMipmap(root, textureName);
			}
			else if (s.compare(0, 6, "map_d ") == 0)
			{
				std::string textureName = trimWhitespace(s.substr(6));
				map_d = loadTextureMipmap(root, textureName);
			}
			else if (s.compare(0, 9, "map_Bump ") == 0)
			{
				iss >> header;
				std::string textureName = parseMapBumpFilename(iss);
				map_Bump = loadTextureMipmap(root, textureName);
			}
		}
	}

	int calculate_mipmaplevels(int mipmap_width, int mipmap_height)
	{
		int mipmap_levels = 1;
		int size = std::max(mipmap_width, mipmap_height);
		while (size > 1)
		{
			mipmap_levels++;
			size = std::max(1, size / 2);
		}
		return mipmap_levels;
	}

	std::vector<TGAImage> generateMipmap(const TGAImage& texture)
	{
		std::vector<TGAImage> mipmap;
		if (texture.empty() || texture.width() <= 0 || texture.height() <= 0)
			return mipmap;

		int bpp = texture.bytespp();
		if (bpp != TGAImage::GRAYSCALE && bpp != TGAImage::RGB && bpp != TGAImage::RGBA)
			bpp = TGAImage::RGB;

		int mipmap_levels = calculate_mipmaplevels(texture.width(), texture.height());
		mipmap.reserve(mipmap_levels);
		mipmap.push_back(texture);

		for (int level = 1; level < mipmap_levels; level++)
		{
			const TGAImage& prev = mipmap.back();
			int prev_w = prev.width();
			int prev_h = prev.height();
			int dst_w = std::max(1, prev_w / 2);
			int dst_h = std::max(1, prev_h / 2);

			TGAImage mipmap_level_data(dst_w, dst_h, bpp);
			for (int y = 0; y < dst_h; y++)
			{
				int y0 = std::min(y * 2, prev_h - 1);
				int y1 = std::min(y0 + 1, prev_h - 1);
				for (int x = 0; x < dst_w; x++)
				{
					int x0 = std::min(x * 2, prev_w - 1);
					int x1 = std::min(x0 + 1, prev_w - 1);

					TGAColor c00 = prev.get(x0, y0);
					TGAColor c10 = prev.get(x1, y0);
					TGAColor c01 = prev.get(x0, y1);
					TGAColor c11 = prev.get(x1, y1);

					TGAColor avg;
					avg.bytespp = static_cast<std::uint8_t>(bpp);
					for (int ch = 0; ch < bpp; ch++)
					{
						int sum = static_cast<int>(c00.bgra[ch]) + static_cast<int>(c10.bgra[ch]) +
								  static_cast<int>(c01.bgra[ch]) + static_cast<int>(c11.bgra[ch]);
						avg.bgra[ch] = static_cast<std::uint8_t>((sum + 2) / 4);
					}
					if (bpp < 4) avg.bgra[3] = 255;
					mipmap_level_data.set(x, y, avg);
				}
			}
			mipmap.push_back(std::move(mipmap_level_data));
		}
		return mipmap;
	}
}
