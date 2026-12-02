// Equipo desarrollador
// Juego
// Fecha de inicio
// retos semanales - Semana 2
#include "gamelib.h"

// Prototipos
void menu_principal(Vector2 *posf, sTband *band, Color green, Texture2D flecha, Texture2D background);
void menu_interno(sTband *band, Texture2D menu, Texture2D flecha);
void refugio(sTband *band, sTplayer *jugador, sTmapa map, Color green, Texture2D fondoRefugio);
void nivel1(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy zombie[], int *zom);
void nivel2(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy zombie[], int *zom);
void nivel3(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy zombie[], int *zom);
void nivel4(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy zombie[], int *zom);
void nivel5(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy zombie[], int *zom);

int main()
{
    // Pantalla completa
    SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(0, 0, "Dead Pixel");
    InitAudioDevice();
    SetTargetFPS(60);

    sTband band;
    sTsnd snd;
    sTplayer jugador;
    sTenemy zombie[12];
    sTmapa map;
    band.main = 0;
    band.menu = 1;
    band.nivel = 0;
    band.refugio = 0;
    band.batalla = 0;
    band.pausa = 0;
    band.inv = 0;

    // En el menu
    // -> iniciar con 1450x y 730y, -> salir 1600x y 845y, -> creditos 1520x y 948y
    jugador.pos.x = 1450.0f;
    jugador.pos.y = 730.0f;
    Color green = {20, 160, 133, 255};
    Vector2 posf;

    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();
    int i;

    // Inicialización de mapa
    map.mParedes = 4;
    map.mSalidas = 4;

    map.paredes[0] = (Rectangle){0.0f, 0.0f, w * 0.375f, h * 0.39f};           // Arriba a la izquierda
    map.paredes[1] = (Rectangle){w * 0.63f, 0.0f, w * 0.375f, h * 0.39f};      // Arriba a la derecha
    map.paredes[2] = (Rectangle){0.0f, h * 0.58f, w * 0.375f, h * 0.42f};      // Abajo a la izquierda
    map.paredes[3] = (Rectangle){w * 0.63f, h * 0.58f, w * 0.375f, h * 0.45f}; // Abajo a la derecha

    map.salidas[0] = (Rectangle){w * 0.37f, 0.0f, w * 0.26f, h * 0.03f};      // Arriba
    map.salidas[1] = (Rectangle){w * 0.37f, h * 0.97f, w * 0.26f, h * 0.03f}; // Abajo
    map.salidas[2] = (Rectangle){0.0f, h * 0.385f, w * 0.02f, h * 0.2f};      // Izquierda
    map.salidas[3] = (Rectangle){w * 0.98f, h * 0.385f, w * 0.02f, h * 0.2f}; // Derecha

    // Imagenes cargadas como Texturas 2D
    jugador.player = LoadTexture("sprites/player.PNG");
    jugador.barra = LoadTexture("sprites/barra.png");
    jugador.relleno = LoadTexture("sprites/relleno_barra.png");
    jugador.bolsa_m = LoadTexture("sprites/bolsa_monedas.png");
    map.fondo = LoadTexture("sprites/basefondo.png");
    map.menu_int = LoadTexture("sprites/menu_int.png");
    map.flecha = LoadTexture("sprites/flecha.png");
    Texture2D fondoRefugio = LoadTexture("sprites/REFUGIO_FINAL.png");
    Texture2D back_menu = LoadTexture("sprites/back_menu.png");

    snd.zom_corre = LoadMusicStream("sounds/Correr_zombies_nivel.mp3");
    snd.refugio_e = LoadSound("sounds/Entrada_Refugio.mp3");
    snd.municion = LoadSound("sounds/Abre_municiones.mp3");
    snd.zom_hit = LoadSound("sounds/Zombie_hit.mp3");
    snd.menu = LoadMusicStream("sounds/Menu.mp3");
    snd.refugio_m = LoadMusicStream("sounds/Refugio_Seguro.mp3");

    SetSoundVolume(snd.zom_hit, 0.8f);
    SetSoundVolume(snd.refugio_e, 0.8f);
    SetMusicVolume(snd.menu, 0.5f);
    SetMusicVolume(snd.refugio_m, 0.5f);
    SetMusicVolume(snd.zom_corre, 0.5f);
    PlayMusicStream(snd.menu);
    PlayMusicStream(snd.refugio_m);
    PlayMusicStream(snd.zom_corre);
    PauseMusicStream(snd.refugio_m);
    PauseMusicStream(snd.zom_corre);

    sTitem armas[9];

    // cuchillo 1
    armas[0].icono = LoadTexture("sprites/cuchillo_1.png");
    // sprite
    armas[0].sprite = LoadTexture("sprites/cuchillo_sprite.png");
    armas[0].ataque = 3;
    armas[0].capacidad = 999;
    armas[0].carga = 999;
    // cuchillo 2
    //
    // pistola 1
    //
    // pistola 2
    armas[3].icono = LoadTexture("sprites/mauser_c96.png");
    armas[3].ataque = 8;
    armas[3].capacidad = 15;

    // pistola 3
    armas[4].icono = LoadTexture("sprites/magnum.png");
    armas[4].ataque = 10;
    armas[4].capacidad = 20;
    // tmp
    armas[5].icono = LoadTexture("sprites/tmp.png");
    armas[5].ataque = 3;
    armas[5].capacidad = 50;
    // escopeta 1
    armas[6].icono = LoadTexture("sprites/escopeta_1.png");
    armas[6].ataque = 12;
    armas[6].capacidad = 5;
    // escopeta 2
    armas[7].icono = LoadTexture("sprites/escopeta_tactica.png");
    armas[7].ataque = 19;
    armas[7].capacidad = 5;
    // rifle
    armas[8].icono = LoadTexture("sprites/rifle.png");
    armas[8].ataque = 35;
    armas[8].capacidad = 15;

    sTpcombate pant_combate;
    pant_combate.fondo = LoadTexture("sprites/f_bat.png");
    pant_combate.menu = LoadTexture("sprites/menu_combate.png");
    pant_combate.bloque = LoadTexture("sprites/block.png");

    // arma activa
    int *activo = &jugador.inventario.activo;
    *activo = 0;
    int zom = 0;
    char mon[15];
    jugador.vida_max = 25;
    jugador.vida = 25;
    jugador.dinero = 0;

    for (i = 0; i < 12; i++)
    {
        zombie[i].status = 1;
        if (i < 3)
        {
            zombie[i].zom = LoadTexture("sprites/zom1_sheet.png");
            zombie[i].sprite = LoadTexture("sprites/zom1.png");
            zombie[i].vida = 20;
            zombie[i].vida_max = 20;
            zombie[i].ataque = 5;
        }
        else
        {
            if (i < 6)
            {
                zombie[i].zom = LoadTexture("sprites/zom2_sheet.png");
                zombie[i].sprite = LoadTexture("sprites/zom2.png");
                zombie[i].vida = 30;
                zombie[i].vida_max = 30;
                zombie[i].ataque = 7;
            }

            else
            {
                if (i < 9)
                {
                    zombie[i].zom = LoadTexture("sprites/zom3_sheet.png");
                    zombie[i].sprite = LoadTexture("sprites/zom3.png");
                    zombie[i].vida = 40;
                    zombie[i].vida_max = 40;
                    zombie[i].ataque = 9;
                }
                else
                {
                    zombie[i].zom = LoadTexture("sprites/zom4_sheet.png");
                    zombie[i].sprite = LoadTexture("sprites/zom4.png");
                    zombie[i].vida = 50;
                    zombie[i].vida_max = 50;
                    zombie[i].ataque = 10;
                }
            }
        }

        zombie[i].pos.x = GetScreenWidth() / 2.0f;
        zombie[i].pos.y = (GetScreenHeight() / 2.0f) - 250.0f;

        // animacion inicio //
        zombie[i].anim.total_frames = 4;
        // inicia las animaciones en un frame aleatorio para que no se repitan
        zombie[i].timer = 0.0f;
        zombie[i].anim.frame_actual = GetRandomValue(0, 3);
        zombie[i].anim.timer = 0.0f;
        zombie[i].anim.velAnim = 0.15f;

        // recortes del spritesheet //
        float anchoFrame = (float)zombie[i].zom.width / 4;

        zombie[i].anim.frameRec = (Rectangle){
            zombie[i].anim.frame_actual * anchoFrame,
            0.0f, anchoFrame, (float)zombie[i].zom.height};
    }
    init_zombies(zombie, 12, map);

    // Loop principal
    while (!WindowShouldClose() && band.main != 6)
    {
        if (band.main == 0)
        {
            PauseMusicStream(snd.refugio_m);
            PauseMusicStream(snd.zom_corre);
            ResumeMusicStream(snd.menu);
            UpdateMusicStream(snd.menu);
            menu_principal(&posf, &band, green, map.flecha, back_menu);
            jugador.pos.x = w / 2.0f;
            jugador.pos.y = h / 2.0f;
        }
        else
        {
            if (band.main == 4)
            {
                // --- ESTADO: GAME OVER ---
                PauseMusicStream(snd.zom_corre);
                PauseMusicStream(snd.refugio_m);

                BeginDrawing();
                // PRIMERO SE DIBUJA EL FONDO
                DrawTexturePro(map.fondo, (Rectangle){0, 0, (float)map.fondo.width, (float)map.fondo.height},
                               (Rectangle){0, 0, w, h}, (Vector2){0, 0}, 0.0f, WHITE);

                // CAPA ROJA SEMITRANSPARENTE
                DrawRectangle(0, 0, (int)w, (int)h, Fade(RED, 0.6f));
                DrawText("GAME OVER", (int)(w * 0.28f), (int)(h * 0.38f), 150, BLACK);
                DrawText("PRESIONE ENTER PARA CONTINUAR", (int)(w * 0.115f), (int)(h * 0.75f), 80, BLACK);

                if (IsKeyPressed(KEY_ENTER))
                {
                    band.main = 0;
                    band.nivel = 1; // SE REINICIA EL JUEGO
                }
            }
            else
            {

                if (band.refugio)
                {
                    PauseMusicStream(snd.menu);
                    PauseMusicStream(snd.zom_corre);
                    ResumeMusicStream(snd.refugio_m);
                    UpdateMusicStream(snd.refugio_m);
                    refugio(&band, &jugador, map, green, fondoRefugio);
                }
                else
                {
                    PauseMusicStream(snd.menu);
                    PauseMusicStream(snd.refugio_m);
                    ResumeMusicStream(snd.zom_corre);
                    UpdateMusicStream(snd.zom_corre);
                    switch (band.nivel)
                    {
                    case 1:

                        if (band.batalla)
                        {
                            batalla(&posf, &band, green, map.flecha, &jugador, activo, armas, zombie, &zom, pant_combate);
                        }
                        else
                        {
                            nivel1(&band, &jugador, green, map, zombie, &zom);
                        }
                        break;
                    case 2:
                        if (band.batalla)
                        {
                            batalla(&posf, &band, green, map.flecha, &jugador, activo, armas, zombie, &zom, pant_combate);
                        }
                        else
                        {
                            nivel2(&band, &jugador, green, map, zombie, &zom);
                        }
                        break;
                    case 3:
                        if (band.batalla)
                        {
                            batalla(&posf, &band, green, map.flecha, &jugador, activo, armas, zombie, &zom, pant_combate);
                        }
                        else
                        {
                            nivel3(&band, &jugador, green, map, zombie, &zom);
                        }
                        break;
                    case 4:
                        if (band.batalla)
                        {
                            batalla(&posf, &band, green, map.flecha, &jugador, activo, armas, zombie, &zom, pant_combate);
                        }
                        else
                        {
                            nivel4(&band, &jugador, green, map, zombie, &zom);
                        }
                        break;
                    case 5:
                        if (band.batalla)
                        {
                            batalla(&posf, &band, green, map.flecha, &jugador, activo, armas, zombie, &zom, pant_combate);
                        }
                        else
                        {
                            nivel5(&band, &jugador, green, map, zombie, &zom);
                        }
                        break;
                    }
                }
                // DIBUJO DE BARRA DE VIDA
                Rectangle source = {0.0f, 0.0f, (float)jugador.barra.width, (float)jugador.barra.height};
                Rectangle destin = {20.0f, 20.0f, (float)jugador.barra.width * 3.0f, (float)jugador.barra.height * 3.0f};
                Rectangle ini = {0.0f, 0.0f, (float)jugador.relleno.width, (float)jugador.relleno.height};
                Rectangle fin = {116.5f, 20.0f, ((float)jugador.relleno.width * ((jugador.vida * 3.0f) / jugador.vida_max)), (float)jugador.relleno.height * 3.0f};
                Rectangle emp = {0.0f, 0.0f, (float)jugador.bolsa_m.width, (float)jugador.bolsa_m.height};
                Rectangle term = {25.0f, 110.0f, (float)jugador.bolsa_m.width * 2.0f, (float)jugador.bolsa_m.height * 2.0f};
                DrawTexturePro(jugador.barra, source, destin, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                DrawTexturePro(jugador.relleno, ini, fin, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                DrawTexturePro(jugador.bolsa_m, emp, term, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
                sprintf(mon, "X %d", jugador.dinero);
                DrawText(mon, 110, 120, 45, WHITE);
            }
        }

        EndDrawing();
    }

    // Descarga de texturas
    UnloadTexture(jugador.player);
    UnloadTexture(jugador.bolsa_m);
    UnloadTexture(jugador.relleno);
    UnloadTexture(jugador.barra);
    UnloadTexture(map.flecha);
    UnloadTexture(map.menu_int);
    UnloadTexture(back_menu);
    UnloadTexture(map.fondo);
    UnloadMusicStream(snd.menu);
    UnloadSound(snd.municion);
    UnloadSound(snd.refugio_e);
    UnloadMusicStream(snd.refugio_m);
    UnloadMusicStream(snd.zom_corre);
    UnloadSound(snd.zom_hit);
    for (i = 0; i < 12; i++)
    {
        UnloadTexture(zombie[i].zom);
        UnloadTexture(zombie[i].sprite);
    }

    UnloadTexture(armas[0].icono);
    UnloadTexture(armas[3].icono);
    UnloadTexture(armas[4].icono);
    UnloadTexture(armas[5].icono);
    UnloadTexture(armas[6].icono);
    UnloadTexture(armas[7].icono);
    UnloadTexture(armas[8].icono);
    UnloadTexture(fondoRefugio);

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
//*********************************************************************
void menu_principal(Vector2 *posf, sTband *band, Color green, Texture2D flecha, Texture2D background)
{
    float anchoFlecha = (float)GetScreenWidth() * 0.03f;
    float altoFlecha = (float)GetScreenHeight() * 0.06f;

    // Movimiento de seleccionador
    mov_flechita(posf, band);

    // Inicia el dibujado
    BeginDrawing();
    ClearBackground(green);

    Rectangle sourceRec = {0.0f, 0.0f, (float)flecha.width, (float)flecha.height};

    Rectangle destRec = {posf->x, posf->y, anchoFlecha, altoFlecha};

    // 1. Origen: Tomamos la imagen de fondo completa
    Rectangle sourceBackground = {0.0f, 0.0f, (float)background.width, (float)background.height};

    // 2. Destino: Forzamos que se dibuje desde la esquina (0,0) con un tamaño de 800x800
    Rectangle destBackground = {0.0f, 0.0f, (float)GetScreenWidth(), (float)GetScreenHeight()};

    // 3. Origen de rotación (esquina superior izquierda)
    Vector2 bgOrigin = {0.0f, 0.0f};

    // 4. Dibujar el fondo estirado/ajustado a 800x800
    DrawTexturePro(background, sourceBackground, destBackground, bgOrigin, 0.0f, WHITE);

    // Dibujar el sprite usando DrawTextureRec en lugar de DrawCircle
    Vector2 origin = {0.0f, 0.0f};
    DrawTexturePro(flecha, sourceRec, destRec, origin, 0.0f, WHITE);
}
//*********************************************************************
void menu_interno(sTband *band, Texture2D menu, Texture2D flecha)
{
    float anch = (float)GetScreenWidth();
    float alt = (float)GetScreenHeight();
    static Vector2 pos;

    if (IsKeyPressed(KEY_UP))
    {
        (band->menu)--;
        if (band->menu < 1)
        {
            (band->menu) = 4;
        }
    }
    else
    {
        if (IsKeyPressed(KEY_DOWN))
        {
            (band->menu)++;
            if (band->menu > 4)
            {
                (band->menu) = 1;
            }
        }
    }

    if (band->menu == 1)
    {
        pos.x = anch * 0.375f;
        pos.y = alt * 0.355f;
    }
    else
    {
        if (band->menu == 2)
        {
            pos.x = anch * 0.375f;
            pos.y = alt * 0.46f;
        }
        else
        {
            if (band->menu == 3)
            {
                pos.x = anch * 0.375f;
                pos.y = alt * 0.56f;
            }
            else
            {
                pos.x = anch * 0.375f;
                pos.y = alt * 0.67f;
            }
        }
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        if (band->menu == 1)
        {
            band->pausa = 0;
        }
        else
        {
            if (band->menu == 2)
            {
                // Inventario
                band->pausa = 0;
            }
            else
            {
                if (band->menu == 3)
                {
                    // Ajustes
                    band->inv = 1;
                }
                else
                {
                    band->main = 0;
                    band->pausa = 0;
                }
            }
        }
    }
    if (IsKeyPressed(KEY_TAB))
    {
        band->pausa = 0;
    }

    Rectangle sourceRec = {0.0f, 0.0f, (float)flecha.width, (float)flecha.height};

    Rectangle destRec = {pos.x, pos.y, anch * 0.03f, alt * 0.06f};

    // 1. Origen: Tomamos la imagen de fondo completa
    Rectangle sourceBackground = {0.0f, 0.0f, (float)menu.width, (float)menu.height};

    // 2. Destino: Forzamos que se dibuje desde la esquina (0,0) con un tamaño de 800x800
    Rectangle destBackground = {anch * 0.35f, alt * 0.10f, anch * 0.35f, alt * 0.8f};

    // 3. Origen de rotación (esquina superior izquierda)
    Vector2 origin = {0.0f, 0.0f};

    // 4. Dibujar el fondo estirado/ajustado a 800x800
    DrawTexturePro(menu, sourceBackground, destBackground, origin, 0.0f, WHITE);
    DrawTexturePro(flecha, sourceRec, destRec, origin, 0.0f, WHITE);
}
//*********************************************************************
void refugio(sTband *band, sTplayer *jugador, sTmapa map, Color green, Texture2D fondoRefugio)
{
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();
    float anchoJ = 50.0f;
    float altoJ = 80.0f;

    // 1. Movimiento libre del jugador (pasamos NULL y 0 paredes)

    if (!band->pausa)
    {
        mov_jugador_colision(&(jugador->pos), map.paredes, map.mParedes);
    }

    // 2. Zona de salida en la parte inferior para regresar a la calle (Nivel 1)
    Rectangle entradaRefugio = {w * 0.36f, h * 0.97f, w * 0.27f, h * 0.03f};
    Rectangle salidaRefugio = {w * 0.36f, 0.0f, w * 0.27f, h * 0.03f};
    Rectangle tienda = {w * 0.25f, h * 0.385f, w * 0.15f, h * 0.15f};
    Rectangle inventario = {w * 0.65f, h * 0.385f, w * 0.10f, h * 0.15f};
    Rectangle destRec = {jugador->pos.x, jugador->pos.y, anchoJ, altoJ};

    if (CheckCollisionRecs(destRec, entradaRefugio))
    {
        band->nivel -= 1;
        band->refugio = 0;
        jugador->pos.y = h * 0.06f;
    }
    else
    {
        if (CheckCollisionRecs(destRec, salidaRefugio))
        {
            band->refugio = 0;
            jugador->pos.y = h * 0.85f;
        }
    }

    // 3. Dibujado del refugio
    BeginDrawing();
    ClearBackground(green);

    Rectangle sourceBg = {0.0f, 0.0f, (float)fondoRefugio.width, (float)fondoRefugio.height};
    Rectangle destBg = {0.0f, 0.0f, w, h};
    DrawTexturePro(fondoRefugio, sourceBg, destBg, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);

    // Dibujar al jugador
    Rectangle sourceRec = {0.0f, 0.0f, (float)jugador->player.width, (float)jugador->player.height};
    DrawTexturePro(jugador->player, sourceRec, destRec, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);

    // Texto opcional de zona segura
    DrawText("ZONA SEGURA - REFUGIO", 30, h * 0.95, 30, GREEN);

    if (band->pausa)
    {
        menu_interno(band, map.menu_int, map.flecha);
    }
    else
    {
        if (IsKeyPressed(KEY_TAB))
        {
            band->pausa = 1;
        }
    }

    DrawRectangleLinesEx(tienda, 3.0f, GREEN);
    DrawRectangleLinesEx(inventario, 3.0f, GREEN);

    // (Opcional) Ver el rectángulo verde de salida del refugio
    DrawRectangleLinesEx(entradaRefugio, 3.0f, GREEN);
    DrawRectangleLinesEx(salidaRefugio, 3.0f, GREEN);

    for (int i = 0; i < 4; i++)
    {
        DrawRectangleLinesEx(map.paredes[i], 3.0f, RED);
    }
    for (int i = 0; i < 4; i++)
    {
        DrawRectangleLinesEx(map.salidas[i], 3.0f, GREEN);
    }
}
//*********************************************************************
void nivel1(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy zombie[], int *zom)
{
    //float w = (float)GetScreenWidth();
    //float h = (float)GetScreenHeight();

    zombie[0].status = 0;
    zombie[4].status = 0;
    zombie[8].status = 0;
    zombie[11].status = 0;

    nivel_general(band, jugador, green, map, zombie, zom);

    if (band->pausa)
    {
        menu_interno(band, map.menu_int, map.flecha);
    }
    else
    {
        if (IsKeyPressed(KEY_TAB))
        {
            band->pausa = 1;
        }
    }

    // ---------------------------------------------------------------------
    //DrawText(TextFormat("X: %.2f  Y: %.2f", (float)GetMouseX() / w, (float)GetMouseY() / h), 20, 70, 25, YELLOW);
    
}
//*********************************************************************
void nivel2(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy zombie[], int *zom)
{
    //float w = (float)GetScreenWidth();
    //float h = (float)GetScreenHeight();

    nivel_general(band, jugador, green, map, zombie, zom);

    if (band->pausa)
    {
        menu_interno(band, map.menu_int, map.flecha);
    }
    else
    {
        if (IsKeyPressed(KEY_TAB))
        {
            band->pausa = 1;
        }
    }

    // ---------------------------------------------------------------------
    //DrawText(TextFormat("X: %.2f  Y: %.2f", (float)GetMouseX() / w, (float)GetMouseY() / h), 20, 70, 25, YELLOW);
   // DrawText("[ ARMA ACTIVA ]", w * 0.85, 60, 30, WHITE);
    //DrawText("MENU: [TAB]", w * 0.9, 100, 30, WHITE);
    //DrawText("NIVEL 2", w * 0.89, 10, 50, WHITE);
    //DrawText("MISION: ACABAR A TODOS LOS ZOMBIES", 30, h * 0.95, 30, WHITE);
}
//*********************************************************************
void nivel3(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy zombie[], int *zom)
{
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();

    nivel_general(band, jugador, green, map, zombie, zom);

    if (band->pausa)
    {
        menu_interno(band, map.menu_int, map.flecha);
    }
    else
    {
        if (IsKeyPressed(KEY_TAB))
        {
            band->pausa = 1;
        }
    }

    // ---------------------------------------------------------------------
    //DrawText(TextFormat("X: %.2f  Y: %.2f", (float)GetMouseX() / w, (float)GetMouseY() / h), 20, 70, 25, YELLOW);
    DrawText("[ ARMA ACTIVA ]", w * 0.85, 60, 30, WHITE);
    DrawText("MENU: [TAB]", w * 0.9, 100, 30, WHITE);
    DrawText("NIVEL 3", w * 0.89, 10, 50, WHITE);
    DrawText("MISION: SOBREVIVE AL INCENDIO", 30, h * 0.95, 30, WHITE);
}
//*********************************************************************
void nivel4(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy zombie[], int *zom)
{
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();

    nivel_general(band, jugador, green, map, zombie, zom);

    if (band->pausa)
    {
        menu_interno(band, map.menu_int, map.flecha);
    }
    else
    {
        if (IsKeyPressed(KEY_TAB))
        {
            band->pausa = 1;
        }
    }

    // ---------------------------------------------------------------------
    //DrawText(TextFormat("X: %.2f  Y: %.2f", (float)GetMouseX() / w, (float)GetMouseY() / h), 20, 70, 25, YELLOW);
    DrawText("[ ARMA ACTIVA ]", w * 0.85, 60, 30, WHITE);
    DrawText("MENU: [TAB]", w * 0.9, 100, 30, WHITE);
    DrawText("NIVEL 4", w * 0.89, 10, 50, WHITE);
    DrawText("MISION: SOBREVIVE AL INCENDIO", 30, h * 0.95, 30, WHITE);
}
//*********************************************************************
void nivel5(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy zombie[], int *zom)
{
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();

    if (!band->pausa)
    {
        // Movimientos de jugador y zombis
        mov_jugador_colision(&(jugador->pos), map.paredes, map.mParedes);

        for (int i = 0; i < 12; i++)
        {
            mov_zombie_colision(&zombie[i], 1.0f, map.paredes, map.mParedes);
        }
    }

    // Dibujado
    BeginDrawing();
    ClearBackground(green);

    Rectangle sourceRec = {0.0f, 0.0f, (float)jugador->player.width, (float)jugador->player.height};

    float nuevoAncho = 50.0f;
    float nuevoAlto = 80.0f;
    Rectangle destRec = {jugador->pos.x, jugador->pos.y, nuevoAncho, nuevoAlto};

    Rectangle sourceBackground = {0.0f, 0.0f, (float)map.fondo.width, (float)map.fondo.height};
    Rectangle destBackground = {0.0f, 0.0f, w, h};
    Vector2 origen = {0.0f, 0.0f};

    // 1. PRIMERO se dibujan el fondo y el jugador
    DrawTexturePro(map.fondo, sourceBackground, destBackground, origen, 0.0f, WHITE);
    DrawTexturePro(jugador->player, sourceRec, destRec, origen, 0.0f, WHITE);

    // 2. Se dibujan los zombis encima del fondo
    for (int j = 0; j < 12; j++)
    {
        if (zombie[j].status)
        {
            // se llama la funcion para empezar el ciclo de los frames
            animacion(&zombie[j].anim);

            Rectangle destinoRec = {zombie[j].pos.x, zombie[j].pos.y, nuevoAncho, nuevoAlto};

            if (CheckCollisionRecs(destRec, destinoRec))
            {
                band->batalla = 1;
                *zom = j;
            }

            DrawTexturePro(zombie[j].zom, zombie[j].anim.frameRec, destinoRec, origen, 0.0f, WHITE);
        }
    }

    if (band->pausa)
    {
        menu_interno(band, map.menu_int, map.flecha);
    }
    else
    {
        if (IsKeyPressed(KEY_TAB))
        {
            band->pausa = 1;
        }
    }

    // Si toca la salida de arriba (índice 0), entra al refugio
    if (CheckCollisionRecs(destRec, map.salidas[0]))
    {
        // band->nivel += 1;
        // band->refugio = 1;
        // pos->y = h * 0.80f; // Aparece en la parte de abajo del refugio
        DrawText("NIVEL FINAL", 250, 20, 30, WHITE);
    }
    else
    {
        if (CheckCollisionRecs(destRec, map.salidas[1]))
        {
            // Pendiente cambio de nivel
            if (band->nivel != 1)
            {
                jugador->pos.y = h * 0.06f;
                band->refugio = 1;
                // band->nivel -= 1;
            }
        }
        else
        {
            if (CheckCollisionRecs(destRec, map.salidas[2]))
            {
                // Pendiente cambio de nivel
                jugador->pos.x = w * 0.94f;
            }
            else
            {
                if (CheckCollisionRecs(destRec, map.salidas[3]))
                {
                    jugador->pos.x = w * 0.06f;
                    band->refugio = 1;
                }
            }
        }
    }

    // --- MODO DEPURACIÓN: Borra este bloque cuando ya estén calibradas ---
    for (int i = 0; i < 4; i++)
    {
        DrawRectangleLinesEx(map.paredes[i], 3.0f, RED);
    }
    for (int i = 0; i < 4; i++)
    {
        DrawRectangleLinesEx(map.salidas[i], 3.0f, GREEN);
    }

    // ---------------------------------------------------------------------
    //DrawText(TextFormat("X: %.2f  Y: %.2f", (float)GetMouseX() / w, (float)GetMouseY() / h), 20, 70, 25, YELLOW);
    DrawText("[ ARMA ACTIVA ]", w * 0.85, 60, 30, WHITE);
    DrawText("MENU: [TAB]", w * 0.9, 100, 30, WHITE);
    DrawText("NIVEL 5", w * 0.89, 10, 50, WHITE);
    DrawText("MISION: SOBREVIVE AL INCENDIO", 30, h * 0.95, 30, WHITE);
}
//*********************************************************************