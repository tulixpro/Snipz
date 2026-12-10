#include "raylib.h"
#include "raymath.h"
#include "frankfurt_life/WorldEnvironment.hpp"
#include "frankfurt_life/WindSystem.hpp"
#include "frankfurt_life/VehicleDamage.hpp"
#include "frankfurt_life/RenderQuality.hpp"
#include "frankfurt_life/PhoneSocialSystem.hpp"
#include "frankfurt_life/CoastalCityMap.hpp"
#include "frankfurt_life/WorldExpansion.hpp"
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

using namespace frankfurt_life;

static float Smooth01(float t) { t = std::clamp(t, 0.0f, 1.0f); return t*t*(3.0f-2.0f*t); }

static const char* CurrencyCode(int mode) {
    static const char* codes[] = {"EUR", "USD", "GBP", "CHF"};
    return codes[std::clamp(mode, 0, 3)];
}
static double CurrencyRate(int mode) {
    // Display-only conversion rates for the fictional game wallet; gameplay values remain in base credits.
    static const double rates[] = {1.00, 1.08, 0.86, 0.95};
    return rates[std::clamp(mode, 0, 3)];
}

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
struct SandFootprint { Vector3 p; float heading; };
static void DrawBeachKids(float time, float viewX, float viewZ) {
    const float dx=-1050.0f-viewX, dz=280.0f-viewZ;
    if(dx*dx+dz*dz>950.0f*950.0f) return;
    const Vector3 kids[2] = {{-1090.0f,0.0f,270.0f},{-1018.0f,0.0f,292.0f}};
    const Color shirts[2] = {{74,151,204,255},{224,133,91,255}};
    for (int i=0;i<2;++i) {
        const float phase=time*2.8f+i*1.7f;
        const Vector3 p=kids[i];
        DrawSphere({p.x,p.y+1.05f,p.z},0.34f,Color{224,183,145,255});
        DrawSphere({p.x,p.y+1.42f,p.z},0.27f,Color{91,64,43,255});
        DrawCubeV({p.x,p.y+0.58f,p.z},{0.62f,0.72f,0.36f},shirts[i]);
        DrawCylinderEx({p.x-0.18f,p.y+0.78f,p.z},{p.x-0.36f,p.y+0.48f+std::sin(phase)*0.12f,p.z+0.12f},0.09f,0.07f,6,Color{224,183,145,255});
        DrawCylinderEx({p.x+0.18f,p.y+0.78f,p.z},{p.x+0.35f,p.y+0.48f+std::cos(phase)*0.12f,p.z+0.12f},0.09f,0.07f,6,Color{224,183,145,255});
        DrawCylinderEx({p.x-0.15f,p.y+0.25f,p.z},{p.x-0.17f,p.y+0.04f,p.z+0.05f},0.10f,0.08f,6,Color{64,75,91,255});
        DrawCylinderEx({p.x+0.15f,p.y+0.25f,p.z},{p.x+0.17f,p.y+0.04f,p.z+0.05f},0.10f,0.08f,6,Color{64,75,91,255});
    }
    DrawCylinder({-1055.0f,0.34f,318.0f},0.72f,0.82f,0.68f,8,Color{190,161,116,255});
    DrawCylinder({-1055.0f,0.86f,318.0f},0.43f,0.43f,0.42f,8,Color{207,179,133,255});
    DrawCylinder({-1080.0f,0.22f,322.0f},0.48f,0.58f,0.42f,8,Color{198,169,125,255});
    DrawCubeV({-1055.0f,1.42f,318.0f},{0.08f,0.75f,0.08f},Color{89,78,64,255});
    DrawTriangle3D({-1055.0f,1.78f,318.0f},{-1055.0f,1.48f,318.0f},{-1054.35f,1.62f,318.0f},Color{235,105,82,255});
}
static std::uint32_t CityHash(int x, int z, int seed) {
    std::uint32_t h = static_cast<std::uint32_t>(x) * 0x8da6b343u;
    h ^= static_cast<std::uint32_t>(z) * 0xd8163841u;
    h ^= static_cast<std::uint32_t>(seed) * 0xcb1ab31fu;
    h ^= h >> 13; h *= 0x85ebca6bu; h ^= h >> 16;
    return h;
}

static std::vector<Building> MakeDistrict(int seed, int minX, int maxX, int minZ, int maxZ, float spacing, float heightScale) {
    std::vector<Building> out;
    const int step = std::max(1, static_cast<int>(spacing));
    for (int z=minZ; z<=maxZ; z += step) for (int x=minX; x<=maxX; x += step) {
        const std::uint32_t h = CityHash(x,z,seed);
        if ((h % 9u) == 0u) continue; // leave courtyards, pocket parks and small squares
        const float w = 19.0f + static_cast<float>((h >> 3) % 23u);
        const float d = 19.0f + static_cast<float>((h >> 9) % 22u);
        const float height = (24.0f + static_cast<float>((h >> 15) % 155u)) * heightScale;
        Color c = (seed%2) ? Color{112,119,128,255} : Color{154,146,132,255};
        if (height > 110) c = {83,94,111,255};
        if (((h >> 23) % 5u) == 0u) c = {177,166,146,255};
        out.push_back({{static_cast<float>(x),height*0.5f,static_cast<float>(z)},{w,height,d},c});
    }
    return out;
}

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(1440, 900, "FRANKFURT LIFE - PC Prototype");
    SetTargetFPS(60);
    SetWindowMinSize(960, 600);
    SetExitKey(KEY_NULL);

    // Native OpenGL post-processing pass (no Unreal Engine dependency).
    RenderTexture2D postFxTarget = LoadRenderTexture(1440, 900);
    SetTextureFilter(postFxTarget.texture, TEXTURE_FILTER_BILINEAR);
    Shader postFxShader = LoadShader(0, "assets/shaders/CoastalPostFX.fs");
    const bool postFxEnabled = IsShaderValid(postFxShader);

    // Load optimized glTF coastal assets from the bundled assets folder.
    Model coastalPalmModel = {0};
    Model waterfrontHotelModel = {0};
    Model coastalSpeedboatModel = {0};
    bool coastalPalmLoaded = false;
    bool waterfrontHotelLoaded = false;
    bool coastalSpeedboatLoaded = false;
    if (FileExists("assets/models/coastal_palm.gltf")) {
        coastalPalmModel = LoadModel("assets/models/coastal_palm.gltf");
        coastalPalmLoaded = coastalPalmModel.meshCount > 0;
    }
    if (FileExists("assets/models/waterfront_hotel.gltf")) {
        waterfrontHotelModel = LoadModel("assets/models/waterfront_hotel.gltf");
        waterfrontHotelLoaded = waterfrontHotelModel.meshCount > 0;
    }
    if (FileExists("assets/models/coastal_speedboat.gltf")) {
        coastalSpeedboatModel = LoadModel("assets/models/coastal_speedboat.gltf");
        coastalSpeedboatLoaded = coastalSpeedboatModel.meshCount > 0;
    }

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
    // A steady coastal breeze keeps vegetation visibly alive without violent motion.
    wind.set_base_wind(235.0, 6.0);
    wind.set_gust_strength(0.38);
    wind.set_turbulence(0.28);

    float worldTime = 0.0f;
    GraphicsPreset graphicsPreset = GraphicsPreset::High;
    RenderQualitySettings graphics = make_render_settings(graphicsPreset);
    const auto applyGraphicsPreset = [&]() {
        graphics = make_render_settings(graphicsPreset);
        SetTargetFPS(60);
    };
    float renderDistance = 1800.0f;
    int facadeStep = 1;
    bool settingsOpen = false;
    bool phoneRequested = false;
    float phoneAnim = 0.0f;
    int phoneApp = 0;
    PhoneSocialSystem socialPhone;
    std::vector<Vector3> droppedLitter;
    std::vector<SandFootprint> sandFootprints;
    Vector3 lastFootprintPosition{0,0,0};
    float footprintCooldown=0.0f;
    Vector3 footballPosition{-1010.0f,0.85f,210.0f};
    Vector3 packagePosition{105.0f,0.6f,325.0f};
    bool packagePurchased = false;
    bool carryingPackage = false;
    bool packageInTrunk = false;
    int wallet = 2500; // Stored in base game credits; displayed in the selected currency.
    int currencyMode = 0; // 0 EUR, 1 USD, 2 GBP, 3 CHF
    std::string shopMessage = "PIXEL PALACE: E nahe Eingang - Fernseher kaufen (650 Credits)";
    // Fictional job application paperwork; all entered data belongs to the game character.
    bool jobFormOpen = false;
    bool jobApplicationSubmitted = false;
    int jobFormField = 0;
    int jobRole = 0;
    std::string jobCharacterName = "Alex";
    std::string jobAvailability = "Vollzeit";
    std::string jobFormMessage = "Bewerbung im Buero am Platz ausfuellen (J)";
    float jobPayTimer = 0.0f;
    bool playerSwimming = false;
    float swimBob = 0.0f;
    std::string litterMessage = "G: Muell fallen lassen | E: Abfall in der Naehe wieder aufnehmen";
    bool cinematicBars = true;
    bool showFps = true;
    bool cameraShake = true;
    float exposure = 0.0f;
    bool cutsceneActive = false;
    float cutsceneTime = 0.0f;
    float colorIntensity = 1.0f;
    // Playable prototype vehicle. This is a first gameplay integration, not a finished car simulator.
    Vector3 carPosition{0.0f, 1.0f, -35.0f};
    float carSpeed = 0.0f;
    float carHeading = 0.0f;
    bool driving = false;
    // Map-edge rescue: helicopter pickup, flight over the city, then a guided parachute drop.
    int helicopterRescueState = 0; // 0 normal, 1 approach, 2 lift, 3 transit, 4 parachute
    Vector3 helicopterPosition{0.0f,0.0f,0.0f};
    Vector3 helicopterPickupPosition{0.0f,0.0f,0.0f};
    float helicopterRotorAngle = 0.0f;
    bool parachuteActive = false;
    float collisionCooldown = 0.0f;
    VehicleDamage carDamage;
    // Fictional vehicle-acquisition gameplay: abstract interaction only, no real-world instructions.
    Vector3 parkedCarPosition{34.0f, 1.0f, -35.0f};
    bool parkedCarAvailable = true;
    bool vehicleAlarmActive = false;
    bool vehicleAcquired = false;
    float alarmTimer = 0.0f;
    std::string vehicleMessage = "Nahe am geparkten Auto: E druecken";
    // Small non-graphic ambient traffic-event mission.
    bool trafficEventActive = false;
    bool trafficEventComplete = false;
    float trafficEventClock = 0.0f;
    const Vector3 trafficEventPosition{155.0f,0.0f,95.0f};
    while (!WindowShouldClose()) {
        if (!phoneRequested && !settingsOpen && !jobFormOpen) {
            if (IsKeyPressed(KEY_FIVE)) { graphicsPreset = GraphicsPreset::Low; applyGraphicsPreset(); renderDistance = 850.0f; facadeStep = 3; }
            if (IsKeyPressed(KEY_SIX)) { graphicsPreset = GraphicsPreset::Medium; applyGraphicsPreset(); renderDistance = 1250.0f; facadeStep = 2; }
            if (IsKeyPressed(KEY_SEVEN)) { graphicsPreset = GraphicsPreset::High; applyGraphicsPreset(); renderDistance = 1800.0f; facadeStep = 1; }
            if (IsKeyPressed(KEY_EIGHT)) { graphicsPreset = GraphicsPreset::Ultra; applyGraphicsPreset(); renderDistance = 2600.0f; facadeStep = 1; }
        }
        const float dt = GetFrameTime();
        if (!phoneRequested && !settingsOpen && !jobFormOpen && IsKeyPressed(KEY_F9))
            currencyMode = (currencyMode + 1) % 4;
        if (!driving && !phoneRequested && !settingsOpen && !jobFormOpen && !cutsceneActive) {
            const float jx=camera.position.x-270.0f, jz=camera.position.z-290.0f;
            if (IsKeyPressed(KEY_J) && jx*jx+jz*jz<3600.0f && !jobApplicationSubmitted) {
                jobFormOpen=true; jobFormField=0; EnableCursor();
            }
        }
        if (jobFormOpen) {
            if (IsKeyPressed(KEY_ESCAPE)) { jobFormOpen=false; if(!driving&&!phoneRequested&&!settingsOpen) DisableCursor(); }
            if (IsKeyPressed(KEY_TAB) || IsKeyPressed(KEY_DOWN)) jobFormField=(jobFormField+1)%3;
            if (IsKeyPressed(KEY_UP)) jobFormField=(jobFormField+2)%3;
            if (jobFormField==1 && IsKeyPressed(KEY_LEFT)) jobRole=(jobRole+2)%3;
            if (jobFormField==1 && IsKeyPressed(KEY_RIGHT)) jobRole=(jobRole+1)%3;
            if (jobFormField==2 && (IsKeyPressed(KEY_LEFT)||IsKeyPressed(KEY_RIGHT))) jobAvailability=(jobAvailability=="Teilzeit"?"Vollzeit":"Teilzeit");
            if (jobFormField==0) {
                int ch=GetCharPressed();
                while(ch>0) { if(ch>=32 && ch<=125 && jobCharacterName.size()<22) jobCharacterName.push_back((char)ch); ch=GetCharPressed(); }
                if(IsKeyPressed(KEY_BACKSPACE) && !jobCharacterName.empty()) jobCharacterName.pop_back();
            }
            if (IsKeyPressed(KEY_ENTER) && !jobCharacterName.empty()) {
                jobFormOpen=false; jobApplicationSubmitted=true; jobPayTimer=0.0f;
                jobFormMessage="Bewerbung angenommen! Job: "+std::string(jobRole==0?"Cafe":jobRole==1?"Hotel":"Marina")+".";
                wallet+=450;
                if(!driving&&!phoneRequested&&!settingsOpen) DisableCursor();
            }
        }
        worldTime += dt;
        if (!trafficEventActive && !trafficEventComplete && worldTime > 35.0f) trafficEventActive = true;
        if (trafficEventActive) trafficEventClock += dt;
        if (trafficEventActive && IsKeyPressed(KEY_E) && !driving && !phoneRequested && !settingsOpen && !jobFormOpen) {
            const float ex=camera.position.x-trafficEventPosition.x;
            const float ez=camera.position.z-trafficEventPosition.z;
            if (ex*ex+ez*ez < 260.0f) { trafficEventActive=false; trafficEventComplete=true; }
        }
        if (!jobFormOpen && IsKeyPressed(KEY_F1)) { settingsOpen = !settingsOpen; if (settingsOpen) EnableCursor(); else if (!driving && !phoneRequested && !cutsceneActive) DisableCursor(); }
        if (!jobFormOpen && IsKeyPressed(KEY_F2)) { cutsceneActive = !cutsceneActive; cutsceneTime = 0.0f; if (cutsceneActive) { settingsOpen=false; phoneRequested=false; EnableCursor(); } else if (!driving) DisableCursor(); }
        if (!jobFormOpen && IsKeyPressed(KEY_P)) { phoneRequested = !phoneRequested; if (phoneRequested) EnableCursor(); else if (!driving && !settingsOpen) DisableCursor(); }
        if (IsKeyPressed(KEY_ESCAPE)) { if (phoneRequested) phoneRequested = false; else if (settingsOpen) settingsOpen = false; EnableCursor(); }
        phoneAnim += ((phoneRequested ? 1.0f : 0.0f) - phoneAnim) * std::min(1.0f, dt * 10.5f);
        if (phoneRequested) {
            if (IsKeyPressed(KEY_ONE)) phoneApp=0; if (IsKeyPressed(KEY_TWO)) phoneApp=1;
            if (IsKeyPressed(KEY_THREE)) phoneApp=2; if (IsKeyPressed(KEY_FOUR)) phoneApp=3;
            if (IsKeyPressed(KEY_FIVE)) phoneApp=4; if (IsKeyPressed(KEY_SIX)) phoneApp=5;
            if (IsKeyPressed(KEY_SEVEN)) phoneApp=6;
        }
        socialPhone.update(dt, phoneRequested && phoneApp==6);
        if (settingsOpen) {
            if (IsKeyPressed(KEY_LEFT)) renderDistance = std::max(500.0f, renderDistance-250.0f);
            if (IsKeyPressed(KEY_RIGHT)) renderDistance = std::min(4000.0f, renderDistance+250.0f);
            if (IsKeyPressed(KEY_UP)) camera.fovy = std::max(55.0f, camera.fovy-2.0f);
            if (IsKeyPressed(KEY_DOWN)) camera.fovy = std::min(90.0f, camera.fovy+2.0f);
            if (IsKeyPressed(KEY_C)) cinematicBars = !cinematicBars;
            if (IsKeyPressed(KEY_V)) showFps = !showFps;
            if (IsKeyPressed(KEY_B)) cameraShake = !cameraShake;
            if (IsKeyPressed(KEY_MINUS)) exposure = std::max(-0.5f, exposure-0.05f);
            if (IsKeyPressed(KEY_EQUAL)) exposure = std::min(0.5f, exposure+0.05f);
        }
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && !driving && !jobFormOpen) DisableCursor();
        // Reaching any outer edge of the playable map calls a fictional rescue helicopter.
        helicopterRotorAngle += dt * 18.0f;
        if (helicopterRescueState == 0 && !driving && !settingsOpen && !phoneRequested && !jobFormOpen &&
            (camera.position.x < -1780.0f || camera.position.x > 1780.0f ||
             camera.position.z < -1640.0f || camera.position.z > 1640.0f)) {
            helicopterRescueState = 1;
            parachuteActive = false;
            helicopterPickupPosition = camera.position;
            helicopterPosition = {camera.position.x + 95.0f, camera.position.y + 38.0f, camera.position.z + 95.0f};
            playerSwimming = false;
        }
        if (helicopterRescueState == 1) {
            camera.position = helicopterPickupPosition;
            camera.target = {camera.position.x + 0.0f, camera.position.y, camera.position.z + 24.0f};
            const Vector3 target{helicopterPickupPosition.x, helicopterPickupPosition.y + 5.0f, helicopterPickupPosition.z};
            Vector3 delta = Vector3Subtract(target, helicopterPosition);
            const float distance = Vector3Length(delta);
            if (distance > 0.01f) helicopterPosition = Vector3Add(helicopterPosition, Vector3Scale(Vector3Normalize(delta), 58.0f * dt));
            if (distance < 9.0f) helicopterRescueState = 2;
        } else if (helicopterRescueState == 2) {
            helicopterPosition.y += 27.0f * dt;
            camera.position = {helicopterPosition.x, helicopterPosition.y - 4.0f, helicopterPosition.z};
            camera.target = {helicopterPosition.x, helicopterPosition.y - 4.0f, helicopterPosition.z + 24.0f};
            if (helicopterPosition.y >= 132.0f) helicopterRescueState = 3;
        } else if (helicopterRescueState == 3) {
            const float dx = -helicopterPosition.x;
            const float dz = -helicopterPosition.z;
            const float distance = std::sqrt(dx*dx + dz*dz);
            if (distance > 28.0f) {
                helicopterPosition.x += dx / distance * 82.0f * dt;
                helicopterPosition.z += dz / distance * 82.0f * dt;
            } else {
                helicopterRescueState = 4;
                parachuteActive = true;
            }
            camera.position = {helicopterPosition.x, helicopterPosition.y - 4.0f, helicopterPosition.z};
            camera.target = {helicopterPosition.x, helicopterPosition.y - 4.0f, helicopterPosition.z + 24.0f};
        } else if (helicopterRescueState == 4) {
            const float steerX = (IsKeyDown(KEY_D) ? 1.0f : 0.0f) - (IsKeyDown(KEY_A) ? 1.0f : 0.0f);
            const float steerZ = (IsKeyDown(KEY_W) ? 1.0f : 0.0f) - (IsKeyDown(KEY_S) ? 1.0f : 0.0f);
            camera.position.x += steerX * 18.0f * dt;
            camera.position.z += steerZ * 18.0f * dt;
            camera.position.y -= 8.5f * dt;
            camera.target = {camera.position.x, camera.position.y - 1.0f, camera.position.z + 24.0f};
            if (camera.position.y <= 2.2f) {
                camera.position = {0.0f, 2.0f, 0.0f};
                camera.target = {0.0f, 2.0f, 24.0f};
                helicopterRescueState = 0;
                parachuteActive = false;
            }
        }
        if (!driving && !settingsOpen && !phoneRequested && !jobFormOpen && helicopterRescueState == 0) {
            const bool insideBay = camera.position.x > -1880.0f && camera.position.x < -1360.0f &&
                                   camera.position.z > -1580.0f && camera.position.z < 1780.0f;
            playerSwimming = insideBay;
            if (playerSwimming) {
                swimBob = std::sin(worldTime * 2.4f) * 0.12f;
                const float dy = (1.55f + swimBob) - camera.position.y;
                camera.position.y += dy * std::min(1.0f, dt * 5.0f);
                camera.target.y += dy * std::min(1.0f, dt * 5.0f);
            }
            if (IsKeyPressed(KEY_G)) {
                Vector3 drop = {camera.position.x, 0.18f, camera.position.z + 1.0f};
                droppedLitter.push_back(drop);
                if (droppedLitter.size() > 80) droppedLitter.erase(droppedLitter.begin());
                litterMessage = "Abfall abgelegt. Mit E in der Naehe wieder aufnehmen.";
            }
            if (IsKeyPressed(KEY_E) && !playerSwimming) {
                for (std::size_t i=0; i<droppedLitter.size(); ++i) {
                    const float dx=camera.position.x-droppedLitter[i].x;
                    const float dz=camera.position.z-droppedLitter[i].z;
                    if (dx*dx+dz*dz < 100.0f) {
                        droppedLitter.erase(droppedLitter.begin()+static_cast<std::ptrdiff_t>(i));
                        litterMessage = "Abfall wieder aufgenommen. Danke fuer die saubere Stadt!";
                        break;
                    }
                }
            }
        }
        if (!driving && !phoneRequested && !settingsOpen && !jobFormOpen && IsKeyPressed(KEY_H)) {
            const float bx=camera.position.x-footballPosition.x, bz=camera.position.z-footballPosition.z;
            if (bx*bx+bz*bz<100.0f) {
                const Vector3 forward=Vector3Normalize(Vector3Subtract(camera.target,camera.position));
                footballPosition.x+=forward.x*18.0f; footballPosition.z+=forward.z*18.0f;
                footballPosition.y=1.0f;
            }
        }
        if (!driving && !phoneRequested && !settingsOpen && !jobFormOpen && !jobFormOpen && IsKeyPressed(KEY_E)) {
            const float jx=camera.position.x-270.0f, jz=camera.position.z-290.0f;
            if(jx*jx+jz*jz<3600.0f && !jobApplicationSubmitted) { jobFormOpen=true; jobFormField=0; EnableCursor(); }
        }
        if (!driving && !phoneRequested && !settingsOpen && !jobFormOpen && IsKeyPressed(KEY_E)) {
            const float sx=camera.position.x-105.0f, sz=camera.position.z-325.0f;
            const float px=camera.position.x-packagePosition.x, pz=camera.position.z-packagePosition.z;
            const float rx=camera.position.x-carPosition.x, rz=camera.position.z-(carPosition.z-4.0f);
            if (!packagePurchased && sx*sx+sz*sz<2600.0f) {
                if(wallet>=650) { wallet-=650; packagePurchased=true; shopMessage="Fernseher gekauft! E am Karton zum Tragen."; }
                else shopMessage="Nicht genug Credits fuer den Fernseher.";
            } else if(packagePurchased && !carryingPackage && !packageInTrunk && px*px+pz*pz<36.0f) {
                carryingPackage=true; shopMessage="Paket getragen. Zum Kofferraum deines Autos gehen.";
            } else if(carryingPackage && rx*rx+rz*rz<100.0f) {
                carryingPackage=false; packageInTrunk=true; shopMessage="Fernseher im Kofferraum verstaut.";
            }
        }
        if (IsKeyPressed(KEY_F)) {
            driving = !driving;
            if (driving) DisableCursor();
            else EnableCursor();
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
                DisableCursor();
            }
        }
        if (!cutsceneActive && driving && !settingsOpen && !phoneRequested) {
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
                        const VehicleZone impactZone = (std::abs(carSpeed) < 1.0f) ? VehicleZone::Front :
                            (carSpeed > 0.0f ? VehicleZone::Front : VehicleZone::Rear);
                        carDamage.apply_impact(impactZone, impact, static_cast<std::uint32_t>(worldTime * 1000.0f));
                        carDamage.add_dirt(impact * 0.12);
                        collisionCooldown = 0.9f;
                    }
                    carPosition = oldPosition;
                    carSpeed *= -0.18f;
                    break;
                }
            }
            // First-person driver camera: eye point inside the cabin, looking along the car heading.
            camera.position = {carPosition.x, carPosition.y + 1.48f, carPosition.z - 0.18f};
            camera.target = {carPosition.x + std::sin(carHeading) * 24.0f,
                             carPosition.y + 1.40f,
                             carPosition.z + std::cos(carHeading) * 24.0f};
            camera.up = {0,1,0};
            camera.fovy = 72.0f;
            if (cameraShake) camera.position.y += std::abs(std::sin(worldTime*13.0f))*0.025f*std::min(1.0f,std::abs(carSpeed)/20.0f);
            camera.up = {0,1,0};
        } else if (!cutsceneActive && !driving && !settingsOpen && !phoneRequested && !jobFormOpen && helicopterRescueState == 0) {
            UpdateCamera(&camera, CAMERA_FIRST_PERSON);
        }
        if (cutsceneActive) {
            cutsceneTime += dt;
            const Vector3 cameraPath[4] = {{-420.0f,95.0f,-520.0f},{-180.0f,72.0f,-300.0f},{180.0f,58.0f,-40.0f},{420.0f,82.0f,260.0f}};
            const Vector3 targetPath[4] = {{-70.0f,95.0f,180.0f},{-20.0f,110.0f,210.0f},{80.0f,125.0f,220.0f},{160.0f,105.0f,250.0f}};
            const float progress = std::clamp(cutsceneTime/24.0f,0.0f,1.0f);
            const float scaled = progress*3.0f;
            const int segment = std::min(2,(int)scaled);
            const float local = Smooth01(scaled-(float)segment);
            camera.position = Vector3Lerp(cameraPath[segment],cameraPath[segment+1],local);
            camera.target = Vector3Lerp(targetPath[segment],targetPath[segment+1],local);
            camera.up = {0,1,0};
            camera.fovy = 58.0f;
            if (cutsceneTime >= 24.0f) { cutsceneActive=false; camera.fovy=68.0f; if (!driving) DisableCursor(); }
        }
        footprintCooldown=std::max(0.0f,footprintCooldown-dt);
        if (!driving && !phoneRequested && !settingsOpen && !jobFormOpen && !playerSwimming) {
            const Vector3 footPos={camera.position.x,0.035f,camera.position.z};
            const bool onSand=footPos.x>-1650.0f && footPos.x<-430.0f && footPos.z>-1450.0f && footPos.z<1680.0f;
            const float dx=footPos.x-lastFootprintPosition.x, dz=footPos.z-lastFootprintPosition.z;
            if (onSand && footprintCooldown<=0.0f && dx*dx+dz*dz>0.42f) {
                const float heading=std::atan2(camera.target.x-camera.position.x,camera.target.z-camera.position.z);
                sandFootprints.push_back({footPos,heading});
                if (sandFootprints.size()>180) sandFootprints.erase(sandFootprints.begin(),sandFootprints.begin()+2);
                lastFootprintPosition=footPos;
                footprintCooldown=0.22f;
            }
        }
        const float seasonPhase=std::fmod(worldTime,260.0f);
        if (seasonPhase>220.0f && seasonPhase<221.0f) {
            weather.type=Weather::Snow; weather.cloud_cover=0.88; weather.precipitation=0.55;
            weather.fog=0.12; weather.temperature_c=-3; environment.set_weather_target(weather,6.0);
        } else if (seasonPhase>252.0f && seasonPhase<253.0f) {
            weather.type=Weather::Cloudy; weather.cloud_cover=0.38; weather.precipitation=0;
            weather.fog=0.02; weather.temperature_c=8; environment.set_weather_target(weather,8.0);
        }
        environment.update(dt);
        wind.update(dt);
        const auto env = environment.sample();

        if (!phoneRequested && !settingsOpen && IsKeyPressed(KEY_ONE)) { weather.type=Weather::Clear; weather.cloud_cover=0.05; weather.precipitation=0; weather.fog=0; environment.set_weather_target(weather,8); }
        if (!phoneRequested && !settingsOpen && IsKeyPressed(KEY_TWO)) { weather.type=Weather::Rain; weather.cloud_cover=0.9; weather.precipitation=0.75; weather.fog=0.12; environment.set_weather_target(weather,8); }
        if (!phoneRequested && !settingsOpen && IsKeyPressed(KEY_THREE)) { weather.type=Weather::Snow; weather.cloud_cover=0.85; weather.precipitation=0.65; weather.fog=0.18; weather.temperature_c=-2; environment.set_weather_target(weather,8); }
        if (!phoneRequested && !settingsOpen && IsKeyPressed(KEY_FOUR)) { weather.type=Weather::Fog; weather.cloud_cover=0.8; weather.precipitation=0; weather.fog=0.75; environment.set_weather_target(weather,8); }

        const float daylight = (float)env.daylight;
        Color sky = MixColor(Color{8,12,30,255}, Color{105,170,220,255}, daylight);
        const float sunWarmth = std::clamp(1.0f - std::abs((float)env.local_hour - 17.5f) / 3.0f, 0.0f, 1.0f);
        sky = MixColor(sky, Color{226,151,105,255}, sunWarmth * (float)daylight * 0.28f);
        sky = ColorBrightness(sky, exposure);
        if (env.cloud_cover > 0.6) sky = MixColor(sky, Color{90,99,112,255}, (float)env.cloud_cover*0.55f);
        BeginDrawing();
        BeginTextureMode(postFxTarget);
        ClearBackground(sky);
        BeginMode3D(camera);
            // Main river and banks.
            DrawCubeV({0,-1,0},{2400,2,170},{37,103,145,255});
            DrawCubeV({0,-2,100},{2400,2,35},{104,112,98,255});
            DrawCubeV({0,-2,-100},{2400,2,35},{104,112,98,255});
            // Asphalt base gives streets a continuous surface between intersections.
            DrawCubeV({0,-0.28f,0},{3900,0.35f,3900},Color{70,73,75,255});
            // Roads, avenues and blocks. Local prototype streams a dense central slice.
            for (int i=-1800;i<=1800;i+=300) {
                DrawCubeV({(float)i,0,0},{30,0.25f,2300},{48,51,55,255});
                DrawCubeV({0,0,(float)i},{2300,0.25f,30},{48,51,55,255});
                for (int lane=-1;lane<=1;++lane) {
                    DrawLine3D({(float)i+lane*4,0.2f,-1100},{(float)i+lane*4,0.2f,1100},{180,175,145,255});
                    DrawLine3D({-1100,0.2f,(float)i+lane*4},{1100,0.2f,(float)i+lane*4},{180,175,145,255});
                }
                // Dashed lane separators and crosswalks add readable street detail.
                for (int p=-1050;p<1050;p+=42) {
                    DrawCubeV({(float)i,0.12f,(float)p},{0.45f,0.035f,18.0f},Color{215,211,190,255});
                    DrawCubeV({(float)p,0.12f,(float)i},{18.0f,0.035f,0.45f},Color{215,211,190,255});
                }
                for (int side : {-1,1}) {
                    DrawCubeV({(float)i+side*22.0f,0.12f,0},{0.8f,0.06f,2200.0f},Color{110,113,111,255});
                }
            }
            for (const auto& b: buildings) {
                const float bx = b.p.x - camera.position.x;
                const float bz = b.p.z - camera.position.z;
                if (bx*bx + bz*bz > renderDistance*renderDistance) continue;
                DrawCubeV(b.p,b.size,b.color);
                DrawCubeWiresV(b.p,b.size,Color{45,48,54,255});
                // Repeated facade windows: varied lit interiors make the skyline less uniform.
                const int floors = std::max(1, (int)(b.size.y / 10.0f));
                const int bays = std::max(2, (int)(b.size.x / 7.0f));
                for (int floor=0; floor<floors; ++floor) {
                    const float wy = b.p.y - b.size.y*0.5f + 5.0f + floor*10.0f;
                    for (int bay=0; bay<bays; bay+=facadeStep) {
                        const float wx = b.p.x - b.size.x*0.5f + 4.0f + bay*6.0f;
                        const bool lit = ((floor*13 + bay*7 + (int)b.p.x) % 9) == 0;
                        const Color glass = lit ? Color{220,190,128,255} : Color{61,105,129,255};
                        DrawCubeV({wx,wy,b.p.z+b.size.z*0.501f},{2.5f,3.8f,0.18f},glass);
                        DrawCubeV({wx,wy,b.p.z-b.size.z*0.501f},{2.5f,3.8f,0.18f},glass);
                    }
                }
                for (int floor=0; floor<floors; ++floor) {
                    const float wy = b.p.y - b.size.y*0.5f + 5.0f + floor*10.0f;
                    const int sideBays = std::max(2,(int)(b.size.z/7.0f));
                    for (int bay=0; bay<sideBays; bay+=facadeStep) {
                        const float wz=b.p.z-b.size.z*0.5f+4.0f+bay*6.0f;
                        DrawCubeV({b.p.x+b.size.x*0.501f,wy,wz},{0.18f,3.8f,2.5f},{72,119,143,255});
                        DrawCubeV({b.p.x-b.size.x*0.501f,wy,wz},{0.18f,3.8f,2.5f},{72,119,143,255});
                    }
                }
            }
            // Building details: parapets, rooftop plant rooms, shopfront glazing and balcony bands.
            for (const auto& b: buildings) {
                const float bx = b.p.x - camera.position.x;
                const float bz = b.p.z - camera.position.z;
                if (bx*bx + bz*bz > renderDistance*renderDistance) continue;
                const float top=b.p.y+b.size.y*0.5f;
                const std::uint32_t hash=CityHash((int)b.p.x,(int)b.p.z,11);
                DrawCubeV({b.p.x,top+0.65f,b.p.z},{b.size.x+0.7f,1.3f,b.size.z+0.7f},Color{75,79,84,255});
                if (b.size.y>48.0f && (hash%3u)!=0u) {
                    const float roofH=2.0f+static_cast<float>((hash>>5)%5u);
                    DrawCubeV({b.p.x,top+1.3f+roofH*0.5f,b.p.z},{b.size.x*0.28f,roofH,b.size.z*0.32f},Color{91,96,101,255});
                    DrawCubeV({b.p.x+b.size.x*0.23f,top+1.8f,b.p.z-b.size.z*0.18f},{2.0f,2.4f,2.0f},Color{65,71,77,255});
                }
                // Shop-like street frontage on low-rise blocks, with recessed door and canopy.
                if (b.size.y<75.0f) {
                    const float frontZ=b.p.z+b.size.z*0.5f+0.12f;
                    DrawCubeV({b.p.x,b.p.y-b.size.y*0.5f+3.1f,frontZ},{b.size.x*0.72f,4.4f,0.12f},Color{38,75,91,255});
                    DrawCubeV({b.p.x,b.p.y-b.size.y*0.5f+5.7f,frontZ+0.32f},{b.size.x*0.82f,0.24f,0.8f},Color{74,81,87,255});
                    DrawCubeV({b.p.x-b.size.x*0.29f,b.p.y-b.size.y*0.5f+2.4f,frontZ+0.2f},{0.75f,4.8f,0.35f},Color{82,66,52,255});
                }
                // Occasional balcony slabs on residential-looking facades.
                if (b.size.y>35.0f && (hash%4u)==0u) {
                    const int floors=std::min(8,std::max(2,(int)(b.size.y/16.0f)));
                    for(int floor=1;floor<floors;++floor) {
                        const float y=b.p.y-b.size.y*0.5f+floor*15.0f;
                        DrawCubeV({b.p.x,y,b.p.z+b.size.z*0.5f+0.85f},{b.size.x*0.68f,0.22f,1.5f},Color{105,108,109,255});
                        DrawCubeV({b.p.x,y+0.55f,b.p.z+b.size.z*0.5f+1.48f},{b.size.x*0.68f,0.85f,0.10f},Color{66,75,81,255});
                    }
                }
                // Extra facade pass: window sills, AC units, rooftop service equipment and antennae.
                if ((hash % 3u) == 0u) {
                    const float frontZ = b.p.z + b.size.z * 0.5f + 0.28f;
                    for (int bay=0; bay<std::min(5, std::max(2, (int)(b.size.x/12.0f))); ++bay) {
                        const float wx=b.p.x-b.size.x*0.32f+bay*(b.size.x*0.16f);
                        const float wy=b.p.y-b.size.y*0.5f+8.0f+(bay%3)*12.0f;
                        DrawCubeV({wx,wy-2.15f,frontZ},{3.3f,0.22f,0.42f},Color{133,139,139,255});
                        if (((hash >> (bay+4)) & 1u) != 0u) {
                            DrawCubeV({wx+2.2f,wy-0.8f,frontZ+0.25f},{1.25f,0.95f,0.72f},Color{103,111,113,255});
                            DrawCubeV({wx+2.2f,wy-0.8f,frontZ+0.63f},{0.82f,0.48f,0.035f},Color{53,65,72,255});
                        }
                    }
                }
                if (b.size.y > 55.0f && (hash % 5u) == 0u) {
                    const float top=b.p.y+b.size.y*0.5f;
                    DrawCubeV({b.p.x+b.size.x*0.24f,top+2.0f,b.p.z-b.size.z*0.18f},{5.5f,4.0f,5.0f},Color{112,119,120,255});
                    DrawCubeV({b.p.x-b.size.x*0.22f,top+1.4f,b.p.z+b.size.z*0.18f},{3.0f,2.8f,3.0f},Color{87,98,105,255});
                    DrawCylinderEx({b.p.x,top+1.0f,b.p.z},{b.p.x,top+9.0f,b.p.z},0.10f,0.045f,7,Color{72,80,84,255});
                    DrawLine3D({b.p.x-2.0f,top+6.0f,b.p.z},{b.p.x+2.0f,top+6.0f,b.p.z},Color{80,87,91,255});
                }
            }

            // Public transport stop, timetable panel and street furniture landmark.
            DrawCubeV({-62.0f,1.65f,45.0f},{9.0f,0.18f,2.8f},Color{65,72,78,255});
            DrawCubeV({-62.0f,3.15f,46.2f},{9.0f,2.8f,0.12f},Color{94,139,157,150});
            DrawCubeV({-66.0f,3.1f,45.0f},{0.12f,2.8f,2.6f},Color{75,82,88,255});
            DrawCubeV({-58.0f,3.1f,45.0f},{0.12f,2.8f,2.6f},Color{75,82,88,255});
            DrawCubeV({-68.0f,2.4f,43.2f},{0.18f,4.8f,0.18f},Color{55,60,64,255});
            DrawCubeV({-68.0f,4.9f,43.2f},{1.25f,0.8f,0.18f},Color{35,101,139,255});
            DrawCubeV({-62.0f,0.95f,48.4f},{7.8f,0.25f,0.35f},Color{44,48,53,255});

            // Traffic-light heads at the main junction. Signals cycle slowly for visual life.
            const int signalPhase=static_cast<int>(worldTime/7.0f)%3;
            for (int side : {-1,1}) {
                const float sx=side*18.0f;
                DrawCylinder({sx,3.6f,-18.0f},0.12f,0.12f,7.2f,8,Color{47,51,55,255});
                DrawCubeV({sx,7.0f,-18.0f},{0.55f,1.55f,0.48f},Color{31,34,37,255});
                DrawSphere({sx,7.48f,-18.0f},0.16f,(signalPhase==0)?Color{235,65,52,255}:Color{75,35,32,255});
                DrawSphere({sx,7.0f,-18.0f},0.16f,(signalPhase==1)?Color{240,177,49,255}:Color{75,62,34,255});
                DrawSphere({sx,6.52f,-18.0f},0.16f,(signalPhase==2)?Color{65,207,112,255}:Color{32,68,46,255});
            }

            // Street furniture and trees: procedural props animate subtly with wind.
            for (int i=-8;i<=8;++i) {
                const float z=(float)i*145.0f;
                DrawCylinder({-28.0f,5.0f,z},0.22f,0.22f,10.0f,8,Color{55,57,58,255});
                DrawCubeV({-28.0f,10.0f,z},{1.4f,0.35f,0.7f},Color{190,184,145,255});
                const float nightFactor=1.0f-daylight;
                DrawSphere({-28.0f,10.2f,z},0.45f,MixColor(Color{255,224,155,255},Color{255,239,190,255},nightFactor));
                if (nightFactor>0.12f) {
                    DrawSphere({-28.0f,9.9f,z},1.25f,Fade(Color{255,205,125,255},nightFactor*0.16f));
                    DrawCubeV({-28.0f,0.025f,z+8.0f},{4.8f,0.035f,15.0f},Fade(Color{255,205,135,255},nightFactor*0.09f));
                }
                const float sway=std::sin(worldTime*1.7f+i)*0.35f*(float)wind.sample(28.0, 8.0).vegetation_sway;
                DrawCylinder({28.0f,3.0f,z},0.55f,0.38f,6.0f,7,Color{91,72,55,255});
                DrawSphere({28.0f+sway,8.0f,z},3.0f,Color{55,105,68,255});
                DrawSphere({29.0f+sway,9.3f,z+1.0f},2.1f,Color{65,119,73,255});
            }
            // Lightweight animated pedestrian silhouettes on the sidewalks.
            for(int person=0;person<8;++person) {
                const float phase=worldTime*(0.55f+(person%3)*0.12f)+person*1.7f;
                const float px=-42.0f+(person%2)*84.0f;
                const float pz=std::fmod(person*83.0f+phase*5.0f+2200.0f,440.0f)-220.0f;
                const float stride=std::sin(phase*3.0f)*0.34f;
                const Color outfit=(person%3==0)?Color{57,75,105,255}:((person%3==1)?Color{105,73,55,255}:Color{65,83,72,255});
                DrawCubeV({px,2.25f,pz},{0.72f,1.05f,0.42f},outfit);
                DrawSphere({px,3.05f,pz},0.25f,Color{190,155,128,255});
                DrawCylinderEx({px-0.18f,1.95f,pz},{px-0.18f+stride,1.05f,pz},0.12f,0.085f,7,Color{35,39,47,255});
                DrawCylinderEx({px+0.18f,1.95f,pz},{px+0.18f-stride,1.05f,pz},0.12f,0.085f,7,Color{35,39,47,255});
                DrawCylinderEx({px-0.42f,2.65f,pz},{px-0.48f+stride*0.45f,1.95f,pz},0.09f,0.07f,7,outfit);
                DrawCylinderEx({px+0.42f,2.65f,pz},{px+0.48f-stride*0.45f,1.95f,pz},0.09f,0.07f,7,outfit);
            }
            // Simple ambient traffic loop on the avenue. Vehicles are visual traffic proxies.
            for(int traffic=0;traffic<5;++traffic) {
                const float tz=std::fmod(worldTime*18.0f+traffic*155.0f+2200.0f,4400.0f)-2200.0f;
                const float tx=(traffic%2==0)?-155.0f:155.0f;
                const Color paint=(traffic%3==0)?Color{125,48,42,255}:((traffic%3==1)?Color{185,185,178,255}:Color{48,68,88,255});
                DrawCubeV({tx,0.82f,tz},{3.5f,1.15f,6.2f},paint);
                DrawCubeV({tx,1.55f,tz-0.2f},{2.8f,0.65f,2.8f},Color{68,103,124,220});
                for(int side : {-1,1}) for(int axle : {-1,1})
                    DrawCylinderEx({tx+side*1.78f,0.48f,tz+axle*1.9f},{tx+side*2.02f,0.48f,tz+axle*1.9f},0.38f,0.38f,10,Color{24,25,27,255});
                const float nightFactor=1.0f-daylight;
                const Color headLamp=Fade(Color{255,239,190,255},nightFactor*0.95f);
                const Color tailLamp=Fade(Color{255,48,35,255},0.30f+nightFactor*0.70f);
                DrawCubeV({tx-1.05f,0.86f,tz+3.12f},{0.62f,0.22f,0.12f},headLamp);
                DrawCubeV({tx+1.05f,0.86f,tz+3.12f},{0.62f,0.22f,0.12f},headLamp);
                DrawCubeV({tx-1.05f,0.86f,tz-3.12f},{0.62f,0.22f,0.12f},tailLamp);
                DrawCubeV({tx+1.05f,0.86f,tz-3.12f},{0.62f,0.22f,0.12f},tailLamp);
                if(nightFactor>0.15f) {
                    DrawCubeV({tx,0.035f,tz+12.0f},{5.4f,0.025f,18.0f},Fade(Color{255,224,170,255},nightFactor*0.10f));
                    DrawSphere({tx-1.05f,0.86f,tz+3.12f},0.58f,Fade(Color{255,228,175,255},nightFactor*0.12f));
                    DrawSphere({tx+1.05f,0.86f,tz+3.12f},0.58f,Fade(Color{255,228,175,255},nightFactor*0.12f));
                }
            }
            // A staged, non-graphic roadside incident: one stopped car, hazard flashers and a safe NPC nearby.
            if (trafficEventActive || trafficEventComplete) {
                const float blink=(std::fmod(worldTime*2.2f,1.0f)<0.5f)?1.0f:0.18f;
                const Color hazard=Fade(Color{255,170,48,255},blink);
                DrawCubeV({trafficEventPosition.x,0.82f,trafficEventPosition.z},{3.6f,1.2f,6.4f},Color{76,82,91,255});
                DrawCubeV({trafficEventPosition.x,1.48f,trafficEventPosition.z-0.2f},{2.8f,0.62f,2.7f},Color{78,112,130,220});
                for(int side : {-1,1}) {
                    DrawCubeV({trafficEventPosition.x+side*1.2f,0.95f,trafficEventPosition.z+3.22f},{0.48f,0.22f,0.10f},hazard);
                    DrawCubeV({trafficEventPosition.x+side*1.2f,0.95f,trafficEventPosition.z-3.22f},{0.48f,0.22f,0.10f},hazard);
                }
                DrawCylinder({trafficEventPosition.x+5.0f,0.55f,trafficEventPosition.z+4.0f},0.28f,0.04f,1.1f,6,Color{238,116,43,255});
                DrawSphere({trafficEventPosition.x+6.0f,3.0f,trafficEventPosition.z+5.0f},0.25f,Color{190,155,128,255});
                DrawCubeV({trafficEventPosition.x+6.0f,2.15f,trafficEventPosition.z+5.0f},{0.72f,1.05f,0.42f},Color{63,89,112,255});
                if (trafficEventActive) DrawText("VERKEHRSVORFALL: Bereich sichern und Hilfe organisieren",32,GetScreenHeight()-126,16,ORANGE);
            }
            // Simple drivable sedan blockout; glass disappears when the corresponding pane breaks.
            const float suspensionBob = driving ? std::abs(std::sin(worldTime*14.0f))*0.07f*std::min(1.0f,std::abs(carSpeed)/12.0f) : 0.0f;
            const float carY=carPosition.y+suspensionBob;
            DrawCubeV({carPosition.x, carY, carPosition.z}, {4.2f,1.35f,7.2f}, Color{42,54,69,255});
            // Bumpers, grille, mirrors, wheel arches and animated wheel hubs.
            DrawCubeV({carPosition.x,carY-0.18f,carPosition.z+3.58f},{3.9f,0.32f,0.28f},Color{29,32,36,255});
            DrawCubeV({carPosition.x,carY-0.18f,carPosition.z-3.58f},{3.9f,0.32f,0.28f},Color{29,32,36,255});
            DrawCubeV({carPosition.x,carY+0.12f,carPosition.z+3.66f},{1.45f,0.35f,0.08f},Color{28,31,34,255});
            for (int side : {-1,1}) {
                for (int axle : {-1,1}) {
                    const Vector3 wheel={carPosition.x+side*2.05f,carY-0.38f,carPosition.z+axle*2.35f};
                    const Vector3 axleStart={wheel.x-side*0.25f,wheel.y,wheel.z};
                    const Vector3 axleEnd={wheel.x+side*0.25f,wheel.y,wheel.z};
                    DrawCylinderEx(axleStart,axleEnd,0.68f,0.68f,18,Color{22,23,25,255});
                    DrawCylinderEx({wheel.x+side*0.25f,wheel.y,wheel.z},{wheel.x+side*0.31f,wheel.y,wheel.z},0.36f,0.36f,16,Color{145,151,157,255});
                    DrawSphere({wheel.x+side*0.34f,wheel.y,wheel.z},0.10f,Color{195,198,200,255});
                }
                DrawCubeV({carPosition.x+side*2.0f,carY+0.58f,carPosition.z+0.2f},{0.42f,0.22f,0.48f},Color{38,43,48,255});
            }
            const float lampPulse=0.82f+0.18f*std::sin(worldTime*2.0f);
            DrawCubeV({carPosition.x-1.25f,carY+0.05f,carPosition.z+3.64f},{0.72f,0.28f,0.08f},Color{(unsigned char)(240*lampPulse),235,205,255});
            DrawCubeV({carPosition.x+1.25f,carY+0.05f,carPosition.z+3.64f},{0.72f,0.28f,0.08f},Color{(unsigned char)(240*lampPulse),235,205,255});
            // Exterior finish: grille slats, registration plate, handles and rear lamps.
            for(int slat=0;slat<5;++slat)
                DrawCubeV({carPosition.x,carY-0.18f+slat*0.075f,carPosition.z+3.72f},{1.05f,0.025f,0.035f},Color{105,112,118,255});
            DrawCubeV({carPosition.x,carY-0.43f,carPosition.z+3.735f},{1.05f,0.25f,0.035f},Color{225,228,222,255});
            DrawCubeV({carPosition.x,carY-0.43f,carPosition.z+3.758f},{0.62f,0.035f,0.012f},Color{32,43,53,255});
            for(int side : {-1,1}) {
                DrawCubeV({carPosition.x+side*2.13f,carY+0.12f,carPosition.z-0.45f},{0.08f,0.13f,0.48f},Color{205,211,216,255});
                DrawCubeV({carPosition.x+side*2.13f,carY+0.14f,carPosition.z-0.45f},{0.09f,0.035f,0.30f},Color{235,239,240,255});
                DrawCubeV({carPosition.x+side*2.13f,carY+0.10f,carPosition.z-3.05f},{0.10f,0.12f,0.52f},Color{205,52,48,255});
                DrawCubeV({carPosition.x+side*2.13f,carY+0.12f,carPosition.z-3.35f},{0.10f,0.12f,0.28f},Color{238,190,92,255});
                DrawCubeV({carPosition.x+side*2.12f,carY+0.45f,carPosition.z+0.15f},{0.08f,0.07f,0.62f},Color{25,29,33,255});
                DrawCubeV({carPosition.x+side*2.12f,carY+0.45f,carPosition.z-1.25f},{0.08f,0.07f,0.62f},Color{25,29,33,255});
            }
            DrawCubeV({carPosition.x, carY+0.92f, carPosition.z-0.15f}, {3.35f,1.05f,3.55f}, Color{54,68,82,255});
            if (!carDamage.state().glass[0].broken)
                DrawCubeV({carPosition.x, carY+1.0f, carPosition.z+1.72f}, {2.75f,0.78f,0.08f}, Color{105,155,177,190});
            if (!carDamage.state().glass[2].broken)
                DrawCubeV({carPosition.x-1.72f, carY+0.95f, carPosition.z-0.15f}, {0.06f,0.72f,1.25f}, Color{105,155,177,190});
            if (!carDamage.state().glass[3].broken)
                DrawCubeV({carPosition.x+1.72f, carPosition.y+0.95f, carPosition.z-0.15f}, {0.06f,0.72f,1.25f}, Color{105,155,177,190});
            // Damage visualization: dented bumpers/panels, paint scrapes, cracked glass and engine smoke.
            const auto& damage=carDamage.state();
            const float frontDent=(float)damage.zones[static_cast<std::size_t>(VehicleZone::Front)].deformation;
            const float rearDent=(float)damage.zones[static_cast<std::size_t>(VehicleZone::Rear)].deformation;
            const float leftDent=(float)damage.zones[static_cast<std::size_t>(VehicleZone::LeftSide)].deformation;
            const float rightDent=(float)damage.zones[static_cast<std::size_t>(VehicleZone::RightSide)].deformation;
            if(frontDent>0.015f) {
                DrawCubeV({carPosition.x,carY-0.30f,carPosition.z+3.42f},{3.5f,0.42f+frontDent*0.22f,0.24f+frontDent*0.35f},Color{39,42,46,255});
                DrawCubeV({carPosition.x-1.0f,carY+0.12f,carPosition.z+3.67f},{0.72f,0.25f,0.09f},Color{75,78,81,255});
            }
            if(rearDent>0.015f)
                DrawCubeV({carPosition.x,carY-0.28f,carPosition.z-3.48f},{3.45f,0.38f+rearDent*0.25f,0.25f+rearDent*0.28f},Color{43,45,48,255});
            if(leftDent>0.015f)
                DrawCubeV({carPosition.x-2.04f+leftDent*0.20f,carY+0.05f,carPosition.z},{0.22f+leftDent*0.25f,0.75f,2.4f},Color{54,57,61,255});
            if(rightDent>0.015f)
                DrawCubeV({carPosition.x+2.04f-rightDent*0.20f,carY+0.05f,carPosition.z},{0.22f+rightDent*0.25f,0.75f,2.4f},Color{54,57,61,255});
            const float scratches=(float)damage.zones[0].paint_damage;
            for(int mark=0;mark<(int)(scratches*12.0f);++mark) {
                const float offset=(mark%4)*0.38f-0.57f;
                DrawLine3D({carPosition.x+offset,carY+0.42f+mark*0.025f,carPosition.z+3.70f},
                           {carPosition.x+offset+0.22f,carY+0.36f+mark*0.025f,carPosition.z+3.705f},Color{190,185,173,255});
            }
            if(!damage.glass[0].broken && damage.glass[0].integrity<0.98) {
                const Vector3 glassCenter={carPosition.x,carY+1.0f,carPosition.z+1.77f};
                for(int ray=0;ray<8;++ray) {
                    const float a=ray*0.785398f;
                    DrawLine3D(glassCenter,{glassCenter.x+std::cos(a)*1.25f,glassCenter.y+std::sin(a)*0.34f,glassCenter.z+0.01f},Color{205,220,225,220});
                }
                DrawSphere(glassCenter,0.045f,Color{220,230,232,230});
            }
            if(damage.engine_health<0.72) {
                for(int puff=0;puff<5;++puff) {
                    const float phase=worldTime*1.8f+puff*1.3f;
                    const float rise=std::fmod(phase,2.8f);
                    DrawSphere({carPosition.x+std::sin(phase)*0.22f,carY+1.5f+rise,carPosition.z+2.7f},0.18f+rise*0.09f,Fade(LIGHTGRAY,0.42f-rise*0.10f));
                }
            }
            // Dirt accumulates as a translucent-looking dark lower trim band.
            if(damage.dirt_amount>0.02)
                DrawCubeV({carPosition.x,carY-0.48f,carPosition.z},{4.18f,0.18f,6.9f},Color{72,65,54,255});
            // Subtle atmospheric horizon haze as layered distant skyline silhouettes.
            for (int layer=0;layer<3;++layer) {
                const float z=680.0f+layer*115.0f;
                for (int i=0;i<32;++i) {
                    const float x=-1450.0f+i*92.0f;
                    const float h=35.0f+((i*37+layer*19)%95);
                    DrawCubeV({x,h*0.5f,z},{55.0f,h,48.0f},MixColor(Color{71,83,98,255},sky,0.45f+layer*0.12f));
                }
            }
            // Landmark tower cluster.
            for (int i=0;i<9;++i) {
                float x=-180.0f+i*45.0f;
                float h=180.0f+float((i*47)%130);
                DrawCubeV({x,h*0.5f,220},{28,h,28},{91,105,126,255});
                DrawCubeWiresV({x,h*0.5f,220},{28,h,28},{48,55,66,255});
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
            // The explicit road network below replaces the debug grid to avoid a wireframe-like ground.
            DrawCoastalCitySlice(worldTime, daylight, camera.position.x, camera.position.z, renderDistance,
                                 !coastalPalmLoaded, !waterfrontHotelLoaded, !coastalSpeedboatLoaded);
            // Detailed glTF palm trees replace the original primitive tree blockout.
            if (coastalPalmLoaded) {
                for (int i=0;i<34;++i) {
                    const float z=-1500.0f+i*92.0f;
                    const float x=-600.0f+((i%3)-1)*30.0f;
                    const float dx=x-camera.position.x, dz=z-camera.position.z;
                    if (dx*dx+dz*dz > renderDistance*renderDistance) continue;
                    const auto localWind = wind.sample(x, z);
                    const float gust = static_cast<float>(localWind.vegetation_sway);
                    const float sway = std::sin(worldTime*1.05f+i*1.71f)*6.5f*gust
                                     + std::sin(worldTime*0.47f+i*0.83f)*1.4f*gust;
                    // Rotate around a horizontal axis so the palm leans with the breeze, rather than spinning in place.
                    DrawModelEx(coastalPalmModel,{x,0.0f,z},{0,0,1},sway,{1.0f,1.08f,1.0f},WHITE);
                }
            }
            // Waterfront hotels use the detailed multi-floor glTF facade module.
            if (waterfrontHotelLoaded) {
                for (int i=0;i<7;++i) {
                    const float x=-350.0f+i*175.0f;
                    const float dx=x-camera.position.x, dz=-420.0f-camera.position.z;
                    if (dx*dx+dz*dz > renderDistance*renderDistance) continue;
                    DrawModelEx(waterfrontHotelModel,{x,0.0f,-420.0f},{0,1,0},0.0f,{8.2f,3.3f,9.5f},WHITE);
                }
            }
            // Animated glTF speedboat moving slowly through the bay.
            if (coastalSpeedboatLoaded) {
                const float boatZ=-520.0f+std::fmod(worldTime*19.0f,1900.0f);
                const float boatX=-1430.0f+std::sin(worldTime*0.22f)*35.0f;
                const float bob=std::sin(worldTime*2.2f)*0.18f;
                const float dx=boatX-camera.position.x, dz=boatZ-camera.position.z;
                if (dx*dx+dz*dz < renderDistance*renderDistance)
                    DrawModelEx(coastalSpeedboatModel,{boatX,0.8f+bob,boatZ},{0,1,0},0.0f,{2.1f,1.5f,2.1f},WHITE);
            }
            DrawWorldExpansion(worldTime,camera.position.x,camera.position.z,renderDistance,env.snow_intensity>0.08);
            DrawBeachKids(worldTime,camera.position.x,camera.position.z);
            for (std::size_t i=0;i<sandFootprints.size();++i) {
                const auto& fp=sandFootprints[i];
                const float side=(i%2==0)?-0.16f:0.16f;
                const float fx=fp.p.x+std::cos(fp.heading)*side;
                const float fz=fp.p.z-std::sin(fp.heading)*side;
                const float toeX=fx+std::sin(fp.heading)*0.12f;
                const float toeZ=fz+std::cos(fp.heading)*0.12f;
                DrawCubeV({fx,0.012f,fz},{0.13f,0.018f,0.24f},Color{177,154,119,255});
                DrawCubeV({toeX,0.012f,toeZ},{0.12f,0.018f,0.12f},Color{177,154,119,255});
            }
            DrawFootball(footballPosition);
            if(packagePurchased && !packageInTrunk) {
                const Vector3 boxPos=carryingPackage?Vector3{camera.position.x,camera.position.y-0.7f,camera.position.z+1.0f}:packagePosition;
                DrawCubeV(boxPos,{1.0f,0.9f,0.9f},Color{184,135,83,255});
                DrawLine3D({boxPos.x-0.48f,boxPos.y+0.46f,boxPos.z},{boxPos.x+0.48f,boxPos.y+0.46f,boxPos.z},Color{231,211,170,255});
            }
            if(packageInTrunk) DrawCubeV({carPosition.x,carPosition.y+0.5f,carPosition.z-3.1f},{1.0f,0.7f,1.2f},Color{184,135,83,255});
            if(env.snow_intensity>0.10) {
                for(int patch=0;patch<18;++patch) {
                    const float x=camera.position.x+std::fmod(patch*31.7f,150.0f)-75.0f;
                    const float z=camera.position.z+std::fmod(patch*47.3f,150.0f)-75.0f;
                    DrawCubeV({x,0.025f,z},{12.0f,0.04f,8.0f},Fade(WHITE,(float)env.snow_intensity*0.42f));
                }
            }
            for (int wave=0; wave<46; ++wave) {
                const float z=-1500.0f+wave*70.0f+std::sin(worldTime*0.8f+wave)*5.0f;
                const float x=-1850.0f+std::fmod(wave*41.0f+worldTime*9.0f,440.0f);
                const float len=10.0f+4.0f*std::sin(worldTime+wave);
                DrawLine3D({x,-0.86f,z},{x+len,-0.86f,z+1.6f},Fade(Color{173,222,226,255},0.22f+0.12f*daylight));
            }
            for (const Vector3& trash : droppedLitter) {
                DrawCubeV(trash,{0.32f,0.28f,0.24f},Color{198,190,166,255});
                DrawCubeV({trash.x+0.12f,trash.y+0.05f,trash.z-0.08f},{0.12f,0.12f,0.28f},Color{74,125,155,255});
            }
            if(driving) {
                // Cabin pieces are placed in car-local coordinates and rotated with the vehicle.
                const auto cabinPoint=[&](float x,float y,float z) {
                    return Vector3{carPosition.x+x*std::cos(carHeading)+z*std::sin(carHeading),
                                   carPosition.y+y,
                                   carPosition.z-x*std::sin(carHeading)+z*std::cos(carHeading)};
                };
                DrawCubeV(cabinPoint(0.0f,0.92f,1.08f),{3.75f,0.22f,1.05f},Color{28,34,41,255});
                DrawCubeV(cabinPoint(0.0f,1.05f,1.54f),{3.5f,0.10f,0.10f},Color{72,82,89,255});
                DrawCubeV(cabinPoint(-1.48f,1.15f,0.78f),{0.12f,0.48f,0.18f},Color{39,48,56,255});
                DrawCubeV(cabinPoint(1.48f,1.15f,0.78f),{0.12f,0.48f,0.18f},Color{39,48,56,255});
                // Steering wheel: segmented padded rim, hub and three spokes.
                for(int segment=0;segment<20;++segment) {
                    const float a=segment*(2.0f*3.14159265f/20.0f);
                    DrawSphere(cabinPoint(-0.02f+std::cos(a)*0.43f,1.32f+std::sin(a)*0.43f,0.58f),0.065f,Color{18,21,24,255});
                }
                DrawCylinderEx(cabinPoint(-0.02f,1.32f,0.58f),cabinPoint(-0.02f,1.32f,0.70f),0.16f,0.16f,12,Color{54,62,69,255});
                for(int spoke=0;spoke<3;++spoke) {
                    const float a=spoke*(2.0f*3.14159265f/3.0f)-1.5707963f;
                    DrawLine3D(cabinPoint(-0.02f,1.32f,0.60f),
                               cabinPoint(-0.02f+std::cos(a)*0.34f,1.32f+std::sin(a)*0.34f,0.60f),Color{155,160,163,255});
                }
                DrawCubeV(cabinPoint(-0.78f,1.08f,0.80f),{0.52f,0.08f,0.34f},Color{12,18,23,255});
                DrawCubeV(cabinPoint(0.78f,1.08f,0.80f),{0.52f,0.08f,0.34f},Color{12,18,23,255});
            }
            // Simple stylized rescue helicopter, visible while it approaches and carries the player.
            if (helicopterRescueState >= 1 && helicopterRescueState <= 3) {
                const Vector3 hp = helicopterPosition;
                DrawCubeV({hp.x,hp.y,hp.z},{5.8f,2.0f,2.6f},Color{49,58,66,255});
                DrawCubeV({hp.x,hp.y+0.25f,hp.z+1.25f},{3.6f,1.35f,0.12f},Color{74,139,164,220});
                DrawCubeV({hp.x,hp.y+0.25f,hp.z-1.25f},{3.6f,1.35f,0.12f},Color{74,139,164,220});
                DrawCylinderEx({hp.x+2.7f,hp.y,hp.z},{hp.x+9.0f,hp.y+0.7f,hp.z},0.22f,0.09f,8,Color{52,62,69,255});
                DrawSphere({hp.x+9.0f,hp.y+0.7f,hp.z},0.32f,Color{63,72,78,255});
                DrawLine3D({hp.x,hp.y+1.15f,hp.z},{hp.x+std::cos(helicopterRotorAngle)*8.0f,hp.y+1.15f,hp.z+std::sin(helicopterRotorAngle)*8.0f},Color{30,35,39,255});
                DrawLine3D({hp.x,hp.y+1.15f,hp.z},{hp.x-std::cos(helicopterRotorAngle)*8.0f,hp.y+1.15f,hp.z-std::sin(helicopterRotorAngle)*8.0f},Color{30,35,39,255});
                DrawLine3D({hp.x+9.0f,hp.y+0.7f,hp.z},{hp.x+9.0f,hp.y+1.8f,hp.z+1.3f},Color{42,48,53,255});
                DrawLine3D({hp.x+9.0f,hp.y+0.7f,hp.z},{hp.x+9.0f,hp.y+1.8f,hp.z-1.3f},Color{42,48,53,255});
                DrawCylinderEx({hp.x-1.8f,hp.y-1.25f,hp.z-0.8f},{hp.x-1.8f,hp.y-1.25f,hp.z+0.8f},0.07f,0.07f,7,Color{35,42,47,255});
                DrawCylinderEx({hp.x+1.8f,hp.y-1.25f,hp.z-0.8f},{hp.x+1.8f,hp.y-1.25f,hp.z+0.8f},0.07f,0.07f,7,Color{35,42,47,255});
            }
            // Open parachute canopy and suspension lines during the descent.
            if (parachuteActive && helicopterRescueState == 4) {
                const float px=camera.position.x, py=camera.position.y+9.0f, pz=camera.position.z;
                for(int panel=0;panel<9;++panel) {
                    const float a=3.14159265f + panel*(3.14159265f/8.0f);
                    DrawSphere({px+std::cos(a)*4.0f,py+std::sin(a)*1.8f,pz},1.25f,
                        (panel%2)?Color{231,236,230,255}:Color{226,91,67,255});
                }
                for(int line=-2;line<=2;++line) {
                    const float lx=px+line*1.35f;
                    DrawLine3D({lx,py-0.4f,pz},{px, camera.position.y+1.0f,pz},Color{238,238,230,255});
                }
            }

        EndMode3D();
        DrawRectangle(18,18,390,116,Color{0,0,0,155});
        DrawText("FRANKFURT LIFE",32,30,22,RAYWHITE);
        if (helicopterRescueState == 1) DrawText("RETTUNG: Hubschrauber kommt zur Abholung ...",32,205,18,GOLD);
        if (helicopterRescueState == 2 || helicopterRescueState == 3) DrawText("RETTUNGSFLUG: Du wirst ueber die Stadt gebracht.",32,205,18,GOLD);
        if (helicopterRescueState == 4) DrawText("FALLSCHIRM: WASD steuert die Richtung | sichere Landung",32,205,18,GOLD);
        const char* qualityName = graphicsPreset==GraphicsPreset::Low ? "LOW" :
            (graphicsPreset==GraphicsPreset::Medium ? "MEDIUM" :
            (graphicsPreset==GraphicsPreset::High ? "HIGH" : "ULTRA"));
        DrawText(TextFormat("Grafik: %s | Sichtweite: %.1f km", qualityName, renderDistance/1000.0f),32,174,14,SKYBLUE);
        DrawText(TextFormat("Zeit: %02d:%02d | Tag %d", (int)env.local_hour,(int)((env.local_hour-(int)env.local_hour)*60),env.day_of_year),32,60,17,LIGHTGRAY);
        DrawText(TextFormat("Wind: %.1f m/s | Wolken: %.0f%%",env.wind_mps,env.cloud_cover*100),32,84,17,LIGHTGRAY);
        if (driving) {
            const int speedKmh=(int)std::lround(std::abs(carSpeed)*3.6f);
            DrawRectangle(GetScreenWidth()/2-142,GetScreenHeight()-126,284,102,Color{8,13,19,225});
            DrawRectangleLines(GetScreenWidth()/2-142,GetScreenHeight()-126,284,102,Color{100,125,142,255});
            DrawText("TACHO",GetScreenWidth()/2-112,GetScreenHeight()-111,13,SKYBLUE);
            DrawText(TextFormat("%03d",speedKmh),GetScreenWidth()/2-106,GetScreenHeight()-86,39,RAYWHITE);
            DrawText("km/h",GetScreenWidth()/2+12,GetScreenHeight()-72,17,SKYBLUE);
            DrawText(TextFormat("FAHRZEUG | Tempo: %d km/h",speedKmh),32,112,15,SKYBLUE);
            DrawText(TextFormat("Motor %.0f%% | Reifen %.0f%% | Treffer %u", carDamage.state().engine_health*100.0, carDamage.state().tire_health*100.0, carDamage.state().collision_count), 32, 134, 14, LIGHTGRAY);
            DrawText("W/S Gas/Bremse  A/D Lenken  F Aussteigen", 32, 156, 14, SKYBLUE);
        } else {
            DrawText("1 Klar  2 Regen  3 Schnee  4 Nebel | WASD bewegen | F Fahrzeug",32,112,14,SKYBLUE);
            DrawText("G: Abfall | E: Interaktion | H: Fussball | Spuren im Sand",32,232,13,Color{183,211,183,255});
            DrawText(TextFormat("Geld: %.2f %s | Ladenpreis: %.2f %s",wallet*CurrencyRate(currencyMode),CurrencyCode(currencyMode),650.0*CurrencyRate(currencyMode),CurrencyCode(currencyMode)),32,292,13,Color{255,220,150,255});
            DrawText("F9: Waehrung wechseln (EUR / USD / GBP / CHF)",32,312,12,Color{190,210,220,255});
            if (playerSwimming) DrawText("IM WASSER | Schwimmen / Waten",32,252,14,Color{105,220,235,255});
            if (!droppedLitter.empty()) DrawText(TextFormat("Herumliegender Abfall: %d", (int)droppedLitter.size()),32,272,12,ORANGE);
            DrawText("Grafik: 5 Niedrig  6 Mittel  7 Hoch  8 Ultra",32,194,14,SKYBLUE);
        }
        if (!driving && !settingsOpen && !phoneRequested && !jobFormOpen) {
            DrawRectangle(18,GetScreenHeight()-188,720,25,Color{0,0,0,125});
            DrawText(shopMessage.c_str(),28,GetScreenHeight()-183,12,Color{255,220,150,255});
            DrawRectangle(18,GetScreenHeight()-156,610,25,Color{0,0,0,125});
            DrawText(litterMessage.c_str(),28,GetScreenHeight()-151,12,Color{210,220,210,255});
        }
        if (!jobApplicationSubmitted && !driving && !jobFormOpen) {
            const float jx=camera.position.x-270.0f, jz=camera.position.z-290.0f;
            if(jx*jx+jz*jz<3600.0f) DrawText("J oder E: JOB-BEWERBUNG AUSFUELLEN",32,GetScreenHeight()-220,16,Color{255,224,153,255});
        }
        if(jobApplicationSubmitted) DrawText(jobFormMessage.c_str(),32,GetScreenHeight()-220,15,GREEN);
        if(jobFormOpen) {
            const int pw=650, ph=560, px=(GetScreenWidth()-pw)/2, py=(GetScreenHeight()-ph)/2;
            DrawRectangle(0,0,GetScreenWidth(),GetScreenHeight(),Color{0,0,0,170});
            DrawRectangleRounded({(float)px,(float)py,(float)pw,(float)ph},0.025f,10,Color{239,232,211,255});
            DrawRectangle(px,py,pw,54,Color{39,71,82,255});
            DrawText("COASTLINE SERVICES  |  BEWERBUNGSBOGEN",px+24,py+16,20,RAYWHITE);
            DrawText("Bitte Angaben zur Spielfigur eintragen. (TAB wechselt Felder)",px+28,py+78,15,Color{65,69,67,255});
            const char* labels[3]={"Name der Spielfigur","Gewuenschter Bereich","Arbeitszeit"};
            const char* values[3]={jobCharacterName.c_str(),jobRole==0?"Cafe am Strand":jobRole==1?"Hotel Rezeption":"Marina Service",jobAvailability.c_str()};
            for(int f=0;f<3;++f) {
                const int yy=py+135+f*92;
                DrawText(labels[f],px+32,yy,16,Color{59,67,65,255});
                DrawRectangleRounded({(float)px+28,(float)yy+26,(float)pw-56,43},0.08f,6,f==jobFormField?Color{255,255,255,255}:Color{222,218,204,255});
                DrawRectangleLines(px+28,yy+26,pw-56,43,f==jobFormField?Color{53,128,157,255}:Color{159,153,139,255});
                DrawText(values[f],px+44,yy+37,18,Color{43,52,54,255});
            }
            DrawText("Auszahlung bei erfolgreicher Einstellung: 450 Credits",px+32,py+430,16,Color{56,103,73,255});
            DrawText("ENTER: Bewerbung absenden     ESC: Abbrechen",px+32,py+478,15,Color{47,76,88,255});
            // Decorative pen and signature line to evoke a paper form.
            DrawLineEx({(float)px+pw-105,(float)py+500},{(float)px+pw-46,(float)py+454},5.0f,Color{42,75,105,255});
            DrawLineEx({(float)px+pw-46,(float)py+454},{(float)px+pw-38,(float)py+447},2.0f,Color{177,133,78,255});
            DrawLineEx({(float)px+pw-114,(float)py+508},{(float)px+pw-26,(float)py+508},1.0f,Color{120,120,110,255});
        }
        if (trafficEventActive) {
            DrawRectangle(18,GetScreenHeight()-116,610,38,Color{0,0,0,165});
            DrawText("MISSION: Ruhig bleiben - zum markierten Vorfall gehen und E druecken",28,GetScreenHeight()-105,13,RAYWHITE);
        } else if (trafficEventComplete) {
            DrawText("MISSION ERLEDIGT: Vorfall gemeldet - danke fuer deine Hilfe!",32,GetScreenHeight()-126,16,GREEN);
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
        DrawRectangle(18, GetScreenHeight()-34, 250, 18, Color{0,0,0,115});
        DrawText("EARLY VISUAL PASS - PROTOTYP", 28, GetScreenHeight()-32, 12, LIGHTGRAY);
        if (cinematicBars) { DrawRectangle(0,0,GetScreenWidth(),22,Color{0,0,0,150}); DrawRectangle(0,GetScreenHeight()-22,GetScreenWidth(),22,Color{0,0,0,150}); }
        if (showFps && !cutsceneActive) DrawFPS(GetScreenWidth()-90,20);
        if (cutsceneActive) {
            const float fadeIn = Smooth01(cutsceneTime/1.2f);
            const float fadeOut = Smooth01((24.0f-cutsceneTime)/1.4f);
            const float alpha = std::min(fadeIn,fadeOut);
            DrawRectangle(0,0,GetScreenWidth(),GetScreenHeight(),Fade(BLACK,0.10f*alpha));
            DrawRectangle(0,GetScreenHeight()-150,GetScreenWidth(),150,Fade(BLACK,0.38f*alpha));
            DrawText("FRANKFURT",54,GetScreenHeight()-112,34,Fade(RAYWHITE,alpha));
            DrawText("Eine Stadt. Tausend Geschichten.",58,GetScreenHeight()-66,18,Fade(SKYBLUE,alpha));
            DrawText("F2  CUTSCENE BEENDEN",GetScreenWidth()-245,GetScreenHeight()-52,12,Fade(LIGHTGRAY,alpha));
        }
        // Settings panel: live controls for the currently implemented prototype options.
        if (settingsOpen) {
            const int pw=510, ph=440, px=(GetScreenWidth()-pw)/2, py=(GetScreenHeight()-ph)/2;
            DrawRectangle(0,0,GetScreenWidth(),GetScreenHeight(),Color{0,0,0,105});
            DrawRectangleRounded({(float)px,(float)py,(float)pw,(float)ph},0.055f,12,Color{13,22,34,245});
            DrawRectangle(px,py,pw,5,Color{65,174,225,255});
            DrawText("EINSTELLUNGEN",px+28,py+24,28,RAYWHITE);
            DrawText("GRAFIK & ANZEIGE",px+28,py+72,16,SKYBLUE);
            DrawText(TextFormat("Qualitaet: %s   (5-8 zum Wechseln)",qualityName),px+28,py+108,17,LIGHTGRAY);
            DrawText(TextFormat("Sichtweite: %.0f m   (Pfeil links/rechts)",renderDistance),px+28,py+144,17,LIGHTGRAY);
            DrawText(TextFormat("Kamerawinkel: %.0f Grad   (Pfeil hoch/runter)",camera.fovy),px+28,py+180,17,LIGHTGRAY);
            DrawText(TextFormat("Kinobalken: %s   (C)",cinematicBars?"AN":"AUS"),px+28,py+216,17,LIGHTGRAY);
            DrawText(TextFormat("FPS-Anzeige: %s   (V)",showFps?"AN":"AUS"),px+28,py+252,17,LIGHTGRAY);
            DrawText(TextFormat("Kamerawackeln: %s   (B)",cameraShake?"AN":"AUS"),px+28,py+288,17,LIGHTGRAY);
            DrawText(TextFormat("Belichtung: %+.2f   (- / +)",exposure),px+28,py+324,17,LIGHTGRAY);
            DrawText("F2: Filmische Frankfurt-Cutscene starten",px+28,py+360,15,SKYBLUE);
            DrawText("ESC: Schliessen",px+28,py+ph-48,16,SKYBLUE);
            DrawText(TextFormat("Waehrung: %s  (F9: EUR / USD / GBP / CHF)",CurrencyCode(currencyMode)),px+28,py+ph-108,14,Color{220,211,172,255});
            DrawText("Hinweis: HDR, Bloom und Raytracing sind noch nicht aktiv.",px+28,py+ph-78,12,GRAY);
        }
        // Animated in-world smartphone: eased slide, scale-up and app launcher.
        if (phoneAnim > 0.01f) {
            const float w=300.0f, h=560.0f, slide=1.0f-phoneAnim;
            const float x=GetScreenWidth()-w-36.0f+slide*360.0f;
            const float y=(GetScreenHeight()-h)*0.5f+(1.0f-phoneAnim)*65.0f;
            DrawRectangleRounded({x-5,y-5,w+10,h+10},0.085f,18,Color{3,5,8,255});
            DrawRectangleRounded({x,y,w,h},0.075f,18,Color{19,24,32,255});
            DrawRectangleRounded({x+8,y+8,w-16,h-16},0.06f,16,Color{12,19,29,255});
            DrawRectangleRounded({x+111,y+12,78,7},0.5f,8,Color{70,78,88,255});
            DrawText("09:41", (int)x+22,(int)y+28,17,RAYWHITE);
            DrawText("5G  100%",(int)x+218,(int)y+29,13,LIGHTGRAY);
            DrawText("FRANKFURT", (int)x+22,(int)y+72,23,RAYWHITE);
            DrawText("Donnerstag  |  Dein Alltag", (int)x+22,(int)y+101,12,SKYBLUE);
            const char* apps[7]={"KARTE","VERKEHR","TICKETS","BANK","NEWS","MUSIK","KONTAKT"};
            const Color appColors[7]={{52,130,191,255},{40,155,126,255},{194,133,48,255},{63,100,170,255},{154,83,83,255},{117,83,164,255},{85,96,108,255}};
            for(int a=0;a<7;++a) {
                const int col=a%3, row=a/3;
                const float ax=x+22+col*88.0f, ay=y+145+row*94.0f;
                DrawRectangleRounded({ax,ay,70,65},0.18f,8,appColors[a]);
                DrawText(TextFormat("%d",a+1),(int)ax+27,(int)ay+10,23,RAYWHITE);
                DrawText(apps[a],(int)ax+2,(int)ay+70,10,LIGHTGRAY);
            }
            DrawLine((int)x+20,(int)y+445,(int)x+280,(int)y+445,Color{65,78,91,255});
            const char* appDetails[7]={"Stadtkarte | Zeil | Main | Sachsenhausen","U-Bahn | S-Bahn | Bus | Abfahrten","RMV-Verbindungen | Fahrkarten | Favoriten","Kontostand | Umsaetze | Karten","Lokale Meldungen | Wetter | Stadtleben","Playlist | Radio | Lautstaerke","Kontakte | Anrufe | Nachrichten"};
            DrawText(appDetails[phoneApp],(int)x+18,(int)y+462,10,LIGHTGRAY);
            if(phoneApp==6) socialPhone.draw(GetScreenWidth(),GetScreenHeight(),x,y,w);
            DrawText("P oder ESC: Handy schliessen",(int)x+20,(int)y+540,9,SKYBLUE);
        }
        EndTextureMode();
        ClearBackground(BLACK);
        if (postFxEnabled) BeginShaderMode(postFxShader);
        DrawTexturePro(postFxTarget.texture,
            {0.0f, 0.0f, (float)postFxTarget.texture.width, -(float)postFxTarget.texture.height},
            {0.0f, 0.0f, (float)GetScreenWidth(), (float)GetScreenHeight()},
            {0.0f, 0.0f}, 0.0f, WHITE);
        if (postFxEnabled) EndShaderMode();
        EndDrawing();
    }
    UnloadRenderTexture(postFxTarget);
    if (postFxEnabled) UnloadShader(postFxShader);
    if (coastalPalmModel.meshCount>0) UnloadModel(coastalPalmModel);
    if (waterfrontHotelModel.meshCount>0) UnloadModel(waterfrontHotelModel);
    if (coastalSpeedboatModel.meshCount>0) UnloadModel(coastalSpeedboatModel);
    CloseWindow();
    return 0;
}
