#pragma once
#include "raylib.h"
#include <cmath>
#include <cstdint>

namespace frankfurt_life {
inline void DrawCoastalCitySlice(float time, float daylight, float viewX, float viewZ, float radius) {
    // Fictional subtropical waterfront district: sand, turquoise lagoon, promenade and marina.
    const auto visible = [&](float x, float z, float extra=0.0f) {
        const float dx=x-viewX, dz=z-viewZ;
        const float limit=radius+extra;
        return dx*dx+dz*dz<=limit*limit;
    };
    DrawCubeV({-1050.0f,-1.2f,120.0f},{1250.0f,1.0f,3100.0f},Color{205,183,137,255});
    DrawCubeV({-1620.0f,-1.4f,120.0f},{520.0f,1.0f,3400.0f},Color{30,133,164,255});
    DrawCubeV({-880.0f,-0.5f,120.0f},{16.0f,0.3f,3100.0f},Color{226,208,163,255});
    // Boardwalk planks, railings and repeating lamps.
    for(int z=-1450;z<=1650;z+=24) {
        if(!visible(-700.0f,(float)z,170.0f)) continue;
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
        if(!visible(-1280.0f,z,280.0f)) continue;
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
        if(!visible(-600.0f,z,15.0f)) continue;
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
        if(!visible(x,z,25.0f)) continue;
        DrawCylinder({x,2.0f,z},3.8f,0.15f,0.35f,12,(i%2)?Color{224,95,78,255}:Color{63,139,184,255});
        DrawCylinder({x,1.0f,z},0.10f,0.10f,2.0f,8,Color{220,220,210,255});
        DrawCubeV({x+20.0f,0.5f,z+12.0f},{3.0f,0.35f,7.0f},Color{224,218,194,255});
        DrawCubeV({x+20.0f,1.0f,z+12.0f},{2.8f,0.12f,6.6f},Color{74,119,145,255});
        DrawCubeV({x-20.0f,0.4f,z-12.0f},{1.0f,0.8f,1.0f},Color{58,93,76,255});
    }
    // Waterfront hotels: pastel podiums and glowing rooftop signs.
    for(int i=0;i<7;++i) {
        const float x=-350.0f+i*175.0f;
        if(!visible(x,-420.0f,90.0f)) continue;
        const float h=48.0f+(i%3)*22.0f;
        const Color facade=(i%3==0)?Color{221,177,143,255}:((i%3==1)?Color{188,205,199,255}:Color{213,196,157,255});
        DrawCubeV({x,h*0.5f,-420.0f},{115.0f,h,95.0f},facade);
        DrawCubeV({x,h+1.0f,-420.0f},{120.0f,1.4f,100.0f},Color{238,223,191,255});
        for(int floor=0;floor<(int)(h/7);++floor)
            for(int bay=-2;bay<=2;++bay)
                DrawCubeV({x+bay*18.0f,5.0f+floor*7.0f,-371.8f},{9.0f,3.8f,0.25f},Color{67,126,150,255});
        DrawCubeV({x,h+5.0f,-370.0f},{35.0f,3.0f,0.8f},Color{32,78,94,255});
        DrawCubeV({x,h+5.0f,-369.4f},{26.0f,0.35f,0.12f},Fade(Color{255,220,150,255},0.45f+0.55f*(1.0f-daylight)));
    }
    // Road markings, drains, manholes and curb paint in the beach-side boulevard.
    for(int z=-1500;z<1700;z+=38) {
        if(!visible(-390.0f,(float)z,20.0f)) continue;
        DrawCubeV({-390.0f,0.08f,(float)z},{0.5f,0.04f,15.0f},Color{229,218,184,255});
        if(z%152==0) {
            DrawCylinder({-330.0f,0.09f,(float)z},1.15f,1.15f,0.08f,16,Color{67,70,69,255});
            DrawCubeV({-455.0f,0.06f,(float)z},{0.35f,0.06f,8.0f},Color{213,188,115,255});
        }
    }
    // Street-life dressing: benches, litter bins, hydrants, bike racks, planters and kiosks.
    for(int i=0;i<24;++i) {
        const float z=-1450.0f+i*128.0f;
        const float x=-315.0f+(i%2)*62.0f;
        if(!visible(x,z,25.0f)) continue;
        DrawCubeV({x,0.42f,z},{4.4f,0.18f,1.25f},Color{105,75,53,255});
        DrawCubeV({x,0.72f,z-0.48f},{4.4f,0.75f,0.14f},Color{91,68,51,255});
        DrawCubeV({x+8.0f,0.55f,z+1.5f},{1.0f,1.1f,1.0f},Color{58,68,68,255});
        DrawCubeV({x-8.0f,0.48f,z+1.0f},{2.4f,0.8f,1.4f},Color{116,91,67,255});
        for(int p=0;p<3;++p) {
            DrawCylinder({x-8.5f+p*0.55f,1.05f,z+1.0f},0.12f,0.12f,0.65f,6,Color{55,119,67,255});
            DrawSphere({x-8.5f+p*0.55f,1.45f,z+1.0f},0.32f,Color{54,132,72,255});
        }
        DrawCylinder({x+13.0f,0.65f,z-2.0f},0.34f,0.34f,1.3f,10,Color{185,54,44,255});
        DrawCubeV({x+17.0f,1.0f,z-1.0f},{0.28f,2.0f,0.28f},Color{56,63,68,255});
        DrawCubeV({x+17.0f,2.05f,z-1.0f},{2.1f,0.12f,0.12f},Color{56,63,68,255});
    }
    // Bike lane and protected curb separators along the waterfront avenue.
    DrawCubeV({-250.0f,0.07f,100.0f},{5.0f,0.08f,3000.0f},Color{56,117,99,255});
    for(int z=-1450;z<1550;z+=180) {
        if(!visible(-250.0f,(float)z,10.0f)) continue;
        DrawLine3D({-250.0f,0.13f,(float)z},{-250.0f,0.13f,(float)z+38.0f},Color{231,235,219,255});
        DrawCubeV({-236.0f,0.4f,(float)z},{0.65f,0.8f,0.65f},Color{188,190,181,255});
    }
    // Bus shelter and street-food kiosk near the promenade entrance.
    DrawCubeV({-420.0f,1.55f,35.0f},{12.0f,0.18f,3.2f},Color{61,69,75,255});
    DrawCubeV({-420.0f,3.0f,36.4f},{11.5f,2.7f,0.12f},Color{112,165,180,165});
    DrawCubeV({-425.5f,3.0f,34.8f},{0.12f,2.7f,3.0f},Color{60,69,76,255});
    DrawCubeV({-414.5f,3.0f,34.8f},{0.12f,2.7f,3.0f},Color{60,69,76,255});
    DrawCubeV({-360.0f,1.5f,48.0f},{8.0f,3.0f,6.0f},Color{207,145,82,255});
    DrawCubeV({-360.0f,3.1f,48.0f},{9.0f,0.35f,6.8f},Color{66,83,91,255});
    DrawCubeV({-360.0f,2.1f,51.15f},{5.8f,0.8f,0.12f},Color{247,213,147,255});
    // Extra beach dressing: dunes, rock clusters, shells, sea grass and tidal pools.
    for(int i=0;i<42;++i) {
        const float z=-1480.0f+i*74.0f;
        const float x=-1160.0f+std::sin(i*1.73f)*115.0f;
        if(!visible(x,z,12.0f)) continue;
        const float scale=0.65f+(i%4)*0.22f;
        DrawSphere({x,0.12f,z},scale,Color{133,126,111,255});
        DrawSphere({x+0.22f,0.23f,z-0.18f},scale*0.62f,Color{158,148,127,255});
        if(i%3==0) {
            for(int blade=0;blade<4;++blade) {
                const float a=blade*1.57f;
                DrawCylinderEx({x+1.0f,0.0f,z},{x+1.0f+std::cos(a)*0.55f,0.85f,z+std::sin(a)*0.55f},0.09f,0.015f,5,Color{75,113,67,255});
            }
        }
        if(i%4==0) {
            DrawSphere({x+4.0f,0.04f,z+2.0f},0.11f,Color{231,215,181,255});
            DrawSphere({x+4.35f,0.035f,z+2.2f},0.075f,Color{202,170,135,255});
        }
    }
    // Shallow reflective tide pools and wet-sand streaks near the waterline.
    for(int i=0;i<18;++i) {
        const float z=-1370.0f+i*158.0f;
        const float x=-890.0f+std::sin(i*2.1f)*22.0f;
        if(!visible(x,z,8.0f)) continue;
        DrawCylinder({x,-0.05f,z},2.4f,3.2f,0.035f,18,Color{83,157,166,190});
        DrawCylinder({x,-0.025f,z},1.6f,2.1f,0.025f,18,Color{117,185,185,170});
        DrawLine3D({x-8.0f,0.015f,z+5.0f},{x+7.0f,0.015f,z+6.5f},Color{224,204,163,180});
    }
    // Lifeguard lookout, rescue ring and beach information board.
    DrawCubeV({-1000.0f,2.1f,690.0f},{5.5f,0.35f,5.0f},Color{231,224,202,255});
    for(int sx=-1;sx<=1;sx+=2) for(int sz=-1;sz<=1;sz+=2)
        DrawCylinder({-1000.0f+sx*2.1f,1.05f,690.0f+sz*1.8f},0.13f,0.13f,2.1f,8,Color{190,175,148,255});
    DrawCubeV({-1000.0f,3.45f,690.0f},{5.8f,2.4f,5.2f},Color{224,91,70,255});
    DrawCubeV({-1000.0f,4.75f,690.0f},{6.4f,0.25f,5.8f},Color{246,239,216,255});
    DrawCubeV({-996.5f,2.3f,686.8f},{0.12f,1.2f,0.12f},Color{245,239,218,255});
    for(int segment=0;segment<16;++segment) {
        const float angle=segment*(2.0f*3.14159265f/16.0f);
        DrawSphere({-996.2f+std::cos(angle)*0.35f,2.2f+std::sin(angle)*0.35f,686.8f},0.105f,Color{239,86,67,255});
    }
    DrawCubeV({-1085.0f,1.0f,570.0f},{0.18f,2.0f,0.18f},Color{78,75,68,255});
    DrawCubeV({-1085.0f,1.8f,570.0f},{3.0f,1.1f,0.15f},Color{34,105,135,255});
    DrawCubeV({-1085.0f,2.05f,570.1f},{2.4f,0.12f,0.08f},Color{243,224,184,255});
    // Outdoor rinse showers and wooden beach access mats.
    for(int i=0;i<5;++i) {
        const float z=-980.0f+i*390.0f;
        if(!visible(-835.0f,z,55.0f)) continue;
        DrawCylinder({-835.0f,1.55f,z},0.09f,0.09f,3.1f,8,Color{93,112,119,255});
        DrawCylinderEx({-835.0f,3.0f,z},{-835.0f,3.0f,z+0.7f},0.07f,0.07f,8,Color{93,112,119,255});
        DrawCubeV({-850.0f,0.035f,z+28.0f},{2.5f,0.08f,20.0f},Color{143,111,77,255});
        DrawCubeV({-850.0f,0.04f,z+50.0f},{2.5f,0.08f,20.0f},Color{143,111,77,255});
    }
    // Marina detail: safety ladders, rope lines and colored navigation markers.
    for(int p=0;p<5;++p) {
        const float z=-900.0f+p*440.0f;
        if(!visible(-1530.0f,z,70.0f)) continue;
        DrawLine3D({-1530.0f,0.8f,z-7.0f},{-1530.0f,0.8f,z+7.0f},Color{192,184,164,255});
        DrawLine3D({-1528.0f,0.2f,z-7.0f},{-1528.0f,1.4f,z-7.0f},Color{192,184,164,255});
        DrawLine3D({-1528.0f,0.2f,z+7.0f},{-1528.0f,1.4f,z+7.0f},Color{192,184,164,255});
        DrawSphere({-1585.0f,0.35f,z+22.0f},0.42f,(p%2)?Color{222,83,65,255}:Color{239,210,91,255});
    }
    // Small post office and street mail infrastructure to make the promenade feel lived-in.
    if(visible(-315.0f,165.0f,35.0f)) {
        // Compact coastal post office: facade, canopy, glazed entrance and parcel window.
        DrawCubeV({-315.0f,1.8f,165.0f},{13.0f,3.6f,8.0f},Color{226,216,190,255});
        DrawCubeV({-315.0f,3.75f,165.0f},{13.8f,0.22f,8.7f},Color{43,79,91,255});
        DrawCubeV({-315.0f,2.0f,160.85f},{3.0f,2.2f,0.12f},Color{92,154,169,190});
        DrawCubeV({-315.0f,1.05f,160.72f},{1.25f,0.16f,0.08f},Color{45,56,61,255});
        DrawCubeV({-310.0f,1.7f,160.7f},{2.1f,1.25f,0.14f},Color{53,112,139,255});
        DrawCubeV({-315.0f,3.0f,160.68f},{4.0f,0.12f,0.16f},Color{244,210,91,255});
        // Red postbox with a visible mail slot and collection label.
        DrawCubeV({-305.0f,1.25f,155.0f},{0.82f,1.7f,0.72f},Color{188,49,43,255});
        DrawCubeV({-305.0f,1.83f,154.61f},{0.48f,0.08f,0.04f},Color{35,38,40,255});
        DrawCubeV({-305.0f,0.38f,155.0f},{0.94f,0.18f,0.82f},Color{70,73,72,255});
        // Parcel lockers beside the entrance.
        for(int locker=0;locker<4;++locker) {
            const float x=-326.0f+locker*1.05f;
            DrawCubeV({x,1.2f,160.0f},{0.92f,2.1f,0.8f},Color{72,105,117,255});
            DrawCubeV({x,1.65f,159.57f},{0.66f,0.44f,0.035f},Color{36,45,51,255});
            DrawCubeV({x,1.9f,159.54f},{0.14f,0.06f,0.035f},Color{221,190,93,255});
        }
        // Short access ramp, tactile paving and bike rack.
        DrawCubeV({-315.0f,0.08f,171.0f},{5.0f,0.16f,5.0f},Color{157,151,135,255});
        for(int tile=0;tile<7;++tile)
            DrawCubeV({-317.4f+tile*0.8f,0.17f,173.1f},{0.12f,0.035f,1.0f},Color{219,198,150,255});
        DrawCubeV({-323.0f,0.55f,174.0f},{0.12f,1.0f,2.4f},Color{66,75,78,255});
        DrawCubeV({-321.7f,0.55f,174.0f},{0.12f,1.0f,2.4f},Color{66,75,78,255});
    }
    // Smaller neighborhood mailboxes along the boardwalk access street.
    for(int mailbox=0;mailbox<6;++mailbox) {
        const float z=-720.0f+mailbox*290.0f;
        if(!visible(-385.0f,z,18.0f)) continue;
        DrawCubeV({-385.0f,1.12f,z},{0.75f,1.45f,0.72f},Color{181,48,42,255});
        DrawCubeV({-385.0f,1.48f,z-0.38f},{0.48f,0.07f,0.035f},Color{40,42,43,255});
        DrawCubeV({-385.0f,0.35f,z},{0.88f,0.16f,0.82f},Color{70,74,72,255});
        DrawCubeV({-384.5f,1.82f,z},{0.5f,0.08f,0.5f},Color{150,43,39,255});
    }
    // Roadside drainage, curb reflectors and patched asphalt details.
    for(int z=-1400;z<=1500;z+=120) {
        if(!visible(-190.0f,(float)z,12.0f)) continue;
        DrawCubeV({-190.0f,0.035f,(float)z},{2.2f,0.045f,0.72f},Color{53,59,61,255});
        for(int grate=0;grate<5;++grate)
            DrawCubeV({-190.8f+grate*0.4f,0.064f,(float)z},{0.045f,0.012f,0.58f},Color{126,132,132,255});
        DrawCubeV({-181.0f,0.10f,(float)z+24.0f},{0.18f,0.12f,0.42f},Color{210,194,139,255});
    }
    // Pedestrian-only shopping street with paving, raised planters, cafe seating and storefront details.
    if(visible(80.0f,260.0f,220.0f)) {
        DrawCubeV({80.0f,0.045f,260.0f},{190.0f,0.09f,430.0f},Color{177,169,151,255});
        // Alternating stone pavers and tactile crossing strips.
        for(int row=0;row<22;++row) for(int col=0;col<10;++col) {
            const float x=-5.0f+col*19.0f, z=65.0f+row*18.0f;
            if(visible(x,z,8.0f))
                DrawCubeV({x,0.105f,z},{17.8f,0.035f,16.8f},((row+col)%2)?Color{194,185,164,255}:Color{166,160,146,255});
        }
        // Low bollards keep vehicles out while leaving wide pedestrian access.
        for(int z=75;z<=445;z+=46) {
            DrawCylinder({-18.0f,0.65f,(float)z},0.22f,0.22f,1.3f,10,Color{63,70,72,255});
            DrawSphere({-18.0f,1.32f,(float)z},0.13f,Color{219,190,115,255});
            DrawCylinder({178.0f,0.65f,(float)z},0.22f,0.22f,1.3f,10,Color{63,70,72,255});
            DrawSphere({178.0f,1.32f,(float)z},0.13f,Color{219,190,115,255});
        }
        // Raised green planters, small shade trees and benches.
        for(int planter=0;planter<7;++planter) {
            const float z=95.0f+planter*54.0f;
            const float x=(planter%2)?145.0f:12.0f;
            DrawCubeV({x,0.45f,z},{15.0f,0.9f,15.0f},Color{119,105,82,255});
            DrawCubeV({x,0.96f,z},{13.8f,0.18f,13.8f},Color{89,111,72,255});
            DrawCylinder({x,2.1f,z},0.28f,0.2f,2.3f,8,Color{111,83,56,255});
            DrawSphere({x,3.8f,z},2.1f,Color{69,119,76,255});
            if(planter%2==0) {
                DrawCubeV({x+13.0f,0.75f,z+10.0f},{5.5f,0.35f,1.5f},Color{113,83,59,255});
                DrawCubeV({x+13.0f,0.48f,z+10.0f},{0.18f,0.55f,1.25f},Color{62,64,62,255});
            }
        }
        // Cafe tables, chairs, parasols and street furniture.
        for(int cafe=0;cafe<5;++cafe) {
            const float x=42.0f+cafe*27.0f, z=115.0f+(cafe%2)*245.0f;
            DrawCylinder({x,1.0f,z},1.7f,1.7f,0.16f,16,Color{232,224,204,255});
            DrawCylinder({x,0.48f,z},0.16f,0.16f,1.0f,8,Color{65,69,69,255});
            for(int chair=0;chair<3;++chair) {
                const float a=chair*2.0944f;
                DrawCubeV({x+3.0f*std::cos(a),0.55f,z+3.0f*std::sin(a)},{1.35f,0.16f,1.35f},Color{63,91,99,255});
                DrawCubeV({x+3.55f*std::cos(a),1.25f,z+3.55f*std::sin(a)},{0.16f,1.3f,1.25f},Color{63,91,99,255});
            }
        }
        // Shopfront rhythm: awnings, display windows, doors and upper-floor balconies.
        for(int shop=0;shop<6;++shop) {
            const float x=-2.0f+shop*32.0f;
            DrawCubeV({x,2.4f,38.0f},{27.0f,4.8f,10.0f},Color{218,205,180,255});
            DrawCubeV({x,2.1f,32.75f},{8.5f,3.0f,0.12f},Color{88,147,160,190});
            DrawCubeV({x-8.5f,2.1f,32.7f},{3.0f,3.2f,0.18f},Color{74,81,79,255});
            DrawCubeV({x+8.5f,2.1f,32.7f},{3.0f,3.2f,0.18f},Color{74,81,79,255});
            DrawCubeV({x,4.9f,32.3f},{25.0f,0.38f,2.4f},(shop%2)?Color{64,116,132,255}:Color{190,91,67,255});
            DrawCubeV({x,5.3f,32.4f},{26.0f,0.16f,2.8f},Color{236,224,198,255});
            DrawCubeV({x+10.0f,7.0f,38.0f},{5.0f,0.18f,5.5f},Color{104,91,76,255});
            DrawCubeV({x+10.0f,7.65f,35.35f},{5.0f,1.1f,0.14f},Color{100,153,164,180});
        }
        // Pedestrian-zone signs at both entrances.
        for(int side=-1;side<=1;side+=2) {
            const float x=(side<0)?-26.0f:186.0f;
            DrawCylinder({x,2.0f,52.0f},0.09f,0.09f,4.0f,8,Color{65,72,75,255});
            DrawCubeV({x,3.7f,52.0f},{2.5f,1.4f,0.16f},Color{54,105,91,255});
            DrawCubeV({x,3.7f,51.88f},{1.7f,0.08f,0.025f},Color{237,230,207,255});
        }
    }
    // Peaceful civic demonstration in the plaza: a calm crowd, signs and a small speaking platform.
    if(visible(255.0f,500.0f,150.0f)) {
        DrawCubeV({255.0f,0.08f,500.0f},{115.0f,0.16f,76.0f},Color{164,158,145,255});
        DrawCubeV({255.0f,0.42f,468.0f},{15.0f,0.65f,8.0f},Color{111,94,77,255});
        DrawCubeV({255.0f,2.4f,463.5f},{12.0f,3.3f,0.22f},Color{65,91,101,255});
        // Crowd arranged in loose rows, with gentle arm movement and varied clothing.
        for(int person=0;person<18;++person) {
            const int row=person/6, col=person%6;
            const float x=213.0f+col*16.0f+(row%2)*5.0f;
            const float z=520.0f+row*17.0f;
            const float wave=std::sin(time*2.0f+person*1.7f)*0.28f;
            const Color shirt=(person%4==0)?Color{75,119,151,255}:(person%4==1)?Color{190,123,83,255}:(person%4==2)?Color{92,132,100,255}:Color{157,143,169,255};
            DrawCylinder({x,0.92f,z},0.42f,0.34f,1.45f,8,shirt);
            DrawSphere({x,1.92f,z},0.34f,Color{202,169,139,255});
            DrawCylinderEx({x-0.28f,1.42f,z},{x-0.68f,1.8f+wave,z},0.13f,0.09f,7,shirt);
            DrawCylinderEx({x+0.28f,1.42f,z},{x+0.65f,1.65f-wave,z},0.13f,0.09f,7,shirt);
            if(person%3==0) {
                DrawCylinderEx({x+0.65f,1.65f-wave,z},{x+0.7f,3.15f+wave,z},0.055f,0.045f,6,Color{117,85,58,255});
                DrawCubeV({x+0.7f,3.55f+wave,z},{2.2f,1.05f,0.12f},(person%2)?Color{224,213,181,255}:Color{215,224,215,255});
                DrawCubeV({x+0.7f,3.55f+wave,z-0.075f},{1.2f,0.09f,0.025f},Color{74,105,117,255});
            }
        }
        // Calm event steward points and public information board.
        for(int steward=0;steward<3;++steward) {
            const float x=175.0f+steward*80.0f;
            DrawCylinder({x,0.9f,490.0f},0.4f,0.34f,1.4f,8,Color{219,194,91,255});
            DrawSphere({x,1.9f,490.0f},0.32f,Color{196,163,132,255});
        }
        DrawCubeV({330.0f,1.5f,472.0f},{0.18f,3.0f,0.18f},Color{71,75,74,255});
        DrawCubeV({330.0f,2.2f,472.0f},{4.0f,1.6f,0.14f},Color{59,102,115,255});
        DrawCubeV({330.0f,2.2f,471.9f},{2.8f,0.12f,0.03f},Color{233,224,201,255});
    }
    // Municipal employment office with public entrance and a visible application counter.
    if(visible(270.0f,290.0f,65.0f)) {
        DrawCubeV({270.0f,2.1f,290.0f},{20.0f,4.2f,13.0f},Color{211,211,196,255});
        DrawCubeV({270.0f,4.35f,290.0f},{21.0f,0.22f,14.0f},Color{52,83,91,255});
        DrawCubeV({270.0f,2.25f,283.35f},{5.0f,2.6f,0.12f},Color{88,148,160,190});
        DrawCubeV({270.0f,1.05f,283.2f},{2.1f,0.15f,0.1f},Color{49,57,60,255});
        DrawCubeV({270.0f,3.8f,283.1f},{9.0f,0.38f,0.14f},Color{52,115,91,255});
        DrawCubeV({270.0f,3.82f,343.0f},{7.4f,0.08f,0.04f},Color{239,233,211,255});
        DrawCubeV({258.0f,1.0f,298.0f},{5.0f,0.18f,2.5f},Color{115,91,67,255});
        DrawCubeV({258.0f,1.5f,298.0f},{0.12f,0.85f,2.2f},Color{77,83,81,255});
        DrawCubeV({258.0f,1.0f,356.6f},{0.15f,1.0f,0.15f},Color{73,78,76,255});
        DrawCubeV({258.0f,1.0f,359.4f},{0.15f,1.0f,0.15f},Color{73,78,76,255});
        // Queue posts and a notice board outside the entrance.
        for(int q=0;q<3;++q) {
            DrawCylinder({280.0f+q*2.0f,0.55f,300.0f},0.12f,0.12f,1.1f,8,Color{72,79,80,255});
            DrawSphere({280.0f+q*2.0f,1.12f,300.0f},0.12f,Color{205,179,112,255});
        }
        DrawCubeV({284.0f,1.6f,285.0f},{0.18f,3.2f,0.18f},Color{65,73,74,255});
        DrawCubeV({284.0f,2.4f,285.0f},{3.6f,1.6f,0.15f},Color{69,105,117,255});
        DrawCubeV({284.0f,2.4f,344.9f},{2.8f,0.1f,0.03f},Color{236,226,204,255});
    }
    // Demonstration safety presence: calm uniformed city officers and a marked patrol car.
    if(visible(365.0f,520.0f,105.0f)) {
        for(int officer=0;officer<4;++officer) {
            const float x=337.0f+officer*17.0f;
            const float z=545.0f+(officer%2)*12.0f;
            DrawCylinder({x,0.92f,z},0.43f,0.36f,1.5f,8,Color{42,65,91,255});
            DrawSphere({x,1.95f,z},0.34f,Color{194,160,130,255});
            DrawCylinder({x,2.22f,z},0.36f,0.34f,0.16f,10,Color{38,59,84,255});
            DrawCubeV({x,1.12f,z-0.39f},{0.22f,0.3f,0.06f},Color{207,190,126,255});
        }
        // Clearly marked, stationary patrol vehicle with non-flashing blue roof beacons.
        const float cx=390.0f, cz=495.0f;
        DrawCubeV({cx,0.85f,cz},{8.0f,1.15f,15.0f},Color{220,224,220,255});
        DrawCubeV({cx,1.65f,cz-0.7f},{6.6f,0.85f,7.2f},Color{47,67,88,255});
        DrawCubeV({cx,1.0f,cz+4.0f},{8.1f,0.38f,3.0f},Color{36,71,112,255});
        DrawCubeV({cx,2.18f,cz-0.6f},{3.1f,0.18f,0.6f},Color{43,109,187,255});
        DrawSphere({cx-1.0f,2.22f,cz-0.6f},0.28f,Color{55,132,220,255});
        DrawSphere({cx+1.0f,2.22f,cz-0.6f},0.28f,Color{55,132,220,255});
        for(int side=-1;side<=1;side+=2) for(int axle=-1;axle<=1;axle+=2)
            DrawCylinderEx({cx+side*4.0f,0.52f,cz+axle*4.6f},{cx+side*4.0f,0.52f,cz+axle*4.6f+0.12f},0.72f,0.72f,12,Color{28,31,34,255});
    }
    // Controlled emergency-access lane: retractable bollards and a staffed checkpoint.
    if(visible(355.0f,455.0f,55.0f)) {
        DrawCubeV({355.0f,0.04f,455.0f},{26.0f,0.08f,18.0f},Color{86,89,85,255});
        for(int b=0;b<5;++b) {
            const float x=337.0f+b*9.0f;
            DrawCylinder({x,0.82f,455.0f},0.34f,0.34f,1.64f,12,Color{72,78,79,255});
            for(int stripe=0;stripe<4;++stripe)
                DrawCylinder({x,0.3f+stripe*0.34f,455.0f},0.345f,0.345f,0.12f,12,(stripe%2)?Color{219,218,204,255}:Color{48,54,56,255});
        }
        DrawCubeV({355.0f,1.8f,443.0f},{8.0f,2.2f,0.16f},Color{51,84,94,255});
        DrawCubeV({355.0f,2.2f,442.88f},{5.6f,0.12f,0.04f},Color{237,225,199,255});
        DrawCubeV({355.0f,0.95f,468.0f},{6.0f,1.9f,12.0f},Color{213,218,211,255});
        DrawCubeV({355.0f,2.0f,468.0f},{6.2f,0.22f,12.2f},Color{47,66,83,255});
        DrawCubeV({355.0f,2.3f,463.0f},{0.12f,0.4f,0.12f},Color{54,59,61,255});
    }
    // Small urban texture pass: utility cabinets, benches, litter bins and bicycle stands.
    for(int detail=0;detail<8;++detail) {
        const float z=110.0f+detail*42.0f;
        if(!visible(205.0f,z,18.0f)) continue;
        DrawCubeV({205.0f,0.82f,z},{1.25f,1.64f,0.9f},Color{88,105,108,255});
        DrawCubeV({204.98f,1.2f,z-0.47f},{0.86f,0.62f,0.035f},Color{54,65,69,255});
        DrawCubeV({215.0f,0.62f,z+8.0f},{1.1f,1.24f,1.0f},Color{62,83,72,255});
        DrawCubeV({225.0f,0.55f,z+8.0f},{3.0f,0.14f,0.9f},Color{122,91,64,255});
        for(int rack=0;rack<2;++rack) {
            DrawCylinderEx({232.0f+rack*2.0f,0.1f,z+6.0f},{232.0f+rack*2.0f,1.0f,z+6.0f},0.06f,0.06f,8,Color{80,89,91,255});
            DrawCylinderEx({232.0f+rack*2.0f,1.0f,z+6.0f},{234.0f+rack*2.0f,1.0f,z+6.0f},0.06f,0.06f,8,Color{80,89,91,255});
        }
    }
    // Portuguese coastal-town dressing: azulejo tiles, terracotta roofs, wrought-iron balconies and calçada.
    if(visible(80.0f,260.0f,420.0f)) {
        for(int building=0;building<8;++building) {
            const float x=-35.0f+building*34.0f;
            const float z=12.0f+(building%2)*475.0f;
            const Color plaster=(building%3==0)?Color{235,225,199,255}:
                ((building%3==1)?Color{220,211,183,255}:Color{197,215,205,255});
            DrawCubeV({x,5.2f,z},{28.0f,10.4f,17.0f},plaster);
            // Sloped terracotta roof represented by layered ridge and eaves.
            DrawCubeV({x,10.65f,z},{30.0f,0.65f,18.5f},Color{151,76,51,255});
            DrawCubeV({x,11.0f,z},{25.0f,0.22f,15.0f},Color{177,94,61,255});
            for(int floor=0;floor<2;++floor) for(int bay=-1;bay<=1;++bay) {
                const float wx=x+bay*8.0f, wy=3.0f+floor*4.4f;
                DrawCubeV({wx,wy,z-8.62f},{3.1f,2.7f,0.12f},Color{49,105,130,255});
                DrawCubeV({wx,wy,z-8.72f},{3.45f,0.14f,0.18f},Color{239,230,207,255});
                DrawCubeV({wx,wy-1.6f,z-9.15f},{3.8f,0.12f,1.0f},Color{53,62,64,255});
                for(int rail=-2;rail<=2;++rail)
                    DrawCylinder({wx+rail*0.68f,wy-1.15f,z-9.55f},0.035f,0.035f,0.9f,5,Color{45,53,56,255});
            }
            // Blue-and-white azulejo panels around the ground-floor entrances.
            DrawCubeV({x-9.2f,2.0f,z-8.72f},{2.4f,3.8f,0.08f},Color{36,103,151,255});
            for(int tile=0;tile<4;++tile) {
                DrawCubeV({x-9.2f,0.65f+tile*0.9f,z-8.80f},{1.85f,0.055f,0.035f},Color{224,235,230,255});
                DrawCubeV({x-10.2f,2.0f,z-8.81f+tile*0.48f},{0.055f,3.25f,0.035f},Color{224,235,230,255});
            }
            DrawCubeV({x+9.0f,2.2f,z-8.72f},{3.1f,4.2f,0.12f},Color{104,69,48,255});
        }
        // Portuguese black-and-white wave mosaic sidewalk and patterned plaza paving.
        for(int row=0;row<20;++row) for(int col=0;col<10;++col) {
            const float x=-28.0f+col*20.0f, z=72.0f+row*19.0f;
            if(visible(x,z,12.0f)) {
                const bool dark=((row+col)%4==0)||((row-col+40)%7==0);
                DrawCubeV({x,0.16f,z},{19.5f,0.045f,18.5f},
                    dark?Color{56,59,58,255}:Color{224,218,200,255});
            }
        }
        // Traditional street lanterns, ceramic pots and orange trees.
        for(int i=0;i<9;++i) {
            const float x=-48.0f+i*28.0f, z=45.0f+(i%2)*470.0f;
            DrawCylinder({x,2.1f,z},0.10f,0.10f,4.2f,8,Color{43,49,51,255});
            DrawCubeV({x,4.25f,z},{0.9f,0.55f,0.9f},Color{42,48,49,255});
            DrawSphere({x,4.8f,z},0.42f,Fade(Color{255,220,155,255},0.45f+0.5f*(1.0f-daylight)));
            DrawCylinder({x+5.0f,0.8f,z+7.0f},0.75f,0.62f,1.4f,12,Color{174,91,58,255});
            DrawCylinder({x+5.0f,2.0f,z+7.0f},0.13f,0.13f,2.0f,7,Color{105,78,51,255});
            DrawSphere({x+5.0f,3.2f,z+7.0f},1.7f,Color{60,119,63,255});
            for(int fruit=0;fruit<4;++fruit)
                DrawSphere({x+4.0f+(fruit%2)*1.1f,3.0f+(fruit/2)*0.65f,z+6.6f},0.16f,Color{232,151,39,255});
        }
        // A small heritage tram with overhead wire poles.
        const float tramX=48.0f+std::sin(time*0.12f)*24.0f;
        DrawCubeV({tramX,1.8f,310.0f},{7.2f,3.5f,20.0f},Color{225,211,174,255});
        DrawCubeV({tramX,1.7f,299.8f},{7.25f,1.25f,0.12f},Color{47,111,135,255});
        for(int win=-2;win<=2;++win)
            DrawCubeV({tramX+win*1.25f,2.4f,299.72f},{0.95f,1.25f,0.08f},Color{66,133,155,255});
        DrawCubeV({tramX,3.7f,310.0f},{0.25f,1.2f,0.25f},Color{48,52,54,255});
        DrawLine3D({tramX,4.2f,310.0f},{tramX+2.0f,8.0f,320.0f},Color{48,52,54,255});
        for(int pole=0;pole<3;++pole) {
            const float pz=250.0f+pole*75.0f;
            DrawCylinder({92.0f,4.0f,pz},0.09f,0.09f,8.0f,8,Color{64,69,69,255});
            DrawLine3D({92.0f,8.0f,pz},{tramX,4.2f,310.0f},Color{53,59,60,255});
        }
        // Portuguese wayfinding and coastal street-name plates.
        DrawCylinder({-54.0f,2.1f,65.0f},0.09f,0.09f,4.2f,8,Color{67,72,72,255});
        DrawCubeV({-54.0f,3.35f,65.0f},{5.8f,0.72f,0.14f},Color{44,101,78,255});
        DrawCubeV({-54.0f,3.36f,64.9f},{4.8f,0.08f,0.025f},Color{235,230,208,255});
    }
    // Animated speedboat in the bay, purely decorative in this map slice.
    const float boatZ=-520.0f+std::fmod(time*19.0f,1900.0f);
    const float boatX=-1430.0f+std::sin(time*0.22f)*35.0f;
    const float bob=std::sin(time*2.2f)*0.18f;
    if(visible(boatX,boatZ,40.0f)) {
    DrawCubeV({boatX,1.0f+bob,boatZ},{11.0f,1.3f,26.0f},Color{238,238,226,255});
    DrawCubeV({boatX,2.0f+bob,boatZ-2.0f},{7.0f,1.5f,9.0f},Color{47,79,98,255});
    DrawCubeV({boatX,1.0f+bob,boatZ+13.5f},{1.0f,0.08f,13.0f},Fade(WHITE,0.28f));
    DrawLine3D({boatX,0.2f,boatZ+15.0f},{boatX,0.12f,boatZ+45.0f},Fade(WHITE,0.25f));
    }
}
}
