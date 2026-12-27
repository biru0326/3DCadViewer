#include "CadViewer/Scene.h"
#include <cmath>

namespace CadViewer
{
    std::vector<BoxPrimitive> TestScene::Build(float time)
    {
        float phase=time*1.35f;
        float toolX=2.45f*std::sin(phase);
        float partX=1.35f*std::sin(phase*.62f-.7f);
        return {
            {{0,-.25f,0},{8,.35f,5},{.20f,.26f,.32f}},
            {{0,1.85f,-1.8f},{7,.25f,.28f},{.27f,.34f,.40f}},
            {{-3.25f,.8f,-1.8f},{.25f,2.2f,.28f},{.27f,.34f,.40f}},
            {{3.25f,.8f,-1.8f},{.25f,2.2f,.28f},{.27f,.34f,.40f}},
            {{toolX,1.45f,-1.2f},{.9f,.34f,.5f},{.10f,.68f,.90f}},
            {{toolX,.38f,-1.2f},{.18f,1.35f,.18f},{.24f,.82f,.96f}},
            {{partX,.08f,-1.2f},{2.2f,.14f,1.25f},{.90f,.55f,.20f}},
            {{toolX,.015f,-1.2f},{.10f,.05f,.10f},{.20f,.88f,.62f}}
        };
    }
}
