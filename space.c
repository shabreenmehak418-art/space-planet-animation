#include "raylib.h"
#include <math.h>
#include <stdlib.h>

#define WIDTH 900
#define HEIGHT 600

#define STARS 120
#define SHOOTING 8


float time = 0;
float moonAngle = 0;
float moonSpeed = 1;


typedef struct
{
    Vector2 pos;
    float size;
    float brightness;

} Star;


typedef struct
{
    Vector2 pos;
    Vector2 speed;
    bool active;

} ShootingStar;



Star stars[STARS];
ShootingStar shots[SHOOTING];



void InitStars()
{
    for(int i=0;i<STARS;i++)
    {
        stars[i].pos.x = rand()%WIDTH;
        stars[i].pos.y = rand()%HEIGHT;

        stars[i].size = 1 + rand()%3;

        stars[i].brightness =
        100 + rand()%155;
    }
}



void DrawStars()
{
    for(int i=0;i<STARS;i++)
    {

        float glow =
        stars[i].brightness +
        sin(time*3+i)*50;


        DrawCircle(
            stars[i].pos.x,
            stars[i].pos.y,
            stars[i].size,
            (Color){
                glow,
                glow,
                glow,
                255
            }
        );
    }
}




void DrawPlanet(Vector2 center)
{

    // planet glow

    for(int i=80;i>50;i-=5)
    {
        DrawCircle(
            center.x,
            center.y,
            i,
            (Color){
                40,
                60,
                180,
                20
            }
        );
    }



    // planet body

    DrawCircle(
        center.x,
        center.y,
        50,
        BLUE
    );


    // surface

    DrawCircle(
        center.x-20,
        center.y-10,
        15,
        DARKBLUE
    );


    DrawCircle(
        center.x+25,
        center.y+20,
        12,
        SKYBLUE
    );


    // ring

    DrawEllipse(
        center.x,
        center.y,
        85,
        18,
        Fade(WHITE,0.5)
    );

}



void DrawMoon(Vector2 planet)
{

    float distance=120;


    Vector2 moon =
    {
        planet.x+
        cos(moonAngle)*distance,

        planet.y+
        sin(moonAngle)*distance
    };



    DrawCircle(
        moon.x,
        moon.y,
        18,
        LIGHTGRAY
    );


    DrawCircle(
        moon.x-6,
        moon.y-5,
        4,
        GRAY
    );

}
void CreateShootingStar()
{
    for(int i=0;i<SHOOTING;i++)
    {
        if(!shots[i].active)
        {
            shots[i].active=true;

            shots[i].pos =
            (Vector2){
                rand()%WIDTH,
                0
            };

            shots[i].speed =
            (Vector2){
                5,
                5
            };

            break;
        }
    }
}



void UpdateShootingStars()
{
    for(int i=0;i<SHOOTING;i++)
    {

        if(shots[i].active)
        {

            shots[i].pos.x +=
            shots[i].speed.x;


            shots[i].pos.y +=
            shots[i].speed.y;



            if(shots[i].pos.x > WIDTH ||
               shots[i].pos.y > HEIGHT)
            {
                shots[i].active=false;
            }

        }

    }
}



void DrawShootingStars()
{

    for(int i=0;i<SHOOTING;i++)
    {

        if(shots[i].active)
        {

            DrawLineEx(
                shots[i].pos,
                (Vector2){
                    shots[i].pos.x-30,
                    shots[i].pos.y-30
                },
                3,
                WHITE
            );


            DrawCircle(
                shots[i].pos.x,
                shots[i].pos.y,
                5,
                YELLOW
            );

        }

    }

}




void DrawAsteroids()
{

    for(int i=0;i<5;i++)
    {

        float x =
        fmod(time*30+i*180,WIDTH);


        float y =
        100+sin(time+i)*80;



        DrawCircle(
            x,
            y,
            8,
            GRAY
        );

    }

}





int main()
{

    InitWindow(
        WIDTH,
        HEIGHT,
        "Space Planet Animation"
    );


    SetTargetFPS(60);


    InitStars();


    Vector2 planet =
    {
        WIDTH/2,
        HEIGHT/2
    };



    while(!WindowShouldClose())
    {


        time += GetFrameTime();



        moonAngle +=
        GetFrameTime()*moonSpeed;



        // SPACE = shooting stars

        if(IsKeyPressed(KEY_SPACE))
        {
            CreateShootingStar();
        }



        // M = faster moon

        if(IsKeyPressed(KEY_M))
        {
            moonSpeed += 0.5f;

            if(moonSpeed>5)
                moonSpeed=1;
        }



        // R = reset

        if(IsKeyPressed(KEY_R))
        {
            moonAngle=0;
            moonSpeed=1;
        }



        UpdateShootingStars();



        BeginDrawing();



        ClearBackground(BLACK);



        DrawStars();



        DrawAsteroids();



        DrawPlanet(planet);



        DrawMoon(planet);



        DrawShootingStars();



        DrawText(
            "SPACE: Shooting Stars   M: Moon Speed   R: Reset",
            20,
            20,
            20,
            WHITE
        );



        EndDrawing();

    }



    CloseWindow();


    return 0;
}