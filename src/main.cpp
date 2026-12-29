#include "tgaimage.h"
#include "rasterizer.hpp"
#include "myEigen.hpp"
#include "geometry.h"
#include "objLoader.h"
#include "shader.h"
#include "transform.h"
#include <algorithm>
#include <cassert>
#include <chrono>
#include <filesystem>
#include <memory>
#include <random>
#include <string>
using std::cout;
using std::cin;
using std::endl;

//auto eye_pos   = myEigen::Vector3f(0, 0, 2.5);
auto eye_pos = myEigen::Vector3f(0, 0.8, 2.5);
auto gaze_dir  = myEigen::Vector3f(0, 0, -1);
auto view_up   = myEigen::Vector3f(0, 1, 0);
float theta    = 0;
int width      = 700;
int height     = 700;

float zneardis = 0.1f;
float zfardis  = 50;
float fovY     = 45;
float aspect   = 1;

rst::PointLight light = rst::PointLight(myEigen::Vector3f(20, 20, 20), 1400.0);

//loadShader
namespace rst
{
    class Shader : public IShader
    {
    public:
        float theta_uniform;
        std::vector<PointLight> lights;

    private:
        Material* material;
        Vertex vertex;
        float ddx = 1;
        float ddy = 1;
        Triangle tri_cameraspace;

        Transform modeling;
        Transform viewing;
        Transform projection;
        Transform mvn;
        bool cameraReady = false;
        bool frameTransformsReady = false;
        float cachedTheta = 0.0f;

    public:
        void updateCameraTransforms()
        {
            viewing = Camera(eye_pos, gaze_dir, view_up);
            projection = Perspective(zneardis, zfardis, fovY, aspect);
            cameraReady = true;
            frameTransformsReady = false;
        }

        void updateFrameTransforms()
        {
            if (!cameraReady) updateCameraTransforms();
            auto rotateAxis = myEigen::Vector3f(0, 1, 0);
            modeling = Modeling(myEigen::Vector3f(0),
                                myEigen::Vector3f(1),
                                rotateAxis, theta_uniform);
            mvn = viewing * modeling;
            mvn.toNormal();
            cachedTheta = theta_uniform;
            frameTransformsReady = true;
        }

    private:

		myEigen::Vector3f sample(const myEigen::Vector2f texcoord, const std::vector<TGAImage>& texture)
		{
			if (!texture.empty())
			{
				float mipmap_level = 0;
				if (ddx != -1.0f || ddy != -1.0f)
				{
                    float max_level = static_cast<float>(texture.size() - 1);
                    float d = std::max(ddx * texture[0].width(), ddy * texture[0].height());
                    mipmap_level = (d > 0.0f) ? std::log2(d) : 0.0f;
                    if (mipmap_level < 0)
                    {
                        mipmap_level = 0;
                        TGAColor var = bilinearInterpolate(texture[mipmap_level],
                            texcoord.x * texture[mipmap_level].width(),
                            texcoord.y * texture[mipmap_level].height());
                        return myEigen::Vector3f(var.bgra[2] / 255.0, var.bgra[1] / 255.0, var.bgra[0] / 255.0);
                    }
                    if (mipmap_level > max_level)
                    {
                        mipmap_level = max_level;
                        TGAColor var = bilinearInterpolate(texture[mipmap_level],
                            texcoord.x * texture[mipmap_level].width(),
                            texcoord.y * texture[mipmap_level].height());
                        return myEigen::Vector3f(var.bgra[2] / 255.0, var.bgra[1] / 255.0, var.bgra[0] / 255.0);
                    }                  
				}

                int f_mipmap_level = floor(mipmap_level);
                int c_mipmap_level = ceil(mipmap_level);

                assert(f_mipmap_level >= 0);

				TGAColor f_var = bilinearInterpolate(texture[f_mipmap_level],
					texcoord.x * texture[f_mipmap_level].width(),
					texcoord.y * texture[f_mipmap_level].height());
                TGAColor c_var = bilinearInterpolate(texture[c_mipmap_level],
                    texcoord.x * texture[c_mipmap_level].width(),
                    texcoord.y * texture[c_mipmap_level].height());
                TGAColor var = ColorLerp(f_var, c_var, mipmap_level - f_mipmap_level);
				return myEigen::Vector3f(var.bgra[2] / 255.0, var.bgra[1] / 255.0, var.bgra[0] / 255.0);
			}
			else { return myEigen::Vector3f(-200, -200, -200); }
		}

        void calculate_Texture(const Material* material, const myEigen::Vector2f texcoord,
			myEigen::Vector3f& Ka, myEigen::Vector3f& Kd,
			myEigen::Vector3f& Ks, myEigen::Vector3f& Ke)
		{
			//Ke
			Ke = sample(texcoord, material->map_Ke);
			if (Ke.x == -200 && Ke.y == -200 && Ke.z == -200)
				Ke = material->Ke;

			//Kd
            Kd = sample(texcoord, material->map_Kd);
            if (Kd.x == -200 && Kd.y == -200 && Kd.z == -200)
                Kd = material->Kd;

			//Ka
            Ka = sample(texcoord, material->map_Ka);
            if (Ka.x == -200 && Ka.y == -200 && Ka.z == -200)
                Ka = material->Ka;

			//Ks
            Ks = sample(texcoord, material->map_Ks);
            if (Ks.x == -200 && Ks.y == -200 && Ks.z == -200)
                Ks = material->Ks;

		}

    public:
        Shader() = default;

        virtual void setmtl(Material& _material) override
        {
            material = &_material;
        }

        virtual void setddx(const float _ddx) override
        {
            ddx = _ddx;
        }

        virtual void setddy(const float _ddy) override
        {
            ddy = _ddy;
        }

        virtual void VertexShader(Triangle& primitive) override
        {
            if (!frameTransformsReady || cachedTheta != theta_uniform)
            {
                updateFrameTransforms();
            }

            //model space -> world space -> camera space
            for (auto& v : primitive.vertex)
            {
                v.worldPos = modeling(v.vertex);
                v.vertex = viewing(v.worldPos);
                v.normal = mvn(v.normal);
            }

            tri_cameraspace = primitive;

            //camera space -> clip space
            for (auto& v : primitive.vertex)
            {
                v.vertex = projection(v.vertex);
            }

        }

        virtual TGAColor FragmentShader(Vertex& vertex) override
        {
            myEigen::Vector3f Ka;
            myEigen::Vector3f Kd;
            myEigen::Vector3f Ks;
            myEigen::Vector3f Ke;
            myEigen::Vector3f Normal;

            calculate_Texture(material, vertex.texcoord, Ka, Kd, Ks, Ke);

            Normal = myEigen::Vector3f(vertex.normal.x, vertex.normal.y, vertex.normal.z).Normalize();
            //Bump (tangent-space normal mapping via 2x2 UV Jacobian inverse)
            if (!material->map_Bump.empty())
            {
                myEigen::Vector3f uv = sample(vertex.texcoord, material->map_Bump);
                myEigen::Vector3f uv_vec(uv.x * 2.0f - 1.0f,
                                         uv.y * 2.0f - 1.0f,
                                         uv.z * 2.0f - 1.0f);
                myEigen::Vector3f n = uv_vec.Normalize();

                myEigen::Vector3f e1 = (tri_cameraspace.vertex[1].vertex - tri_cameraspace.vertex[0].vertex).xyz();
                myEigen::Vector3f e2 = (tri_cameraspace.vertex[2].vertex - tri_cameraspace.vertex[0].vertex).xyz();
                float du1 = tri_cameraspace.vertex[1].texcoord.x - tri_cameraspace.vertex[0].texcoord.x;
                float dv1 = tri_cameraspace.vertex[1].texcoord.y - tri_cameraspace.vertex[0].texcoord.y;
                float du2 = tri_cameraspace.vertex[2].texcoord.x - tri_cameraspace.vertex[0].texcoord.x;
                float dv2 = tri_cameraspace.vertex[2].texcoord.y - tri_cameraspace.vertex[0].texcoord.y;
                float det = du1 * dv2 - du2 * dv1;
                if (std::fabs(det) > 1e-8f)
                {
                    float invDet = 1.0f / det;
                    myEigen::Vector3f T = (e1 * dv2 - e2 * dv1) * invDet;
                    T = T - Normal * myEigen::dotProduct(Normal, T);
                    if (T.Norm() > 1e-8f)
                    {
                        T.Normalize();
                        myEigen::Vector3f B = (e2 * du1 - e1 * du2) * invDet;
                        float handedness = (myEigen::dotProduct(myEigen::crossProduct(Normal, T), B) < 0.0f) ? -1.0f : 1.0f;
                        B = myEigen::crossProduct(Normal, T) * handedness;
                        B.Normalize();
                        myEigen::Matrixf3x3 TBN(T, B, Normal);
                        Normal = (TBN * n).Normalize();
                    }
                }
            }

            float Ns = material->Ns;
            float Ie = 0;
            // Transform interpolated worldPos into camera space to match Normal, viewdir, and light.position.
            myEigen::Vector3f pos = viewing(vertex.worldPos).xyz();
            myEigen::Vector3f viewdir = (-pos).Normalize();

            myEigen::Vector3f color(0.0f, 0.0f, 0.0f);
            if (material->illum == 0)
            {
                color = Kd;
            }
            else
            {
                auto emission = Ke * Ie;
                auto ambient = Ka * 0.1f;
                color = emission + ambient;

                for (auto& light : lights)
                {
                    myEigen::Vector3f lightVec = light.position - pos;
                    float r_2 = std::max(lightVec.Norm(), 1e-4f);
                    myEigen::Vector3f lightdir = lightVec.Normalize();

                    float irradiance = std::max(0.0f, myEigen::dotProduct(Normal, lightdir));
                    auto diffuse = Kd * irradiance * light.intensity / r_2;
                    color += diffuse;

                    if (material->illum == 2)
                    {
                        auto h = (viewdir + lightdir).Normalize();
                        float spec = std::pow(std::max(0.0f, myEigen::dotProduct(h, Normal)), Ns);
                        auto specular = Ks * light.intensity * spec / r_2;
                        color += specular;
                    }
                }
            }
            color = color * 255.0f;

            auto clampByte = [](float c) -> std::uint8_t {
                if (!std::isfinite(c)) return 0;
                return static_cast<std::uint8_t>(std::clamp(c, 0.0f, 255.0f));
            };

            return TGAColor(clampByte(color.x), clampByte(color.y), clampByte(color.z));
        }
    };
}

int main(int argc, char** argv)
{
    uint16_t frame = 0;
    auto begin = std::chrono::steady_clock::now();
    float angle = 0;

    std::vector<std::shared_ptr<rst::Mesh>> MeshList;
    
    //load model
    std::string root = "obj/Elden Ring - Melina_XPS/";
    rst::Model model(root, "Melina.obj");
    //std::string root = "obj/diablo3_pose/";
    //rst::Model model(root, "diablo3_pose.obj");
    //std::string root = "obj/mary/";
    //rst::Model model(root, "Marry.obj");

    for (auto& o:model.objects)
    {
        for (auto& m : o.meshes)
        {
            std::shared_ptr<rst::Mesh> m1 = std::make_shared<rst::Mesh>(m);
            MeshList.push_back(m1);
        }
    }

    rst::Shader shader;
    shader.updateCameraTransforms();
    light.position = rst::Camera(eye_pos, gaze_dir, view_up)(light.position);
    shader.lights.push_back(light);

    std::error_code dirEc;
    std::filesystem::create_directories("result", dirEc);
    if (dirEc) {
        std::cerr << "Failed to create result directory: " << dirEc.message() << endl;
        return 1;
    }

    while (true)
    {
        std::string filename = "result/output" + std::to_string(frame);
        TGAImage image(700, 700, TGAImage::RGB);
        
        rst::rasterizer rst(filename, image, light);
        //rst.SetCamera(myEigen::Vector3f(0, 1.8, 5));
        rst.SetCamera(eye_pos);
        rst.SetTheta(angle);

        shader.theta_uniform = angle;
        shader.updateFrameTransforms();

        rst.SetRotateAxis(myEigen::Vector3f(0, 1, 0));
        //rst.TurnOnBackCulling();
        rst.draw(MeshList, shader);
        if (!rst.output()) {
            std::cerr << "Failed to write frame " << frame << endl;
            return 1;
        }
        cout << "frame:" << frame << endl;
        frame++;
        angle += 5;
        if (frame > 71) {
            auto end = std::chrono::steady_clock::now();
            cout << "用时" << std::chrono::duration_cast<std::chrono::duration<double>>(end - begin) << endl;
            return 0;
        }
    }
    auto end = std::chrono::steady_clock::now();
    cout << "用时" << std::chrono::duration_cast<std::chrono::duration<double>>(end - begin) << endl;
    return 0;
}