#pragma once

// Coastal city detail pack for the raylib prototype.
// Procedural meshes are visual stand-ins. They are not imported production assets.

#include "raylib.h"
#include <algorithm>
#include <cmath>

namespace frankfurt_life::coastal_detail {

inline void Box(Vector3 p, Vector3 s, Color c) { DrawCubeV(p, s, c); }

inline void DrawTree(float x, float z, float scale = 1.0f) {
    DrawCylinder({x, 2.2f * scale, z}, 0.32f * scale, 0.22f * scale,
                 4.4f * scale, 8, Color{105, 75, 48, 255});
    DrawSphere({x, 5.0f * scale, z}, 2.0f * scale, Color{48, 103, 63, 255});
    DrawSphere({x - 1.0f * scale, 4.7f * scale, z + 0.4f * scale},
               1.35f * scale, Color{57, 121, 71, 255});
    DrawSphere({x + 0.9f * scale, 5.1f * scale, z - 0.3f * scale},
               1.25f * scale, Color{66, 132, 77, 255});
    Box({x, 0.16f, z}, {2.3f * scale, 0.32f * scale, 2.3f * scale},
        Color{105, 88, 65, 255});
}

inline void DrawStreetLamp(float x, float z, float night) {
    DrawCylinder({x, 4.1f, z}, 0.12f, 0.09f, 8.2f, 8, Color{54, 60, 65, 255});
    DrawCylinderEx({x, 8.0f, z}, {x + 1.0f, 8.6f, z}, 0.09f, 0.07f, 8,
                   Color{54, 60, 65, 255});
    DrawSphere({x + 1.0f, 8.55f, z}, 0.32f, Color{255, 226, 174, 255});
    if (night > 0.01f)
        DrawSphere({x + 1.0f, 8.35f, z}, 1.25f,
                   Color{255, 196, 118, static_cast<unsigned char>(night * 36.0f)});
}

inline void DrawBench(float x, float z) {
    Box({x, 0.72f, z}, {3.0f, 0.18f, 0.72f}, Color{126, 87, 53, 255});
    Box({x, 1.05f, z - 0.28f}, {3.0f, 0.75f, 0.16f}, Color{126, 87, 53, 255});
    for (float dx : {-1.15f, 1.15f}) {
        Box({x + dx, 0.38f, z}, {0.14f, 0.72f, 0.62f}, Color{65, 69, 72, 255});
    }
}

inline void DrawRoadsideKit(float x, float z, float night) {
    // Drain cover, curb, tactile paving, bin, bollards and signal cabinet.
    Box({x, 0.12f, z}, {18.0f, 0.24f, 1.0f}, Color{119, 121, 119, 255});
    Box({x, 0.18f, z + 1.0f}, {18.0f, 0.18f, 0.28f}, Color{189, 180, 160, 255});
    Box({x - 5.5f, 0.27f, z + 1.4f}, {1.8f, 0.12f, 0.8f}, Color{224, 192, 91, 255});
    Box({x + 5.5f, 0.75f, z + 2.1f}, {0.85f, 1.5f, 0.85f}, Color{63, 91, 78, 255});
    for (int i = 0; i < 3; ++i) {
        const float bx = x - 2.0f + i * 2.0f;
        DrawCylinder({bx, 0.65f, z + 2.2f}, 0.14f, 0.14f, 1.3f, 8,
                     Color{58, 65, 69, 255});
        Box({bx, 1.0f, z + 2.2f}, {0.28f, 0.16f, 0.3f}, Color{223, 167, 65, 255});
    }
    DrawStreetLamp(x + 8.0f, z + 1.5f, night);
}

inline void DrawExcavator(float x, float z, float time, bool tracks = true) {
    // Detailed generic tracked excavator silhouette: undercarriage, rollers,
    // counterweight, glazed cab, boom, hydraulic cylinders, stick and bucket.
    const Color yellow{219, 157, 43, 255};
    const Color dark{42, 48, 51, 255};
    const float sway = std::sin(time * 0.7f) * 0.05f;
    if (tracks) {
        for (float side : {-1.0f, 1.0f}) {
            Box({x + side * 1.05f, 0.62f, z}, {0.48f, 0.9f, 4.6f}, dark);
            for (int r = 0; r < 5; ++r)
                DrawCylinder({x + side * 1.31f, 0.55f, z - 1.65f + r * 0.82f},
                             0.24f, 0.24f, 0.18f, 12, Color{103, 108, 108, 255});
        }
    } else {
        for (float side : {-1.0f, 1.0f})
            for (float axle : {-1.35f, 1.35f})
                DrawCylinder({x + side * 1.05f, 0.7f, z + axle}, 0.48f, 0.48f,
                             0.32f, 16, dark);
    }
    Box({x, 1.35f, z + 0.35f}, {2.15f, 1.0f, 2.4f}, yellow);
    DrawCylinder({x, 1.9f, z + 0.15f}, 0.85f, 0.85f, 0.22f, 16,
                 Color{61, 66, 68, 255});
    Box({x - 0.45f, 2.35f, z - 0.7f}, {1.25f, 1.55f, 1.5f},
        Color{65, 104, 119, 255});
    Box({x - 0.45f, 3.15f, z - 0.7f}, {1.28f, 0.12f, 1.55f},
        Color{49, 56, 61, 255});
    // Boom and stick move slowly as an idle work animation.
    const Vector3 pivot{x + 0.45f, 2.2f, z - 0.25f};
    const Vector3 elbow{x + 1.25f + sway, 4.1f, z - 1.9f};
    const Vector3 wrist{x + 1.75f + sway, 2.7f, z - 3.15f};
    DrawCylinderEx(pivot, elbow, 0.42f, 0.34f, 10, yellow);
    DrawCylinderEx(elbow, wrist, 0.30f, 0.22f, 10, yellow);
    DrawCylinderEx({pivot.x - 0.25f, pivot.y + 0.2f, pivot.z},
                   {elbow.x - 0.25f, elbow.y - 0.35f, elbow.z},
                   0.10f, 0.10f, 8, Color{85, 91, 92, 255});
    DrawCylinderEx({elbow.x, elbow.y - 0.1f, elbow.z},
                   {wrist.x, wrist.y + 0.2f, wrist.z},
                   0.085f, 0.07f, 8, Color{91, 98, 99, 255});
    DrawCylinderEx(wrist, {wrist.x + 0.3f, wrist.y - 0.75f, wrist.z - 0.45f},
                   0.22f, 0.13f, 8, dark);
    Box({x, 0.1f, z + 0.1f}, {5.4f, 0.2f, 6.8f}, Color{145, 117, 80, 255});
}

inline void DrawDumpTrailer(float x, float z, float time) {
    const Color metal{73, 82, 88, 255};
    const Color orange{197, 119, 39, 255};
    // Tandem axle dump trailer with drawbar, chassis, side panels and tailgate.
    Box({x, 1.2f, z}, {3.0f, 0.32f, 5.2f}, metal);
    Box({x, 2.05f, z}, {2.85f, 1.45f, 4.7f}, orange);
    Box({x, 2.8f, z}, {2.9f, 0.18f, 4.8f}, Color{100, 91, 76, 255});
    Box({x, 1.7f, z - 2.38f}, {2.9f, 1.5f, 0.16f}, Color{169, 105, 42, 255});
    Box({x, 0.95f, z + 3.15f}, {0.28f, 0.25f, 2.2f}, metal);
    for (float side : {-1.0f, 1.0f}) {
        for (float axle : {-1.25f, 0.9f}) {
            DrawCylinder({x + side * 1.62f, 0.78f, z + axle}, 0.55f, 0.55f,
                         0.34f, 16, Color{35, 38, 41, 255});
            DrawCylinder({x + side * 1.82f, 0.78f, z + axle}, 0.24f, 0.24f,
                         0.08f, 16, Color{153, 158, 158, 255});
        }
    }
    // A restrained suspension bounce makes it feel less static.
    const float bounce = std::sin(time * 2.0f) * 0.025f;
    Box({x, 0.42f + bounce, z + 0.9f}, {1.1f, 0.16f, 0.3f}, metal);
}

inline void DrawConstructionTruck(float x, float z, float time) {
    const Color yellow{218, 151, 38, 255};
    Box({x, 1.15f, z}, {3.0f, 1.5f, 5.8f}, yellow);
    Box({x, 2.05f, z - 1.65f}, {2.7f, 1.7f, 2.0f}, Color{69, 105, 124, 255});
    Box({x, 2.95f, z + 0.35f}, {2.85f, 0.18f, 3.0f}, Color{73, 79, 81, 255});
    for (float side : {-1.0f, 1.0f})
        for (float axle : {-1.9f, 1.9f}) {
            DrawCylinder({x + side * 1.58f, 0.75f, z + axle}, 0.58f, 0.58f,
                         0.34f, 16, Color{35, 38, 40, 255});
            DrawCylinder({x + side * 1.78f, 0.75f, z + axle}, 0.24f, 0.24f,
                         0.08f, 16, Color{158, 160, 157, 255});
        }
    DrawDumpTrailer(x, z + 7.4f + std::sin(time * 0.8f) * 0.08f, time);
}

inline void DrawConstructionYard(float time, float night) {
    // Worksite dressing: soil, fencing, cones, barriers, material stacks,
    // a tracked excavator, dump truck/trailer and a mobile work light.
    Box({0.0f, -0.02f, 0.0f}, {78.0f, 0.2f, 62.0f}, Color{137, 119, 91, 255});
    for (int i = 0; i < 11; ++i) {
        const float x = -34.0f + i * 6.8f;
        Box({x, 0.85f, -29.0f}, {5.8f, 1.7f, 0.45f}, Color{225, 133, 39, 255});
        Box({x, 0.85f, 29.0f}, {5.8f, 1.7f, 0.45f}, Color{225, 133, 39, 255});
    }
    for (int i = 0; i < 8; ++i) {
        const float x = -31.0f + i * 8.8f;
        DrawCylinder({x, 0.8f, -22.0f}, 0.25f, 0.25f, 1.6f, 8,
                     Color{231, 112, 38, 255});
        Box({x, 1.35f, -22.0f}, {0.42f, 0.2f, 0.42f}, Color{244, 216, 152, 255});
    }
    DrawExcavator(-12.0f, 0.0f, time, true);
    DrawConstructionTruck(18.0f, -8.0f, time);
    Box({-27.0f, 0.65f, 14.0f}, {7.0f, 1.3f, 4.0f}, Color{162, 151, 127, 255});
    Box({-27.0f, 1.45f, 14.0f}, {7.0f, 0.25f, 4.0f}, Color{179, 169, 146, 255});
    Box({-15.0f, 0.7f, 17.0f}, {5.0f, 1.4f, 3.0f}, Color{93, 104, 105, 255});
    DrawStreetLamp(32.0f, 18.0f, night);
}

inline void DrawBlock(float centerX, float centerZ, int seed, float night) {
    const float width = 32.0f + (seed % 3) * 5.0f;
    const float depth = 26.0f + (seed % 4) * 4.0f;
    const float height = 22.0f + (seed % 7) * 8.0f;
    const Color walls[] = {
        Color{190, 174, 151, 255}, Color{133, 151, 158, 255},
        Color{173, 180, 172, 255}, Color{147, 132, 119, 255}
    };
    Box({centerX, height * 0.5f, centerZ}, {width, height, depth}, walls[seed % 4]);
    Box({centerX, height + 0.35f, centerZ}, {width + 0.7f, 0.7f, depth + 0.7f},
        Color{76, 84, 89, 255});
    const int floors = static_cast<int>(height / 4.2f);
    const int bays = static_cast<int>(width / 4.0f);
    for (int floor = 0; floor < floors; ++floor) {
        for (int bay = 0; bay < bays; ++bay) {
            const float wx = centerX - width * 0.5f + 2.2f + bay * 4.0f;
            const float wy = 3.0f + floor * 4.2f;
            const bool lit = ((seed + floor * 3 + bay * 5) % 4) == 0;
            const Color glass = lit
                ? Color{255, 211, 151, static_cast<unsigned char>(80 + night * 150.0f)}
                : Color{61, 105, 128, 210};
            Box({wx, wy, centerZ - depth * 0.5f - 0.08f}, {2.2f, 2.4f, 0.12f}, glass);
        }
    }
    // Shopfront awning and ground-level doors.
    Box({centerX, 2.8f, centerZ - depth * 0.5f - 0.45f},
        {width * 0.72f, 0.35f, 0.9f}, Color{185, 102, 69, 255});
    Box({centerX + width * 0.28f, 1.6f, centerZ - depth * 0.5f - 0.14f},
        {2.2f, 3.2f, 0.12f}, Color{57, 94, 110, 255});
}

inline void DrawLargeStreetGrid(float time, float night, int blocksPerSide = 7) {
    // A scalable procedural downtown grid. Coordinates are deliberately broad;
    // call from the main renderer with camera-distance culling in production.
    const float spacing = 150.0f;
    for (int gx = -blocksPerSide; gx <= blocksPerSide; ++gx) {
        const float x = gx * spacing;
        Box({x, -0.18f, 0.0f}, {22.0f, 0.35f, spacing * (blocksPerSide * 2 + 1)},
            Color{52, 57, 61, 255});
        Box({x - 12.0f, 0.02f, 0.0f}, {2.0f, 0.3f, spacing * (blocksPerSide * 2 + 1)},
            Color{158, 154, 142, 255});
        Box({x + 12.0f, 0.02f, 0.0f}, {2.0f, 0.3f, spacing * (blocksPerSide * 2 + 1)},
            Color{158, 154, 142, 255});
        for (int gz = -blocksPerSide; gz <= blocksPerSide; ++gz) {
            const float z = gz * spacing;
            Box({0.0f, -0.18f, z}, {spacing * (blocksPerSide * 2 + 1), 0.35f, 22.0f},
                Color{52, 57, 61, 255});
            Box({0.0f, 0.02f, z - 12.0f},
                {spacing * (blocksPerSide * 2 + 1), 0.3f, 2.0f}, Color{158, 154, 142, 255});
            if ((gx + gz) % 2 == 0)
                DrawBlock(x + 68.0f, z + 68.0f, (gx * 13 + gz * 7 + 1000) % 4, night);
        }
        // Regular street trees, benches and lamps add readable scale.
        for (int k = -blocksPerSide; k <= blocksPerSide; ++k) {
            const float z = k * spacing + 45.0f;
            DrawTree(x + 20.0f, z, 0.8f + ((gx + k) & 1) * 0.12f);
            DrawBench(x + 28.0f, z + 7.0f);
            DrawStreetLamp(x - 20.0f, z, night);
        }
    }
    (void)time;
}

} // namespace frankfurt_life::coastal_detail
