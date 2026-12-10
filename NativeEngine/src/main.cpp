#include "raylib.h"
#include "raymath.h"
#include "frankfurt_life/WorldEnvironment.hpp"
#include "frankfurt_life/WindSystem.hpp"
#include "frankfurt_life/VehicleDamage.hpp"
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

using namespace frankfurt_life;

static Color MixColor(Color a, Color b, float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return {
        (unsigned char)(a.r + (b.r - a.r) * t),
        (unsigned char)(a.g + (b.g - a.g) * t),
        (unsigned char)(a.b + (b.b - a.b) * t),
        255
    };
}

struct Building { Vector3 p; Vector3 size; Color color; };
static std::vector<Building> MakeDistrict(int seed, int minX, int maxX, int minZ, int maxZ, float spacing, float heightScale) {
    std::vector<Building> out;
    for (int z=minZ; z<=maxZ; z += (int)spacing) for (int x=minX; x<=maxX; x += (int)spacing) {
        const int h = (x*17 + z*31 + seed*13);
        if ((h % 7) == 0) continue;
        const float w = 18.0f + float((h*h)%25);
        const float d = 18.0f + float((h*3)%24);
        const float height = (22.0f + float((h*h*3)%150)) * heightScale;
        Color c = (seed%2) ? Color{112,119,128,255} : Color{154,146,132,255};
        if (height > 110) c = {83,94,111,255};
        out.push_back({{(float)x,height*0.5f,(float)z},{w,height,d},c});
    }
    return out;
}

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(1440, 900, "FRANKFURT LIFE - PC Prototype");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    // Loading screen: staged initialization of the first procedural city slice.
    const char* stages[] = {"Initialisiere Grafik...", "Erzeuge Strassennetz...",
        "Baue Skyline und Stadtviertel...", "Lade Umwelt und Tageszeit...", "Bereit."};
    std::vector<Building> buildings;
    for (int i=0; i<5; ++i) {
        if (i==1) buildings = MakeDistrict(3,-900,900,-900,900,75.0f,1.0f);
        if (i==2) {
            auto west = MakeDistrict(8,-1600,-1000,-600,700,95.0f,0.65f);
            buildings.insert(buildings.end(),west.begin(),west.end());
            auto east = MakeDistrict(5,1000,1650,-500,800,95.0f,0.7f);
            buildings.insert(buildings.end(),east.begin(),east.end());
        }
        BeginDrawing();
        ClearBackground({9,14,24,255});
        DrawText("FRANKFURT LIFE", 70, 90, 48, RAYWHITE);
        DrawText("OPEN-WORLD PC PROTOTYPE", 74, 148, 18, SKYBLUE);
        DrawText(stages[i], 74, 260, 22, LIGHTGRAY);
        DrawRectangle(74, 310, 520, 14, DARKGRAY);
        DrawRectangle(74, 310, 520*(i+1)/5, 14, SKYBLUE);
        DrawText(TextFormat("%d%%", (i+1)*20), 74, 342, 18, RAYWHITE);
        DrawText("Prozeduraler Stadt-Blockout | 24 x 24 km Weltziel", 74, 820, 18, GRAY);
        EndDrawing();
    }

    Camera3D camera{};
    camera.position = {0, 24, -85};
    camera.target = {0, 12, 0};
    camera.up = {0,1,0};
    camera.fovy = 68;
    camera.projection = CAMERA_PERSPECTIVE;
    DisableCursor();

    WorldEnvironment environment;
    environment.set_clock(172, 9.0);
    environment.set_time_scale(60.0);
    WeatherState weather;
    weather.type = Weather::Cloudy;
    weather.cloud_cover = 0.35;
    weather.temperature_c = 19.0;
    environment.set_weather_target(weather, 4.0);
    WindSystem wind;
    wind.set_base_wind(235.0, 3.5);
    wind.set_gust_strength(0.25);

    float worldTime = 0.0f;
    // Playable prototype vehicle. This is a first gameplay integration, not a finished car simulator.
    Vector3 carPosition{0.0f, 1.0f, -35.0f};
    float carSpeed = 0.0f;
    float carHeading = 0.0f;
    bool driving = false;
    float collisionCooldown = 0.0f;
    VehicleDamage carDamage;
    // Fictional vehicle-acquisition gameplay: abstract interaction only, no real-world instructions.
    Vector3 parkedCarPosition{34.0f, 1.0f, -35.0f};
    bool parkedCarAvailable = true;
    bool vehicleAlarmActive = false;
    bool vehicleAcquired = false;
    float alarmTimer = 0.0f;
    std::string vehicleMessage = "Nahe am geparkten Auto: E druecken";
    while (!WindowShouldClose()) {
        const float dt = GetFrameTime();
        worldTime += dt;
        if (IsKeyPressed(KEY_ESCAPE)) EnableCursor();
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && !driving) DisableCursor();
        if (IsKeyPressed(KEY_F)) {
            driving = !driving;
            if (driving) EnableCursor();
            else DisableCursor();
        }
        collisionCooldown = std::max(0.0f, collisionCooldown - dt);
        alarmTimer = std::max(0.0f, alarmTimer - dt);
        if (alarmTimer <= 0.0f) vehicleAlarmActive = false;
        if (!driving && parkedCarAvailable) {
            const float dx = camera.position.x - parkedCarPosition.x;
            const float dz = camera.position.z - parkedCarPosition.z;
            if (dx*dx + dz*dz < 100.0f && IsKeyPressed(KEY_E)) {
                // A single fictional game action; no lock bypass or real vehicle-theft procedure.
                parkedCarAvailable = false;
                vehicleAcquired = true;
                vehicleAlarmActive = true;
                alarmTimer = 18.0f;
                vehicleMessage = "Fahrzeug uebernommen - Alarm ausgeloest!";
                carPosition = parkedCarPosition;
                carHeading = 0.0f;
                carSpeed = 0.0f;
                driving = true;
                EnableCursor();
            }
        }
        if (driving) {
            const float throttle = IsKeyDown(KEY_W) ? 1.0f : 0.0f;
            const float brake = IsKeyDown(KEY_S) ? 1.0f : 0.0f;
            const float steer = (IsKeyDown(KEY_D) ? 1.0f : 0.0f) - (IsKeyDown(KEY_A) ? 1.0f : 0.0f);
            const float engineFactor = static_cast<float>(carDamage.engine_output());
            carSpeed += (throttle * 26.0f * engineFactor - brake * 38.0f - (throttle == 0.0f && brake == 0.0f ? 5.0f : 0.0f)) * dt;
            carSpeed = std::clamp(carSpeed, -12.0f, 42.0f);
            carHeading += steer * (0.75f + std::abs(carSpeed) * 0.025f) * static_cast<float>(carDamage.steering_response()) * dt;
            const Vector3 oldPosition = carPosition;
            carPosition.x += std::sin(carHeading) * carSpeed * dt;
            carPosition.z += std::cos(carHeading) * carSpeed * dt;
            // Broad-phase building collision for the prototype. Impact values are game abstractions.
            for (const auto& b : buildings) {
                const float dx = std::abs(carPosition.x - b.p.x);
                const float dz = std::abs(carPosition.z - b.p.z);
                if (dx < b.size.x * 0.5f + 2.2f && dz < b.size.z * 0.5f + 4.0f && b.p.y > 2.0f) {
                    const float impact = std::clamp(std::abs(carSpeed) / 42.0f, 0.08f, 0.85f);
                    if (collisionCooldown <= 0.0f) {
                        carDamage.apply_impact(VehicleZone::Front, impact, static_cast<std::uint32_t>(worldTime * 1000.0f));
                        collisionCooldown = 0.9f;
                    }
                    carPosition = oldPosition;
                    carSpeed *= -0.18f;
                    break;
                }
            }
            camera.target = {carPosition.x, carPosition.y + 1.0f, carPosition.z};
            camera.position = {carPosition.x - std::sin(carHeading) * 16.0f, carPosition.y + 8.0f, carPosition.z - std::cos(carHeading) * 16.0f};
            camera.up = {0,1,0};
        } else {
            UpdateCamera(&camera, CAMERA_FIRST_PERSON);
        }
        environment.update(dt);
        wind.update(dt);
        const auto env = environment.sample();

        if (IsKeyPressed(KEY_ONE)) { weather.type=Weather::Clear; weather.cloud_cover=0.05; weather.precipitation=0; weather.fog=0; environment.set_weather_target(weather,8); }
        if (IsKeyPressed(KEY_TWO)) { weather.type=Weather::Rain; weather.cloud_cover=0.9; weather.precipitation=0.75; weather.fog=0.12; environment.set_weather_target(weather,8); }
        if (IsKeyPressed(KEY_THREE)) { weather.type=Weather::Snow; weather.cloud_cover=0.85; weather.precipitation=0.65; weather.fog=0.18; weather.temperature_c=-2; environment.set_weather_target(weather,8); }
        if (IsKeyPressed(KEY_FOUR)) { weather.type=Weather::Fog; weather.cloud_cover=0.8; weather.precipitation=0; weather.fog=0.75; environment.set_weather_target(weather,8); }

        const float daylight = (float)env.daylight;
        Color sky = MixColor(Color{8,12,30,255}, Color{105,170,220,255}, daylight);
        if (env.cloud_cover > 0.6) sky = MixColor(sky, Color{90,99,112,255}, (float)env.cloud_cover*0.55f);
        BeginDrawing();
        ClearBackground(sky);
        BeginMode3D(camera);
            // Main river and banks.
            DrawCube({0,-1,0},{2400,2,170},{37,103,145,255});
            DrawCube({0,-2,100},{2400,2,35},{104,112,98,255});
            DrawCube({0,-2,-100},{2400,2,35},{104,112,98,255});
            // Roads, avenues and blocks. Local prototype streams a dense central slice.
            for (int i=-1800;i<=1800;i+=300) {
                DrawCube({(float)i,0,0},{30,0.25f,2300},{48,51,55,255});
                DrawCube({0,0,(float)i},{2300,0.25f,30},{48,51,55,255});
                for (int lane=-1;lane<=1;++lane) {
                    DrawLine3D({(float)i+lane*4,0.2f,-1100},{(float)i+lane*4,0.2f,1100},{180,175,145,255});
                    DrawLine3D({-1100,0.2f,(float)i+lane*4},{1100,0.2f,(float)i+lane*4},{180,175,145,255});
                }
            }
            for (const auto& b: buildings) {
                DrawCube(b.p,b.size,b.color);
                DrawCubeWires(b.p,b.size,Color{45,48,54,255});
                // Window bands give the blockout a readable urban scale.
                if (b.size.y > 55) for (float y=-b.size.y*0.35f; y<b.size.y*0.4f; y+=12.0f)
                    DrawCube({b.p.x,b.p.y+y,b.p.z+b.size.z*0.501f},{b.size.x*0.72f,1.1f,0.25f},{91,151,177,255});
            }
            // Simple drivable sedan blockout; glass disappears when the corresponding pane breaks.
            DrawCube({carPosition.x, carPosition.y, carPosition.z}, {4.2f,1.35f,7.2f}, Color{42,54,69,255});
            DrawCube({carPosition.x, carPosition.y+0.92f, carPosition.z-0.15f}, {3.35f,1.05f,3.55f}, Color{54,68,82,255});
            if (!carDamage.state().glass[0].broken)
                DrawCube({carPosition.x, carPosition.y+1.0f, carPosition.z+1.72f}, {2.75f,0.78f,0.08f}, Color{105,155,177,190});
            if (!carDamage.state().glass[2].broken)
                DrawCube({carPosition.x-1.72f, carPosition.y+0.95f, carPosition.z-0.15f}, {0.06f,0.72f,1.25f}, Color{105,155,177,190});
            if (!carDamage.state().glass[3].broken)
                DrawCube({carPosition.x+1.72f, carPosition.y+0.95f, carPosition.z-0.15f}, {0.06f,0.72f,1.25f}, Color{105,155,177,190});
            // Damage becomes visible as darkened body panels after repeated impacts.
            if (carDamage.state().zones[static_cast<std::size_t>(VehicleZone::Front)].deformation > 0.02)
                DrawCube({carPosition.x, carPosition.y-0.05f, carPosition.z+3.62f}, {3.5f,0.35f,0.22f}, Color{35,35,39,255});
            // Landmark tower cluster.
            for (int i=0;i<9;++i) {
                float x=-180.0f+i*45.0f;
                float h=180.0f+float((i*47)%130);
                DrawCube({x,h*0.5f,220},{28,h,28},{91,105,126,255});
                DrawCubeWires({x,h*0.5f,220},{28,h,28},{48,55,66,255});
            }
            // Simple rain/snow particles as an initial visible weather pass.
            if (env.rain_intensity>0.02 || env.snow_intensity>0.02) {
                for (int i=0;i<260;++i) {
                    float x=std::fmod(i*37.7f+worldTime*17.0f,500.0f)-250.0f;
                    float z=std::fmod(i*19.3f+worldTime*31.0f,500.0f)-250.0f;
                    float y=std::fmod(i*11.1f-worldTime*(env.snow_intensity>0.02?12.0f:90.0f),180.0f);
                    if (y<0) y+=180.0f;
                    if (env.snow_intensity>0.02) DrawSphere({x,y,z},0.7f,WHITE);
                    else DrawLine3D({x,y,z},{x-1.0f,y-5.0f,z},Color{190,210,230,180});
                }
            }
            DrawGrid(100,20.0f);
        EndMode3D();
        DrawRectangle(18,18,390,116,Color{0,0,0,155});
        DrawText("FRANKFURT LIFE",32,30,22,RAYWHITE);
        DrawText(TextFormat("Zeit: %02d:%02d | Tag %d", (int)env.local_hour,(int)((env.local_hour-(int)env.local_hour)*60),env.day_of_year),32,60,17,LIGHTGRAY);
        DrawText(TextFormat("Wind: %.1f m/s | Wolken: %.0f%%",env.wind_mps,env.cloud_cover*100),32,84,17,LIGHTGRAY);
        if (driving) {
            DrawText(TextFormat("FAHRZEUG | Tempo: %.0f km/h", std::abs(carSpeed) * 3.6f), 32, 112, 15, SKYBLUE);
            DrawText(TextFormat("Motor %.0f%% | Frontschaden %.0f%% | Scheibe: %s", carDamage.state().engine_health*100.0, carDamage.state().zones[0].deformation*100.0, carDamage.state().glass[0].broken ? "beschaedigt" : "intakt"), 32, 134, 14, LIGHTGRAY);
            DrawText("W/S Gas/Bremse  A/D Lenken  F Aussteigen", 32, 156, 14, SKYBLUE);
        } else {
            DrawText("1 Klar  2 Regen  3 Schnee  4 Nebel | WASD bewegen | F Fahrzeug",32,112,14,SKYBLUE);
        }
        if (vehicleAcquired) {
            DrawRectangle(18, GetScreenHeight()-76, 520, 48, Color{0,0,0,165});
            DrawText(vehicleMessage.c_str(), 30, GetScreenHeight()-62, 16, RAYWHITE);
            if (vehicleAlarmActive) DrawText("FAHRZEUGALARM - fiktive Spielwelt", 30, GetScreenHeight()-94, 15, ORANGE);
        } else if (parkedCarAvailable) {
            const float dx = camera.position.x - parkedCarPosition.x;
            const float dz = camera.position.z - parkedCarPosition.z;
            if (!driving && dx*dx + dz*dz < 100.0f)
                DrawText("E: Geparktes Fahrzeug uebernehmen (Spielaktion)", 32, GetScreenHeight()-42, 16, SKYBLUE);
        }
        DrawFPS(GetScreenWidth()-90,20);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
