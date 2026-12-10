#pragma once

// Procedural coastal-city art pass for the raylib native prototype.
// This module is intentionally self-contained and uses only raylib primitives.
// It is a visual blockout, not a substitute for imported production meshes.

#include "raylib.h"
#include <algorithm>
#include <cmath>

namespace frankfurt_life::coastal {

inline Color Alpha(Color c, float a) {
    c.a = static_cast<unsigned char>(std::clamp(a, 0.0f, 1.0f) * 255.0f);
    return c;
}

inline void DrawPalm(float x, float z, float phase) {
    DrawCylinder({x, 4.0f, z}, 0.48f, 0.28f, 8.0f, 8, Color{116, 83, 54, 255});
    DrawCylinderEx({x, 7.0f, z}, {x + 0.65f, 11.0f, z + 0.15f}, 0.27f, 0.16f, 8, Color{116, 83, 54, 255});
    const Vector3 crown{x + 0.65f, 11.0f, z + 0.15f};
    for (int leaf = 0; leaf < 7; ++leaf) {
        const float a = leaf * 0.8975979f + phase * 0.10f;
        const Vector3 tip{crown.x + std::cos(a) * 5.0f, crown.y - 0.9f + std::sin(a * 2.0f) * 0.55f,
                          crown.z + std::sin(a) * 5.0f};
        DrawCylinderEx(crown, tip, 0.20f, 0.035f, 6, Color{48, 119, 70, 255});
    }
    DrawSphere(crown, 0.62f, Color{56, 125, 73, 255});
}

inline void DrawBoat(float x, float z, float time, Color hull) {
    const float bob = std::sin(time * 1.8f + x * 0.03f) * 0.18f;
    DrawCubeV({x, 1.3f + bob, z}, {5.2f, 1.0f, 12.0f}, hull);
    DrawCubeV({x, 2.05f + bob, z - 0.5f}, {3.8f, 1.0f, 5.4f}, Color{226, 225, 211, 255});
    DrawCubeV({x, 2.65f + bob, z - 0.9f}, {3.0f, 0.65f, 2.6f}, Color{64, 105, 127, 210});
    DrawCubeV({x, 1.8f + bob, z + 5.7f}, {1.0f, 0.45f, 1.0f}, Color{48, 52, 57, 255});
    DrawSphere({x - 1.2f, 2.1f + bob, z - 6.0f}, 0.13f, Color{255, 242, 188, 255});
    DrawSphere({x + 1.2f, 2.1f + bob, z - 6.0f}, 0.13f, Color{255, 242, 188, 255});
    // Soft stylized wake ribbons; their position animates with the boat.
    for (int w = 0; w < 4; ++w) {
        const float spread = 3.2f + w * 1.15f;
        DrawLine3D({x - spread, 0.16f, z + 7.0f + w * 2.2f},
                   {x + spread, 0.16f, z + 7.0f + w * 2.2f}, Alpha(Color{205, 231, 231, 255}, 0.34f - w * 0.055f));
    }
}

inline void DrawConstructionSite(float time, float daylight) {
    const float stage = std::fmod(std::max(0.0f, time) / 180.0f, 6.0f);
    const int phase = static_cast<int>(stage);
    const float phaseBlend = stage - phase;
    const Color fence{225, 139, 43, 255};
    DrawCubeV({245.0f, 0.65f, 165.0f}, {82.0f, 1.3f, 1.0f}, fence);
    DrawCubeV({245.0f, 0.65f, 235.0f}, {82.0f, 1.3f, 1.0f}, fence);
    DrawCubeV({205.0f, 0.65f, 200.0f}, {1.0f, 1.3f, 70.0f}, fence);
    DrawCubeV({285.0f, 0.65f, 200.0f}, {1.0f, 1.3f, 70.0f}, fence);
    DrawCubeV({245.0f, 0.1f, 200.0f}, {76.0f, 0.2f, 64.0f}, Color{125, 111, 91, 255});
    // Foundation and structure appear in successive project stages.
    if (phase >= 1) DrawCubeV({245.0f, 1.0f, 200.0f}, {42.0f, 1.6f, 34.0f}, Color{135, 139, 137, 255});
    if (phase >= 2) {
        const float h = 5.0f + phaseBlend * 3.0f;
        for (int x = -1; x <= 1; ++x) for (int z = -1; z <= 1; ++z)
            DrawCubeV({245.0f + x * 18.0f, 1.8f + h * 0.5f, 200.0f + z * 14.0f},
                      {1.2f, h, 1.2f}, Color{161, 164, 159, 255});
    }
    if (phase >= 3) {
        const float h = 12.0f + phaseBlend * 10.0f;
        DrawCubeV({245.0f, 2.0f + h * 0.5f, 200.0f}, {39.0f, h, 31.0f}, Color{181, 177, 164, 255});
        for (int floor = 1; floor < 4; ++floor)
            DrawCubeV({245.0f, 2.0f + floor * 5.0f, 216.0f}, {39.0f, 0.35f, 0.35f}, Color{87, 100, 107, 255});
    }
    if (phase >= 4) {
        DrawCubeV({245.0f, 27.0f, 200.0f}, {39.0f, 2.0f, 31.0f}, Color{82, 105, 119, 255});
        DrawCubeV({225.0f, 13.0f, 216.0f}, {0.4f, 23.0f, 0.4f}, Color{208, 126, 48, 255});
        DrawCubeV({265.0f, 13.0f, 216.0f}, {0.4f, 23.0f, 0.4f}, Color{208, 126, 48, 255});
    }
    if (phase == 5) {
        DrawCubeV({245.0f, 15.0f, 200.0f}, {39.0f, 28.0f, 31.0f}, Color{190, 195, 190, 255});
        for (int floor = 0; floor < 4; ++floor)
            for (int bay = 0; bay < 5; ++bay)
                DrawCubeV({230.0f + bay * 7.5f, 5.0f + floor * 6.0f, 215.7f},
                          {3.4f, 3.0f, 0.12f}, Color{65, 127, 151, 255});
    }
    // Rotating crane jib and a small moving construction vehicle.
    const float a = time * 0.18f;
    DrawCubeV({245.0f, 34.0f, 200.0f}, {2.0f, 2.0f, 2.0f}, Color{225, 177, 53, 255});
    DrawCubeV({245.0f + std::cos(a) * 20.0f, 34.0f, 200.0f + std::sin(a) * 20.0f},
              {42.0f, 0.8f, 1.1f}, Color{231, 181, 56, 255});
    DrawCubeV({245.0f + std::cos(a) * 34.0f, 25.0f, 200.0f + std::sin(a) * 34.0f},
              {0.22f, 18.0f, 0.22f}, Color{60, 65, 68, 255});
    const float truckX = 220.0f + std::sin(time * 0.22f) * 12.0f;
    DrawCubeV({truckX, 1.0f, 150.0f}, {4.0f, 1.8f, 6.0f}, Color{205, 151, 43, 255});
    DrawCubeV({truckX, 2.15f, 148.0f}, {3.2f, 1.0f, 2.5f}, Color{81, 119, 139, 255});
    const float dust = 0.12f + 0.08f * std::sin(time * 3.0f);
    DrawSphere({truckX - 2.5f, 1.0f, 154.0f}, 0.8f, Alpha(Color{181, 165, 139, 255}, dust * daylight));
}

inline void DrawCoastalDistrict(float time, float daylight, float viewDistance) {
    // Water, sand, promenade and boardwalk form the new coastal identity.
    DrawCubeV({0.0f, -1.5f, 520.0f}, {4200.0f, 2.0f, 1500.0f}, Color{31, 119, 157, 255});
    DrawCubeV({0.0f, -0.5f, -240.0f}, {4200.0f, 1.0f, 230.0f}, Color{218, 194, 145, 255});
    DrawCubeV({0.0f, 0.0f, -95.0f}, {4200.0f, 0.8f, 38.0f}, Color{158, 117, 82, 255});
    DrawCubeV({0.0f, 0.05f, -55.0f}, {4200.0f, 0.35f, 12.0f}, Color{213, 203, 178, 255});
    for (int wave = 0; wave < 36; ++wave) {
        const float x = -1900.0f + wave * 108.0f;
        const float z = 245.0f + std::fmod(time * 5.0f + wave * 41.0f, 430.0f);
        DrawLine3D({x, -0.25f, z}, {x + 42.0f, -0.25f, z + 2.0f},
                   Alpha(Color{210, 235, 239, 255}, 0.28f));
    }
    for (int p = -1800; p <= 1800; p += 180) {
        if (std::abs(p) > viewDistance) continue;
        DrawPalm(static_cast<float>(p), -74.0f, time + p);
        DrawCubeV({static_cast<float>(p), 0.8f, -36.0f}, {2.2f, 1.6f, 1.2f}, Color{52, 76, 69, 255});
        DrawCubeV({static_cast<float>(p), 1.7f, -36.0f}, {2.8f, 0.18f, 1.7f}, Color{210, 179, 126, 255});
        DrawCubeV({static_cast<float>(p), 0.45f, -10.0f}, {5.0f, 0.9f, 1.0f}, Color{79, 83, 87, 255});
    }
    // Marina piers and original generic boats.
    for (int pier = -1; pier <= 1; ++pier) {
        const float x = pier * 75.0f;
        DrawCubeV({x, 0.2f, 185.0f}, {13.0f, 0.8f, 190.0f}, Color{126, 105, 79, 255});
        for (int post = 0; post < 8; ++post)
            DrawCylinder({x - 5.0f, -1.0f, 105.0f + post * 23.0f}, 0.35f, 0.35f, 4.0f, 8, Color{89, 72, 56, 255});
    }
    DrawBoat(-75.0f, 300.0f + std::sin(time * 0.12f) * 18.0f, time, Color{32, 54, 76, 255});
    DrawBoat(75.0f, 405.0f + std::cos(time * 0.10f) * 22.0f, time + 1.0f, Color{185, 185, 177, 255});
    // Distant hotel/downtown skyline with warm windows and a few neon accents.
    for (int i = 0; i < 27; ++i) {
        const float x = -1200.0f + i * 92.0f;
        const float h = 65.0f + (i * 47 % 190);
        const float w = 48.0f + (i * 13 % 25);
        const Color facade = (i % 3 == 0) ? Color{83, 103, 119, 255} :
                             ((i % 3 == 1) ? Color{184, 155, 125, 255} : Color{92, 113, 127, 255});
        DrawCubeV({x, h * 0.5f, -430.0f}, {w, h, 48.0f}, facade);
        for (int floor = 0; floor < static_cast<int>(h / 12.0f); ++floor)
            for (int bay = 0; bay < 3; ++bay)
                DrawCubeV({x - 13.0f + bay * 13.0f, 7.0f + floor * 12.0f, -405.0f},
                          {5.0f, 4.0f, 0.12f},
                          Alpha(Color{255, 202, 128, 255}, 0.35f + (1.0f - daylight) * 0.55f));
    }
    // Boardwalk lamps, pools of warm light and neon hotel signage.
    for (int i = -10; i <= 10; ++i) {
        const float x = i * 165.0f;
        DrawCylinder({x, 5.0f, -20.0f}, 0.16f, 0.12f, 10.0f, 8, Color{52, 58, 64, 255});
        DrawSphere({x, 10.0f, -20.0f}, 0.55f, Color{255, 223, 163, 255});
        const float glow = (1.0f - daylight) * 0.18f;
        DrawSphere({x, 9.5f, -20.0f}, 2.0f, Alpha(Color{255, 195, 121, 255}, glow));
    }
    DrawCubeV({0.0f, 24.0f, -475.0f}, {92.0f, 4.0f, 1.0f}, Color{28, 29, 42, 255});
    DrawCubeV({0.0f, 24.0f, -474.0f}, {78.0f, 2.0f, 0.5f},
              Alpha(Color{247, 82, 161, 255}, 0.35f + (1.0f - daylight) * 0.65f));
    DrawConstructionSite(time, daylight);
}

} // namespace frankfurt_life::coastal
