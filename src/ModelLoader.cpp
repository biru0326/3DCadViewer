#include "CadViewer/Scene.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstring>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace CadViewer
{
    namespace
    {
        void AddTriangle(MeshData& mesh, const glm::vec3& a, const glm::vec3& b, const glm::vec3& c)
        {
            mesh.triangles.push_back(a); mesh.triangles.push_back(b); mesh.triangles.push_back(c);
        }
        void AddLine(MeshData& mesh, glm::vec3 a, glm::vec3 b)
        {
            glm::vec3 direction=b-a;
            if (glm::length(direction)<1e-6f) return;
            glm::vec3 side=glm::cross(direction, glm::vec3(0,1,0));
            if (glm::length(side)<1e-6f) side=glm::cross(direction,glm::vec3(0,0,1));
            if (glm::length(side)<1e-6f) side=glm::cross(direction,glm::vec3(1,0,0));
            side=glm::normalize(side)*.006f;
            AddTriangle(mesh,a-side,a+side,b+side); AddTriangle(mesh,a-side,b+side,b-side);
        }
        glm::vec3 DxfPoint(float x,float y,float z) { return {x,z,y}; }
        void FinishBounds(MeshData& mesh)
        {
            if (mesh.empty()) throw std::runtime_error("The selected file did not contain supported geometry.");
            mesh.minimum=mesh.maximum=mesh.triangles.front();
            for (const auto& p:mesh.triangles) { mesh.minimum=glm::min(mesh.minimum,p); mesh.maximum=glm::max(mesh.maximum,p); }
        }
        int ObjIndex(const std::string& token, size_t count)
        {
            int index=std::stoi(token.substr(0,token.find('/')));
            return index>0?index-1:static_cast<int>(count)+index;
        }
        struct Pair { int code; std::string value; };
    }

    MeshData ModelLoader::Load(const std::filesystem::path& path)
    {
        std::ifstream input(path,std::ios::binary);
        if (!input) throw std::runtime_error("Could not open file: "+path.string());
        std::string extension=path.extension().string();
        std::transform(extension.begin(),extension.end(),extension.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});
        MeshData mesh;
        if (extension==".obj") {
            input.close(); std::ifstream text(path);
            std::vector<glm::vec3> positions; std::string line;
            while (std::getline(text,line)) {
                std::istringstream row(line); std::string kind; row>>kind;
                if (kind=="v") { glm::vec3 p; if(row>>p.x>>p.y>>p.z) positions.push_back(p); }
                else if (kind=="f") {
                    std::vector<int> face; std::string token;
                    while(row>>token) { int ix=ObjIndex(token,positions.size()); if(ix>=0 && ix<static_cast<int>(positions.size())) face.push_back(ix); }
                    for(size_t k=1;k+1<face.size();++k) AddTriangle(mesh,positions[face[0]],positions[face[k]],positions[face[k+1]]);
                }
            }
        } else if (extension==".stl") {
            input.seekg(0,std::ios::end); std::streamoff length=static_cast<std::streamoff>(input.tellg()); input.seekg(0);
            std::array<char,84> header{};
            if(length>=84) input.read(header.data(),84);
            uint32_t count=0; if(length>=84) std::memcpy(&count,header.data()+80,4);
            bool binary=length>=84 && static_cast<uint64_t>(length)==84ull+static_cast<uint64_t>(count)*50ull;
            input.clear(); input.seekg(0);
            if(binary) {
                input.seekg(80); input.read(reinterpret_cast<char*>(&count),4);
                for(uint32_t i=0;i<count && input;++i) {
                    float values[12]{}; input.read(reinterpret_cast<char*>(values),sizeof(values));
                    input.seekg(2,std::ios::cur);
                    if(!input) break;
                    AddTriangle(mesh,{values[3],values[4],values[5]},{values[6],values[7],values[8]},{values[9],values[10],values[11]});
                }
            } else {
                std::string word; glm::vec3 tri[3]; int n=0;
                while(input>>word) if(word=="vertex") { glm::vec3 p; if(input>>p.x>>p.y>>p.z) { tri[n++]=p; if(n==3){AddTriangle(mesh,tri[0],tri[1],tri[2]);n=0;} } }
            }
        } else if (extension==".dxf") {
            input.close(); std::ifstream text(path);
            std::vector<Pair> pairs; std::string code,value;
            while(std::getline(text,code) && std::getline(text,value)) {
                try { pairs.push_back({std::stoi(code),value}); } catch(...) { }
            }
            for(size_t i=0;i<pairs.size();) {
                if(pairs[i].code!=0) { ++i; continue; }
                std::string type=pairs[i++].value;
                if(type=="LINE") {
                    float x1=0,y1=0,z1=0,x2=0,y2=0,z2=0;
                    for(;i<pairs.size() && pairs[i].code!=0;++i) { auto p=pairs[i]; try { float v=std::stof(p.value); if(p.code==10)x1=v;else if(p.code==20)y1=v;else if(p.code==30)z1=v;else if(p.code==11)x2=v;else if(p.code==21)y2=v;else if(p.code==31)z2=v; } catch(...){} }
                    AddLine(mesh,DxfPoint(x1,y1,z1),DxfPoint(x2,y2,z2));
                } else if(type=="CIRCLE" || type=="ARC") {
                    float cx=0,cy=0,cz=0,radius=0,start=0,end=360;
                    for(;i<pairs.size() && pairs[i].code!=0;++i) {
                        try { float v=std::stof(pairs[i].value); if(pairs[i].code==10)cx=v;else if(pairs[i].code==20)cy=v;else if(pairs[i].code==30)cz=v;else if(pairs[i].code==40)radius=v;else if(pairs[i].code==50)start=v;else if(pairs[i].code==51)end=v; }catch(...){}
                    }
                    if(type=="CIRCLE") { start=0; end=360; }
                    while(end<=start) end+=360;
                    int segments=std::max(8,static_cast<int>((end-start)/5.0f));
                    glm::vec3 previous{};
                    for(int k=0;k<=segments;++k) {
                        float angle=(start+(end-start)*k/segments)*.01745329252f;
                        glm::vec3 point=DxfPoint(cx+radius*std::cos(angle),cy+radius*std::sin(angle),cz);
                        if(k>0) AddLine(mesh,previous,point);
                        previous=point;
                    }
                } else if(type=="3DFACE" || type=="SOLID") {
                    float x[4]{},y[4]{},z[4]{};
                    for(;i<pairs.size() && pairs[i].code!=0;++i) { auto p=pairs[i]; try { float v=std::stof(p.value); int c=p.code; if(c>=10&&c<=13)x[c-10]=v;else if(c>=20&&c<=23)y[c-20]=v;else if(c>=30&&c<=33)z[c-30]=v; } catch(...){} }
                    auto p0=DxfPoint(x[0],y[0],z[0]),p1=DxfPoint(x[1],y[1],z[1]),p2=DxfPoint(x[2],y[2],z[2]),p3=DxfPoint(x[3],y[3],z[3]);
                    AddTriangle(mesh,p0,p1,p2);
                    if(type=="SOLID" || glm::length(p3-p2)>1e-6f) AddTriangle(mesh,p0,p2,p3);
                } else if(type=="LWPOLYLINE") {
                    std::vector<glm::vec3> points; float x=0,z=0; bool haveX=false,closed=false;
                    for(;i<pairs.size() && pairs[i].code!=0;++i) {
                        try {
                            if(pairs[i].code==10) { if(haveX) points.push_back({x,0,z}); x=std::stof(pairs[i].value); z=0; haveX=true; }
                            else if(pairs[i].code==20) z=std::stof(pairs[i].value);
                            else if(pairs[i].code==70) closed=(std::stoi(pairs[i].value)&1)!=0;
                        } catch(...){}
                    }
                    if(haveX) points.push_back({x,0,z});
                    for(size_t k=1;k<points.size();++k) AddLine(mesh,points[k-1],points[k]);
                    if(closed && points.size()>2) AddLine(mesh,points.back(),points.front());
                } else if(type=="POLYLINE") {
                    bool closed=false; std::vector<glm::vec3> points;
                    while(i<pairs.size() && pairs[i].code!=0) {
                        if(pairs[i].code==70) { try { closed=(std::stoi(pairs[i].value)&1)!=0; }catch(...){} }
                        ++i;
                    }
                    while(i<pairs.size() && pairs[i].code==0 && pairs[i].value=="VERTEX") {
                        ++i; float x=0,y=0,z=0;
                        while(i<pairs.size() && pairs[i].code!=0) {
                            try { float v=std::stof(pairs[i].value); if(pairs[i].code==10)x=v;else if(pairs[i].code==20)y=v;else if(pairs[i].code==30)z=v; }catch(...){}
                            ++i;
                        }
                        points.push_back(DxfPoint(x,y,z));
                        (void)z;
                    }
                    for(size_t k=1;k<points.size();++k) AddLine(mesh,points[k-1],points[k]);
                    if(closed && points.size()>2) AddLine(mesh,points.back(),points.front());
                } else {
                    while(i<pairs.size() && pairs[i].code!=0) ++i;
                }
            }
        } else throw std::runtime_error("Supported formats are OBJ, STL, and DXF.");
        FinishBounds(mesh);
        return mesh;
    }
}
