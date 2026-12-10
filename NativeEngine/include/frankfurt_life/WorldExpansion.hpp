#pragma once
#include "raylib.h"
#include <cmath>
namespace frankfurt_life {
inline void DrawWorldExpansion(float time, float viewX, float viewZ, float radius, bool snowy) {
    for (int i=0;i<13;++i) {
        const float x=-1850.0f+i*310.0f, z=1450.0f+(i%3)*95.0f;
        const float h=210.0f+(i*73%190);
        if ((x-viewX)*(x-viewX)+(z-viewZ)*(z-viewZ)>radius*radius*2.0f) continue;
        DrawCylinder({x,h*0.5f,z},105.0f,0.0f,h,7,(i%2)?Color{91,104,105,255}:Color{107,111,105,255});
        DrawCylinder({x,h*0.86f,z},37.0f,0.0f,h*0.28f,7,snowy?Color{238,242,238,255}:Color{190,195,184,255});
    }
    const char* brands[4]={"SUNWAVE","VOLTIX","COAST MART","BLUEFIN"};
    const Color colors[4]={{26,120,154,255},{90,66,156,255},{214,116,43,255},{34,135,105,255}};
    for(int i=0;i<4;++i) {
        const float x=-260.0f+i*210.0f, z=510.0f+(i%2)*75.0f;
        DrawCylinder({x,5.0f,z},0.22f,0.22f,10.0f,8,Color{67,70,72,255});
        DrawCubeV({x,10.0f,z},{52.0f,18.0f,1.5f},Color{22,27,34,255});
        DrawCubeV({x,10.0f,z+0.9f},{49.0f,15.0f,0.35f},colors[i]);
        DrawText(brands[i],(int)x-23,5,14,WHITE);
        DrawText(i==0?"LIVE THE COAST":(i==1?"POWER YOUR DAY":(i==2?"EVERYDAY GOODS":"FRESH FROM THE BAY")),(int)x-22,20,7,WHITE);
    }
    DrawCubeV({105.0f,6.0f,355.0f},{58.0f,12.0f,30.0f},Color{76,83,91,255});
    DrawCubeV({105.0f,12.3f,355.0f},{60.0f,0.7f,31.0f},Color{37,44,52,255});
    DrawCubeV({105.0f,5.1f,339.7f},{50.0f,7.8f,0.35f},Color{76,151,179,255});
    DrawText("PIXEL PALACE",74,7,15,Color{255,232,174,255});
    for(int i=0;i<3;++i) {
        const float x=91.0f+i*14.0f;
        DrawCubeV({x,3.2f,338.9f},{10.5f,6.0f,0.7f},Color{25,30,38,255});
        DrawCubeV({x,3.2f,338.35f},{9.7f,5.2f,0.12f},Color{70,132,174,255});
    }
    (void)time;
}
inline void DrawFootball(Vector3 p) {
    DrawSphere(p,0.72f,Color{245,245,238,255});
    DrawSphere({p.x+0.34f,p.y+0.45f,p.z+0.24f},0.24f,Color{35,38,42,255});
    DrawSphere({p.x-0.42f,p.y+0.12f,p.z-0.18f},0.19f,Color{35,38,42,255});
}
}
