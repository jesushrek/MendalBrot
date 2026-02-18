#include <raylib.h>
#include <cmath>

constexpr int g_width { 900 };
constexpr int g_height { 900 };
int g_max_depth { 20 };

struct View
{ 
    double centreX { 0.0 }; 
    double centreY { 0.0 }; 
    double zoomLevel { 1 }; 
};

using MandelbrotDouble = long double;
struct Imaginary
{ 
    MandelbrotDouble real {};
    MandelbrotDouble imaginari {};
};

Color getMandelBrot(Imaginary c)
{ 
    Imaginary Z {0.0, 0.0};
    int iterationCount { 0 };

    // for a + bi the absolute value is sqrt(a^2 + b^2)
    // z^2 can be gotten using (a + bi)^2 = (a^2 - b^2) - 2abi

    while ((Z.real * Z.real + Z.imaginari * Z.imaginari) < 4.0 && g_max_depth > iterationCount)
    { 
        Imaginary next { 
            .real = (Z.real * Z.real - Z.imaginari * Z.imaginari) + c.real
                ,.imaginari = (2.0 * Z.real * Z.imaginari) + c.imaginari
        };

        Z = next;
        ++iterationCount;
    }

    if (iterationCount == g_max_depth) return BLACK;

    float percentage { static_cast<float>(iterationCount) / g_max_depth };
    unsigned char brightness { static_cast<unsigned char>(percentage * 255) };

    return 
    { 
        static_cast<unsigned char>(brightness / 3),            //r
        static_cast<unsigned char>(brightness / 2),            //g
        static_cast<unsigned char>(brightness / 2),            //b
        static_cast<unsigned char>(255)             //a
    };
}

int main() 
{ 
    View view {};
    InitWindow(g_width, g_height, "mandelBrot");
    SetTargetFPS(30);

    Image mendalBrot { GenImageColor(g_width, g_height, BLUE) };

    Texture2D texture { LoadTextureFromImage(mendalBrot) };
    bool needsZooming = true;

    HideCursor();
    while(!WindowShouldClose())
    {
        if (IsKeyDown(KEY_A))
        { 
            view.centreX += 0.11 / view.zoomLevel;
            needsZooming = true;
        }

        if (IsKeyDown(KEY_D))
        { 
            view.centreX -= 0.11 / view.zoomLevel;
            needsZooming = true;
        }

        if (IsKeyDown(KEY_W))
        { 
            view.centreY += 0.11 / view.zoomLevel;
            needsZooming = true;
        }

        if (IsKeyDown(KEY_S))
        { 
            view.centreY -= 0.11 / view.zoomLevel;
            needsZooming = true;
        }
        if (IsKeyDown(KEY_K))
        { 
            view.zoomLevel *= 1.1;
            needsZooming = true;
        }
        if (IsKeyDown(KEY_J))
        { 
            view.zoomLevel /= 1.1;
            needsZooming = true;
        }

        if (needsZooming)
        { 
            for (int i = 0; i < g_height; ++i)
            { 
                for (int j = 0; j < g_width; ++j)
                { 
                    g_max_depth = 20 + (log10(view.zoomLevel) * 100);
                    //0 0 converts to -2.0, 1.5
                    double range { 3.0 / view.zoomLevel };
                    Imaginary c { 
                        .real = view.centreX + (static_cast<MandelbrotDouble>(j) / g_width - 0.5) * range / view.zoomLevel ,
                            .imaginari = view.centreY + (static_cast<MandelbrotDouble>(i) / g_height - 0.5) * range / view.zoomLevel,
                    };

                    //float g_size { 9.0f };
                    //ImageDrawRectangle(&mendalBrot, j, i, g_size, g_size, getMandelBrot(c));
                    ImageDrawPixel(&mendalBrot, j, i, getMandelBrot(c));
                }
            }
            UpdateTexture(texture, mendalBrot.data);
        }


        BeginDrawing();
        ClearBackground(BLACK);
        DrawTexture(texture, 0, 0, WHITE);
        EndDrawing();
        needsZooming = false;
    }

    UnloadTexture(texture);
    UnloadImage(mendalBrot);
    return 0;
}
