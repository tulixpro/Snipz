#pragma once
#include "raylib.h"
#include <cmath>
#include <cstdint>

namespace frankfurt_life {
inline void DrawCoastalCitySlice(float time, float daylight, float viewX, float viewZ, float radius) {
    // Fictional subtropical waterfront district: sand, turquoise lagoon, promenade and marina.
    DrawCubeV({-1050.0f,-1.2f,120.0f},{1250.0f,1.0f,3100.0f},Color{205,183,137,255});
    DrawCubeV({-1620.0f,-1.4f,120.0f},{520.0f,1.0f,3400.0f},Color{30,133,164,255});
    DrawCubeV({-880.0f,-0.5f,120.0f},{16.0f,0.3f,3100.0f},Color{226,208,163,255});
    // Boardwalk planks, railings and repeating lamps.
    for(int z=-1450;z<=1650;z+=24) {
        DrawCubeV({-700.0f,0.18f,(float)z},{310.0f,0.22f,1.1f},Color{130,91,61,255});
        if(z%96==0) {
            DrawCylinder({-545.0f,2.0f,(float)z},0.12f,0.12f,4.0f,8,Color{54,59,61,255});
            DrawSphere({-545.0f,4.1f,(float)z},0.28f,Fade(Color{255,224,164,255},0.35f+0.65f*(1.0f-daylight)));
            DrawCubeV({-565.0f,0.7f,(float)z},{1.0f,1.4f,1.0f},Color{57,64,69,255});
        }
    }
    // Pier fingers, mooring posts, small marina slips.
    for(int p=0;p<5;++p) {
        const float z=-900.0f+p*440.0f;
        DrawCubeV({-1280.0f,0.35f,z},{520.0f,0.7f,18.0f},Color{116,83,57,255});
        for(int side=-1;side<=1;side+=2)
            for(int k=0;k<8;++k)
                DrawCylinder({-1515.0f+k*67.0f,0.0f,z+side*12.0f},0.28f,0.28f,2.5f,8,Color{83,69,54,255});
        DrawCubeV({-1510.0f,1.1f,z+25.0f},{75.0f,1.2f,14.0f},Color{230,235,225,255});
        DrawCubeV({-1510.0f,1.9f,z+25.0f},{54.0f,0.5f,10.0f},Color{35,115,146,255});
    }
    // Palm trees with curved-looking fronds, varied lean and subtle wind.
    for(int i=0;i<34;++i) {
        const float z=-1500.0f+i*92.0f;
        const float sway=std::sin(time*1.35f+i*1.71f)*0.45f;
        const float x=-600.0f+((i%3)-1)*30.0f;
        DrawCylinderEx({x,0,z},{x+sway,10.5f,z},0.48f,0.28f,9,Color{116,86,57,255});
        for(int f=0;f<7;++f) {
            const float a=f*0.8976f;
            Vector3 end={x+sway+std::cos(a)*5.5f,9.0f+std::sin(a*2.0f)*1.6f,z+std::sin(a)*5.5f};
            DrawCylinderEx({x+sway,10.0f,z},end,0.20f,0.035f,6,Color{52,(unsigned char)(112+(f%3)*8),65,255});
        }
    }
    // Beach amenities, umbrellas, loungers, bins and volleyball nets.
    for(int i=0;i<16;++i) {
        const float z=-1350.0f+i*170.0f;
        const float x=-940.0f+(i%2)*125.0f;
        DrawCylinder({x,2.0f,z},3.8f,0.15f,0.35f,12,(i%2)?Color{224,95,78,255}:Color{63,139,184,255});
        DrawCylinder({x,1.0f,z},0.10f,0.10f,2.0f,8,Color{220,220,210,255});
        DrawCubeV({x+20.0f,0.5f,z+12.0f},{3.0f,0.35f,7.0f},Color{224,218,194,255});
        DrawCubeV({x+20.0f,1.0f,z+12.0f},{2.8f,0.12f,6.6f},Color{74,119,145,255});
        DrawCubeV({x-20.0f,0.4f,z-12.0f},{1.0f,0.8f,1.0f},Color{58,93,76,255});
    }
    // Waterfront hotels: pastel podiums and glowing rooftop signs.
    for(int i=0;i<7;++i) {
        const float x=-350.0f+i*175.0f;
        const float h=48.0f+(i%3)*22.0f;
        const Color facade=(i%3==0)?Color{221,177,143,255}:((i%3==1)?Color{188,205,199,255}:Color{213,196,157,255});
        DrawCubeV({x,h*0.5f,-420.0f},{115.0f,h,95.0f},facade);
        DrawCubeV({x,h+1.0f,-420.0f},{120.0f,1.4f,100.0f},Color{238,223,191,255});
        for(int floor=0;floor<(int)(h/7);++floor)
            for(int bay=-2;bay<=2;++bay)
                DrawCubeV({x+bay*18.0f,5.0f+floor*7.0f,-371.8f},{9.0f,3.8f,0.25f},Color{67,126,150,255});
        DrawText("OCEAN", (int)x-28, (int)(h+8), 13, Fade(Color{255,222,155,255},0.5f+0.5f*(1.0f-daylight)));
    }
    // Road markings, drains, manholes and curb paint in the beach-side boulevard.
    for(int z=-1500;z<1700;z+=38) {
        DrawCubeV({-390.0f,0.08f,(float)z},{0.5f,0.04f,15.0f},Color{229,218,184,255});
        if(z%152==0) {
            DrawCylinder({-330.0f,0.09f,(float)z},1.15f,1.15f,0.08f,16,Color{67,70,69,255});
            DrawCubeV({-455.0f,0.06f,(float)z},{0.35f,0.06f,8.0f},Color{213,188,115,255});
        }
    }
    // Animated speedboat in the bay, purely decorative in this map slice.
    const float boatZ=-520.0f+std::fmod(time*19.0f,1900.0f);
    const float boatX=-1430.0f+std::sin(time*0.22f)*35.0f;
    const float bob=std::sin(time*2.2f)*0.18f;
    DrawCubeV({boatX,1.0f+bob,boatZ},{11.0f,1.3f,26.0f},Color{238,238,226,255});
    DrawCubeV({boatX,2.0f+bob,boatZ-2.0f},{7.0f,1.5f,9.0f},Color{47,79,98,255});
    DrawCubeV({boatX,1.0f+bob,boatZ+13.5f},{1.0f,0.08f,13.0f},Fade(WHITE,0.28f));
    DrawLine3D({boatX,0.2f,boatZ+15.0f},{boatX,0.12f,boatZ+45.0f},Fade(WHITE,0.25f));
}
}
