#pragma once
#include "raylib.h"
#include <cmath>
#include <cstdint>

namespace frankfurt_life {
inline void DrawCoastalCitySlice(float time, float daylight, float viewX, float viewZ, float radius,
                                 bool drawProceduralPalms=true, bool drawProceduralHotels=true,
                                 bool drawProceduralBoat=true) {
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
    if (drawProceduralPalms) {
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
    if (drawProceduralHotels) {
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
    if (drawProceduralBoat) {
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
    // Additional coastal-city detail pass (keeps the original non-Portuguese style).
    // Street furniture, layered facade accents, utility details, landscaping and marina props.
    for (int i=0;i<18;++i) {
        const float x=-820.0f+i*92.0f;
        const float z=235.0f+std::sin(i*0.7f)*28.0f;
        DrawCubeV({x,0.12f,z},{5.4f,0.24f,2.0f},Color{105,111,113,255});
        DrawCubeV({x,0.32f,z-0.7f},{4.8f,0.12f,0.08f},Color{224,217,194,255});
        DrawCubeV({x,0.32f,z+0.7f},{4.8f,0.12f,0.08f},Color{224,217,194,255});
        DrawCylinder({x+2.0f,0.8f,z},0.12f,0.12f,1.35f,8,Color{75,82,82,255});
        DrawCubeV({x+2.0f,1.5f,z},{0.6f,0.35f,0.42f},Color{48,58,62,255});
    }
    for (int i=0;i<14;++i) {
        const float x=-760.0f+i*112.0f;
        const float z=-360.0f+(i%3)*34.0f;
        DrawCubeV({x,2.8f,z},{13.0f,5.6f,0.22f},Color{211,205,187,255});
        for(int w=0;w<4;++w) {
            const float wx=x-4.5f+w*3.0f;
            DrawCubeV({wx,3.0f,z-0.16f},{1.35f,1.8f,0.10f},Color{86,145,166,255});
            DrawCubeV({wx,3.0f,z-0.23f},{1.48f,0.10f,0.08f},Color{232,226,210,255});
            DrawCubeV({wx,3.0f,z-0.23f},{0.08f,1.95f,0.08f},Color{232,226,210,255});
        }
        DrawCubeV({x,5.75f,z},{13.4f,0.22f,0.5f},Color{184,177,160,255});
        DrawCubeV({x+5.0f,6.35f,z},{2.4f,0.18f,1.0f},Color{90,103,109,255});
        DrawCylinder({x-5.0f,6.0f,z},0.16f,0.16f,1.2f,8,Color{67,75,78,255});
    }
    for(int i=0;i<12;++i) {
        const float x=-680.0f+i*118.0f;
        const float z=510.0f+(i%2)*18.0f;
        DrawCylinder({x,0.9f,z},0.16f,0.16f,1.8f,10,Color{82,91,92,255});
        DrawCubeV({x,1.85f,z},{0.65f,0.32f,0.55f},Color{236,185,88,255});
        DrawCubeV({x+1.6f,0.35f,z},{1.4f,0.7f,0.7f},Color{60,107,117,255});
        DrawCubeV({x+1.6f,0.73f,z},{1.5f,0.08f,0.75f},Color{209,217,210,255});
    }
    for(int i=0;i<20;++i) {
        const float x=-900.0f+i*88.0f;
        const float z=690.0f+std::sin(i*0.8f)*20.0f;
        DrawCylinder({x,0.45f,z},0.42f,0.52f,0.9f,10,Color{116,100,81,255});
        DrawSphere({x,1.25f,z},0.75f,Color{50,119,82,255});
        DrawSphere({x+0.28f,1.38f,z+0.18f},0.42f,Color{69,139,92,255});
        DrawSphere({x-0.22f,1.35f,z-0.18f},0.4f,Color{62,128,86,255});
    }


    // Natural-detail pass: varied coastal planting and small beach vegetation.
    for (int patch=0; patch<34; ++patch) {
        const float z=-1450.0f+patch*91.0f;
        const float x=-1065.0f+std::sin(patch*1.91f)*54.0f;
        if (!visible(x,z,24.0f)) continue;
        const float phase=time*1.1f+patch*0.73f;
        const float height=0.65f+(patch%4)*0.19f;
        const Color leaf=(patch%3==0)?Color{76,119,67,255}:((patch%3==1)?Color{93,132,72,255}:Color{61,105,73,255});
        DrawSphere({x,0.28f,z},0.55f,Color{119,105,82,255});
        for(int blade=0;blade<5;++blade) {
            const float a=blade*1.256637f+patch*0.31f;
            const float bend=std::sin(phase+blade*0.6f)*0.16f;
            DrawCylinderEx({x,0.42f,z},{x+std::cos(a)*(0.65f+bend),height,z+std::sin(a)*(0.65f+bend)},0.105f,0.018f,6,leaf);
        }
        if(patch%4==0) DrawSphere({x+1.1f,0.12f,z+0.7f},0.24f,Color{222,197,151,255});
    }
    // Irregular shoreline rock clusters with varied sizes and tones.
    for(int group=0;group<26;++group) {
        const float z=-1490.0f+group*112.0f;
        const float x=-1215.0f+std::sin(group*2.37f)*72.0f;
        if(!visible(x,z,18.0f)) continue;
        for(int rock=0;rock<4;++rock) {
            const float a=group*0.8f+rock*1.7f;
            const float rx=x+std::cos(a)*(1.2f+rock*0.55f);
            const float rz=z+std::sin(a)*(1.0f+rock*0.48f);
            const float s=0.42f+((group+rock)%4)*0.19f;
            const Color stone=(rock%2)?Color{130,126,116,255}:Color{151,143,127,255};
            DrawSphere({rx,0.16f*s,rz},{s*1.35f,s*0.55f,s},stone);
            DrawSphere({rx-s*0.22f,0.34f*s,rz-s*0.18f},{s*0.55f,s*0.22f,s*0.52f},Color{169,159,139,255});
        }
    }
    // Facade realism: recessed window frames, balcony rails, AC units and roof equipment.
    for(int block=0;block<10;++block) {
        const float x=-735.0f+block*104.0f;
        const float z=-354.0f+(block%3)*31.0f;
        if(!visible(x,z,45.0f)) continue;
        for(int floor=0;floor<3;++floor) {
            const float y=2.0f+floor*2.0f;
            for(int bay=0;bay<3;++bay) {
                const float wx=x-4.0f+bay*4.0f;
                DrawCubeV({wx,y,z-0.18f},{2.35f,1.35f,0.12f},Color{57,104,121,255});
                DrawCubeV({wx,y,z-0.27f},{2.58f,0.12f,0.12f},Color{225,216,195,255});
                DrawCubeV({wx-1.23f,y,z-0.27f},{0.12f,1.48f,0.12f},Color{225,216,195,255});
                DrawCubeV({wx+1.23f,y,z-0.27f},{0.12f,1.48f,0.12f},Color{225,216,195,255});
                DrawLine3D({wx,y-0.6f,z-0.36f},{wx,y+0.6f,z-0.36f},Color{194,205,202,255});
            }
            if(block%2==0) {
                DrawCubeV({x,y-0.82f,z-1.1f},{9.2f,0.12f,1.6f},Color{158,151,133,255});
                DrawCubeV({x,y-0.45f,z-1.82f},{9.2f,0.08f,0.08f},Color{69,78,79,255});
                for(int rail=0;rail<5;++rail)
                    DrawLine3D({x-4.4f+rail*2.2f,y-0.8f,z-1.82f},{x-4.4f+rail*2.2f,y-0.45f,z-1.82f},Color{69,78,79,255});
            }
        }
        if(block%3==0) DrawCubeV({x+5.4f,5.3f,z-0.42f},{1.0f,0.72f,0.55f},Color{174,180,174,255});
        DrawCubeV({x-4.6f,6.1f,z},{2.2f,0.38f,1.8f},Color{119,126,122,255});
        DrawCylinder({x-4.6f,6.45f,z},0.16f,0.16f,0.38f,8,Color{77,83,82,255});
    }
    // Marina ladders, fenders and reflective navigation buoys.
    for(int slip=0;slip<5;++slip) {
        const float z=-900.0f+slip*440.0f;
        if(!visible(-1510.0f,z,42.0f)) continue;
        for(int rung=0;rung<4;++rung)
            DrawLine3D({-1538.0f,0.18f+rung*0.28f,z-0.7f},{-1538.0f,0.18f+rung*0.28f,z+0.7f},Color{192,196,185,255});
        DrawLine3D({-1538.0f,0.1f,z-0.7f},{-1538.0f,1.1f,z-0.7f},Color{192,196,185,255});
        DrawLine3D({-1538.0f,0.1f,z+0.7f},{-1538.0f,1.1f,z+0.7f},Color{192,196,185,255});
        DrawSphere({-1555.0f,0.48f,z+17.0f},0.48f,Color{228,91,69,255});
        DrawCylinderEx({-1555.0f,0.05f,z+17.0f},{-1555.0f,0.38f,z+17.0f},0.045f,0.045f,6,Color{239,230,206,255});
    }

}


}
