#pragma once
#include "raylib.h"
#include <array>
#include <string>
#include <vector>
#include <algorithm>

namespace frankfurt_life {
struct SocialMessage { std::string sender; std::string body; float time; };
struct SocialContact { const char* name; const char* role; Color color; };

class PhoneSocialSystem {
public:
    static constexpr std::array<SocialContact,4> contacts{{
        {"Mia","Freundin",{220,112,150,255}},
        {"Leo","Mechaniker",{90,164,205,255}},
        {"Sam","Nachbar",{116,180,132,255}},
        {"Nora","Taxifahrerin",{203,164,86,255}}
    }};
    int selected = 0;
    int messageVariant = 0;
    bool callActive = false;
    float callTime = 0.0f;
    std::vector<SocialMessage> messages{
        {"Mia","Hey! Wie laeuft dein Tag am Wasser?",0.0f},
        {"Du","Ganz gut. Die Stadt sieht heute super aus.",0.0f},
        {"Leo","Dein Wagen ist bereit. Komm spaeter vorbei.",0.0f},
        {"Sam","Am Boardwalk ist heute richtig was los.",0.0f}
    };
    void update(float dt, bool phoneOpen) {
        if (!phoneOpen) { callActive=false; return; }
        if (IsKeyPressed(KEY_ONE)) selected=0;
        if (IsKeyPressed(KEY_TWO)) selected=1;
        if (IsKeyPressed(KEY_THREE)) selected=2;
        if (IsKeyPressed(KEY_FOUR)) selected=3;
        if (IsKeyPressed(KEY_C)) { callActive=!callActive; callTime=0.0f; }
        if (callActive) callTime += dt;
        if (IsKeyPressed(KEY_M)) {
            static const char* replies[]={"Bin gleich da!","Danke fuer den Tipp.","Treffen wir uns am Strand?","Ich melde mich spaeter."};
            messages.push_back({"Du",replies[messageVariant%4],0.0f});
            messages.push_back({contacts[selected].name,"Alles klar, bis spaeter!",0.0f});
            messageVariant++;
            if(messages.size()>12) messages.erase(messages.begin(),messages.begin()+2);
        }
    }
    void draw(int screenW, int screenH, float x, float y, float w) const {
        DrawText("KONTAKTE", (int)x+20,(int)y+145,18,RAYWHITE);
        DrawText("1-4 AUSWAEHLEN | C ANRUF | M NACHRICHT", (int)x+20,(int)y+171,9,SKYBLUE);
        for(int i=0;i<4;++i) {
            const float cy=y+195+i*47.0f;
            DrawRectangleRounded({x+16,cy,w-32,39},0.18f,6,i==selected?Color{43,77,101,255}:Color{27,38,51,255});
            DrawCircle((int)x+36,(int)cy+19,10,contacts[i].color);
            DrawText(contacts[i].name,(int)x+55,(int)cy+5,13,RAYWHITE);
            DrawText(contacts[i].role,(int)x+155,(int)cy+7,10,LIGHTGRAY);
        }
        const float panelY=y+395;
        DrawRectangleRounded({x+16,panelY,w-32,106},0.08f,8,Color{24,34,47,255});
        if(callActive) {
            DrawText("ANRUF LAEUFT",(int)x+29,(int)panelY+12,14,GREEN);
            DrawText(TextFormat("%s  |  %02d:%02d",contacts[selected].name,(int)(callTime/60),(int)callTime%60),(int)x+29,(int)panelY+39,13,RAYWHITE);
            DrawText("C: Anruf beenden",(int)x+29,(int)panelY+70,10,SKYBLUE);
        } else {
            DrawText(TextFormat("Chat mit %s",contacts[selected].name),(int)x+29,(int)panelY+10,13,RAYWHITE);
            const int count=(int)messages.size();
            for(int i=std::max(0,count-2);i<count;++i)
                DrawText(TextFormat("%s: %s",messages[i].sender.c_str(),messages[i].body.c_str()),(int)x+29,(int)panelY+34+(i-(count-2))*22,9,LIGHTGRAY);
            DrawText("M: Nachricht senden",(int)x+29,(int)panelY+82,10,SKYBLUE);
        }
        DrawText("Spiel-NPCs: Textdialoge und Anruf-Simulation",(int)x+20,(int)y+520,9,GRAY);
    }
};
}
