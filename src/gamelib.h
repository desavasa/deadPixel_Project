// Equipo desarrollador - fundador
// Juego
// Viernes 07 de noviembre de 2026
// VERSIÓN 1.0
// ACTUALIZACIONES:
// 07-11-2026 -> Se creó la librería y se probaron funciones útiles.
// 20-11-2026 -> Se borraron las funciones y se optó por agregar sólo reutilizables.
// 25-11-2026 -> Se agregaron estructuras, funciones de colisión y movimiento.

#include <raylib.h>
#include <stdio.h>

// structs
enum armas
{
    cuchillo,
    magnum,
    escopeta1,
    escopeta2,
    tmp,
    rifle
};

enum objetos
{
    botiquin,
    comida,
    cartuchos
};

typedef struct _banderas
{
    int main;
    int nivel;
    int refugio;
    int batalla;
    int menu;
    int inv;
    int pausa;
} sTband;

typedef struct _frames
{
    int frame_actual;
    int total_frames;
    float velAnim;
    Rectangle frameRec;
    float timer;
} sTframes;

typedef struct _items
{
    // contenendor generico ; falta decidir funcionamiento y otras cosas
    // aqui se contendran las propiedades de cada item
    int ataque;
    int capacidad;
    int carga;
    Texture2D icono;
    Texture2D sprite;
} sTitem;

typedef struct _inv
{
    // guarda el indice del arma activa
    int activo;
    //
    sTitem bolsa[8];
    sTitem almacenamiento[16];
} sTinv;

typedef struct _sonidos
{
    Sound refugio_e;
    Sound zom_hit;
    Sound municion;
    Music menu;
    Music zom_corre;
    Music refugio_m;
} sTsnd;

typedef struct _pantalla_combate
{
    Texture2D fondo;
    Texture2D menu;
    Texture2D bloque;

} sTpcombate;

typedef struct _player
{
    int vida_max;
    int vida;
    int nivel;
    int arma;
    int dinero;
    sTinv inventario;
    Vector2 pos;
    Texture2D player;
    Texture2D barra;
    Texture2D relleno;
    Texture2D bolsa_m;
    sTframes anim;
} sTplayer;

typedef struct _enemy
{
    int status;
    int vida_max;
    int vida;
    int ataque;
    int tipo;
    float timer;
    Vector2 pos;
    Vector2 dir;
    Texture2D sprite;
    Texture2D zom;
    sTframes anim;
} sTenemy;

typedef struct _mapa
{
    Texture2D fondo;
    Texture2D menu_int;
    Texture2D flecha;
    Rectangle paredes[4];
    int mParedes;
    Rectangle salidas[4];
    int mSalidas;
    int destSalida[4];
} sTmapa;

// PROTOTIPOS

// Jugador
void mov_jugador(Vector2 *pos);
bool chocaConParedes(Rectangle hitbox, Rectangle paredes[], int totalParedes);
void mov_jugador_colision(Vector2 *pos, Rectangle paredes[], int totalParedes);
// Menú
void mov_flechita(Vector2 *posf, sTband *band);
void mov_flecha_batalla(Vector2 *posf, sTband *band, sTplayer *jugador, sTenemy *zombie, sTitem armas[]);
void ataque_jugador(sTplayer *jugador, sTenemy *zombie, sTitem armas[]);
void ataque_enemigo(sTplayer *jugador, sTenemy *zombie);
void batalla(Vector2 *posf, sTband *band, Color green, Texture2D flecha, sTplayer *jugador, int *activo, 
    sTitem armas[], sTenemy zombie[], int *zombie_activo, sTpcombate pant_combate);
// Zombies
void init_zombies(sTenemy zombie[], int total, sTmapa map);
void mov_zombie_colision(sTenemy *zombie, float velocidad, Rectangle paredes[], int totalParedes);
// Animaciones generales
void animacion(sTframes *z);
// Niveles en particular
int nivel_general(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy zombie[], int *zom);

// No hay main.

// DESARROLLO DE FUNCIONES
//*********************************************************
// Funciones para jugador principal
//*********************************************************
void mov_jugador(Vector2 *pos)
{
    if (IsKeyDown(KEY_RIGHT))
    {
        pos->x += 3.0f;
    }
    else
    {
        if (IsKeyDown(KEY_LEFT))
        {
            pos->x -= 3.0f;
        }
        else
        {
            if (IsKeyDown(KEY_UP))
            {
                pos->y -= 3.0f;
            }
            else
            {
                if (IsKeyDown(KEY_DOWN))
                {
                    pos->y += 3.0f;
                }
            }
        }
    }
}
//*********************************************************
bool chocaConParedes(Rectangle hitbox, Rectangle paredes[], int totalParedes)
{
    for (int i = 0; i < totalParedes; i++)
    {
        if (CheckCollisionRecs(hitbox, paredes[i]))
        {
            return true;
        }
    }
    return false;
}
//*********************************************************
void mov_jugador_colision(Vector2 *pos, Rectangle paredes[], int totalParedes)
{
    float ancho = 50.0f;
    float alto = 80.0f;
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();
    float prevX = pos->x;
    float prevY = pos->y;

    mov_jugador(pos);

    // Se acomoda la hitbox del personaje para que esté en sus piernas.
    Rectangle hitboxX = {pos->x + 10.0f, pos->y + (alto * 0.5f), ancho - 20.0f, alto * 0.5f};
    // Se acomoda la hitbox en la cabeza del jugador.
    Rectangle hitboxY = {pos->x + 10.0f, pos->y + (alto * 0.5f), ancho - 20.0f, alto * 0.5f};

    // 1. Movimiento en Eje X
    if (chocaConParedes(hitboxX, paredes, totalParedes))
    {
        pos->x = prevX; // Cancela el movimiento en X si choca, regresando a su estado previo.
    }
    else
    {
        if (pos->x > w - ancho)
        {
            pos->x = prevX;
        }
        else
        {
            if (pos->x < 0)
            {
                pos->x = prevX;
            }
        }
    }

    // 2. Movimiento en Eje Y
    if (chocaConParedes(hitboxY, paredes, totalParedes))
    {
        pos->y = prevY; // Cancela el movimiento en Y si choca, regresando a su estado previo.
    }
    else
    {
        if (pos->y > h - alto)
        {
            pos->y = prevY;
        }
        else
        {
            if (pos->y < 0)
            {
                pos->y = prevY;
            }
        }
    }
}

//*********************************************************
// Funciones de menú
//*********************************************************
void mov_flechita(Vector2 *posf, sTband *band)
{
    float anchoPantalla = (float)GetScreenWidth();
    float altoPantalla = (float)GetScreenHeight();

    if (IsKeyPressed(KEY_UP))
    {
        (band->menu)--;
        if (band->menu < 1)
        {
            (band->menu) = 3;
        }
        else
        {
            if (band->menu > 3)
            {
                (band->menu) = 1;
            }
        }
    }
    else
    {
        if (IsKeyPressed(KEY_DOWN))
        {
            (band->menu)++;
            if (band->menu > 3)
            {
                (band->menu) = 1;
            }
            else
            {
                if (band->menu < 1)
                {
                    (band->menu) = 3;
                }
            }
        }
    }

    if (band->menu == 1)
    {
        posf->x = anchoPantalla * 0.74f;
        posf->y = altoPantalla * 0.676f;
    }
    else
    {
        if (band->menu == 2)
        {
            posf->x = anchoPantalla * 0.82f;
            posf->y = altoPantalla * 0.775f;
        }
        else
        {
            posf->x = anchoPantalla * 0.78f;
            posf->y = altoPantalla * 0.870f;
        }
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        if (band->menu == 1)
        {
            if (band->nivel == 0)
                band->nivel = 1; // Asegura que siempre arranque en el Nivel 1
            band->refugio = 0;   // Por si regresaste al menú estando dentro del refugio
            band->batalla = 0;   // Por si regresaste estando en batalla
            band->main = 1;
            band->pausa = 0;
        }
        else
        {
            if (band->menu == 2)
            {
                band->main = 6;
            }
            else
            {
                band->main = 3;
            }
        }
    }
}
//*********************************************************
void mov_flecha_batalla(Vector2 *posf, sTband *band, sTplayer *jugador, sTenemy *zombie, sTitem armas[])
{
    if (IsKeyPressed(KEY_RIGHT))
    {
        band->menu++;
        if (band->menu > 3)
            band->menu = 1;
    }
    else if (IsKeyPressed(KEY_LEFT))
    {
        band->menu--;
        if (band->menu < 1)
            band->menu = 3;
    }

    if (band->menu == 1)
    {
        posf->x = 30.0f;
        posf->y = 890.0f;
    } // Atacar
    else if (band->menu == 2)
    {
        posf->x = 410.0f;
        posf->y = 890.0f;
    } // Inventario
    else
    {
        posf->x = 790.0f;
        posf->y = 890.0f;
    } // Escapar

    if (IsKeyPressed(KEY_ENTER))
    {
        if (band->menu == 1)
        {
            ataque_jugador(jugador, zombie, armas);
            if (zombie->vida > 0)
            {
                ataque_enemigo(jugador, zombie);
            }
        }
        else if (band->menu == 2)
        {
            // abrir inventario
        }
        else
        {
            band->batalla = 0;
            zombie->pos.x = GetScreenWidth() / 4.0f;
            zombie->pos.y = GetScreenHeight() / 4.0f;
        }
    }
}
//********************************************************
void ataque_jugador(sTplayer *jugador, sTenemy *zombie, sTitem armas[])
{
    int *activo = &jugador->inventario.activo;
    sTitem *arma = &armas[*activo];
    int dano = 0;
    if (arma->carga > 0)
    {
        dano = arma->ataque + GetRandomValue(10, 15);
        arma->carga -= 1;
    }
    zombie->vida -= dano;
}

void ataque_enemigo(sTplayer *jugador, sTenemy *zombie)
{
    int dano;
    dano = zombie->ataque + GetRandomValue(0, 7);
    jugador->vida -= dano;
}
// modificar la funcion par que reciba los parametros correspondientes
void batalla(Vector2 *posf, sTband *band, Color green, Texture2D flecha, sTplayer *jugador, int *activo, sTitem armas[], sTenemy zombie[], int *zombie_activo, sTpcombate pant_combate)
{
    static int i;
    char msj[40];

    Texture2D arma_activa = armas[*activo].icono;
    Texture2D arma_sprite = armas[*activo].sprite;
    Texture2D zombie_actual = zombie[*zombie_activo].sprite;
    sTenemy *enemigo = &zombie[*zombie_activo];

    if (enemigo->vida > 0)
    {
        i = 0;
        mov_flecha_batalla(posf, band, jugador, enemigo, armas);

        if (jugador->vida <= 0)
        {
            jugador->vida = 25;
            band->main = 4;
            band->batalla = 0;
            band->pausa = 0;
            jugador->pos.x = GetScreenWidth() / 2.0f;
            jugador->pos.y = GetScreenHeight() / 2.0f;
        }
    }
    else
    {
        // El enemigo ya murió: solo avanzamos los mensajes con ENTER
        if (IsKeyPressed(KEY_ENTER))
        {
            i++;
            if (i > 3)
            {
                zombie[*zombie_activo].status = 0;
                jugador->pos.x = GetScreenWidth() / 2.0f;
                jugador->pos.y = GetScreenHeight() / 2.0f;
                band->batalla = 0;
                jugador->dinero += 5;
                i = 0;
            }
        }
    }

    float anchoFlecha = (float)GetScreenWidth() * 0.03f;
    float altoFlecha = (float)GetScreenHeight() * 0.06f;
    ////////////////falta descargar texturas

    // Inicia el dibujado
    BeginDrawing();
    ClearBackground(green);

    Rectangle sourceflecha = {0.0f, 0.0f, (float)flecha.width, (float)flecha.height};
    Rectangle destflecha = {posf->x, posf->y, anchoFlecha, altoFlecha};

    Rectangle sourceBackground = {0.0f, 0.0f, (float)pant_combate.fondo.width, (float)pant_combate.fondo.height};
    Rectangle destBackground = {0.0f, 0.0f, (float)GetScreenWidth(), (float)GetScreenHeight()};

    Rectangle sourceMenu = {0.0f, 0.0f, (float)pant_combate.menu.width, (float)pant_combate.menu.height};
    Rectangle destMenu = {0.0f, ((float)GetScreenHeight() * 0.7f), (float)GetScreenWidth(), (float)pant_combate.menu.height * 10.0f};

    Rectangle sourceItem = {0.0f, 0.0f, (float)arma_activa.width, (float)arma_activa.height};
    Rectangle destItem = {100.0f, 785.0f, 256.0f, 256.0f};

    Rectangle sourceSprite = {0.0f, 0.0f, (float)arma_sprite.width, (float)arma_sprite.height};
    Rectangle destSprite = {300.0f, 340.0f, 512.0f, 512.0f};

    Rectangle sourceEnemy = {0.0f, 0.0f, (float)zombie_actual.width, (float)zombie_actual.height};
    Rectangle destEnemy = {1375.0f, 80.0f, ((float)zombie_actual.width * 7.5f), ((float)zombie_actual.height * 7.5f)};

    Rectangle sourceBlock = {0.0f, 0.0f, (float)pant_combate.bloque.width, (float)pant_combate.bloque.height};
    Rectangle destBlock = {840.0f, 820.0f, 330.0f, 180.0f};
    Rectangle destinMsjBlock = {GetScreenWidth() * 0.625f, GetScreenHeight() * 0.70f, 715.0f, 320.0f};
    // Rectangle destBlock_player = {1100.0f, 460.0f, 512.0f, 256.0f};

    Vector2 bgOrigin = {0.0f, 0.0f};
    DrawTexturePro(pant_combate.fondo, sourceBackground, destBackground, bgOrigin, 0.0f, WHITE);
    DrawTexturePro(arma_sprite, sourceSprite, destSprite, bgOrigin, 0.0f, WHITE);
    DrawTexturePro(pant_combate.menu, sourceMenu, destMenu, bgOrigin, 0.0f, WHITE);
    DrawTexturePro(arma_activa, sourceItem, destItem, bgOrigin, 0.0f, WHITE);
    
    DrawTexturePro(pant_combate.bloque, sourceBlock, destBlock, bgOrigin, 0.0f, WHITE);
    DrawTexturePro(pant_combate.bloque, sourceBlock, destinMsjBlock, bgOrigin, 0.0f, WHITE);
    // DrawTexturePro(pant_combate.bloque, sourceBlock, destBlock_player, bgOrigin, 0.0f, WHITE);
    //  DrawTexturePro(pant_combate.bloque, sourceBlock, destBlock_enemy, bgOrigin, 0.0f, WHITE);

    DrawTexturePro(flecha, sourceflecha, destflecha, bgOrigin, 0.0f, WHITE);
    // DrawText(TextFormat("VIDA: %.2f", (float)enemigo->vida), 200, 100, 40, RED);
    // DrawText(TextFormat("VIDA: %.2f", (float)enemigo->vida), 1135, 550, 40, RED);
    DrawText("Inventario", 500, 900, 40, GREEN);
    DrawText(TextFormat("Escapar", NULL), 880, 900, 40, GREEN);

    Vector2 bgz = {-100.0f, 200.0f};

    if (enemigo->vida <= 0)
    {
        DrawTexturePro(zombie_actual, sourceEnemy, destEnemy, bgz, 90.0f, WHITE);
        if (i >= 0)
        {
            DrawText("Derrotaste a tu enemigo.", GetScreenWidth() * 0.65, GetScreenHeight() * 0.75, 35, WHITE);
            if (i >= 1)
            {
                sprintf(msj, "Obtienes %d monedas.", 5);
                DrawText(msj, GetScreenWidth() * 0.65, GetScreenHeight() * 0.80, 35, GOLD);
                if (i >= 2)
                {
                    sprintf(msj, "Obtienes %d puntos de experiencia.", 25);
                    DrawText(msj, GetScreenWidth() * 0.65, GetScreenHeight() * 0.85, 35, SKYBLUE);
                    if (i >= 3)
                    {
                        DrawText("Presione ENTER para continuar.", GetScreenWidth() * 0.65, GetScreenHeight() * 0.9, 35, GREEN);
                    }
                }
            }
        }
    }
    else
    {
        DrawTexturePro(zombie_actual, sourceEnemy, destEnemy, bgOrigin, 0.0f, WHITE);
    }
}

//*********************************************************
// Funciones para zombies
//*********************************************************
void init_zombies(sTenemy zombie[], int total, sTmapa map)
{
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();
    float ancho = 50.0f;
    float alto = 80.0f;

    // Zona segura en el centro (donde aparece el jugador indicado desde mov_flechita)
    Rectangle zonaJugador = {(w / 2.0f) - 140.0f, (h / 2.0f) - 140.0f, 330.0f, 360.0f};

    for (int i = 0; i < total; i++)
    {
        zombie[i].timer = (float)GetRandomValue(0, 15) / 10.0f; // Desfase inicial para que no giren todos al mismo tiempo
        zombie[i].dir.x = (float)GetRandomValue(-1, 1);
        zombie[i].dir.y = (float)GetRandomValue(-1, 1);

        bool valida = false;
        int intentos = 0;

        while (!valida && intentos < 500)
        {
            intentos++;

            // Repartir entre calle vertical (pares) y calle horizontal (impares)
            if (i % 2 == 0)
            {
                zombie[i].pos.x = (float)GetRandomValue((int)(w * 0.37f), (int)(w * 0.58f));
                zombie[i].pos.y = (float)GetRandomValue((int)(h * 0.06f), (int)(h * 0.88f));
            }
            else
            {
                zombie[i].pos.x = (float)GetRandomValue((int)(w * 0.04f), (int)(w * 0.90f));
                zombie[i].pos.y = (float)GetRandomValue((int)(h * 0.39f), (int)(h * 0.48f));
            }

            Rectangle rectZom = {zombie[i].pos.x, zombie[i].pos.y, ancho, alto};
            valida = true;

            // 1. Verificar que esté lejos del personaje principal
            if (CheckCollisionRecs(rectZom, zonaJugador))
            {
                valida = false;
            }

            // 2. Verificar que no toque ninguna pared
            if (valida && chocaConParedes(rectZom, map.paredes, map.mParedes))
            {
                valida = false;
            }

            // 3. Verificar que no aparezca encima de otro zombi ya colocado
            for (int j = 0; j < i && valida; j++)
            {
                Rectangle otroZom = {zombie[j].pos.x, zombie[j].pos.y, ancho, alto};
                if (CheckCollisionRecs(rectZom, otroZom))
                {
                    valida = false;
                }
            }
        }
    }
}
//*********************************************************
void mov_zombie_colision(sTenemy *zombie, float velocidad, Rectangle paredes[], int totalParedes)
{
    zombie->timer += GetFrameTime();

    float ancho = 50.0f;
    float alto = 80.0f;
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();

    // Mover en X y rebotar si toca pared o borde
    float prevX = zombie->pos.x;
    zombie->pos.x += zombie->dir.x * velocidad;
    Rectangle hitboxX = {zombie->pos.x + 10.0f, zombie->pos.y + (alto * 0.5f), ancho - 20.0f, alto * 0.5f};

    // Mover en Y y rebotar si toca pared o borde
    float prevY = zombie->pos.y;
    zombie->pos.y += zombie->dir.y * velocidad;
    Rectangle hitboxY = {zombie->pos.x + 10.0f, zombie->pos.y + (alto * 0.5f), ancho - 20.0f, alto * 0.5f};

    // Tiempo del zombie
    if (zombie->timer >= 1.5f)
    {
        zombie->dir.x = (float)GetRandomValue(-1, 1);
        zombie->dir.y = (float)GetRandomValue(-1, 1);

        // Evita que se quede completamente detenido
        if (zombie->dir.x == 0.0f && zombie->dir.y == 0.0f)
        {
            zombie->dir.x = 1.0f;
        }
        zombie->timer = 0.0f;
    }

    // Choque en X
    if (chocaConParedes(hitboxX, paredes, totalParedes))
    {
        zombie->pos.x = prevX;
        zombie->dir.x *= -1.0f;
    }
    else
    {
        if (zombie->pos.x > w - ancho)
        {
            zombie->pos.x = prevX;
            zombie->dir.x *= -1.0f;
        }
        else
        {
            if (zombie->pos.x < 0)
            {
                zombie->pos.x = prevX;
                zombie->dir.x *= -1.0f;
            }
        }
    }

    // Choque en Y
    if (chocaConParedes(hitboxY, paredes, totalParedes))
    {
        zombie->pos.y = prevY;
        zombie->dir.y *= -1.0f;
    }
    else
    {
        if (zombie->pos.y > h - alto)
        {
            zombie->pos.y = prevY;
            zombie->dir.y *= -1.0f;
        }
        else
        {
            if (zombie->pos.y < 0)
            {
                zombie->pos.y = prevY;
                zombie->dir.y *= -1.0f;
            }
        }
    }
}
//*********************************************************
void animacion(sTframes *z)
{
    z->timer += GetFrameTime();

    if (z->timer >= z->velAnim)
    {
        z->timer = 0.0f;
        z->frame_actual++;

        if (z->frame_actual >= z->total_frames)
        {
            // Hace el bucle de la animación.
            z->frame_actual = 0;
        }

        // Actualiza la posición X del rectángulo de recorte.
        z->frameRec.x = (float)z->frame_actual * z->frameRec.width;
    }
}
//*********************************************************
// Funciones para niveles
//*********************************************************
int nivel_general(sTband *band, sTplayer *jugador, Color green, sTmapa map, sTenemy zombie[], int *zom)
{
    float w = (float)GetScreenWidth();
    float h = (float)GetScreenHeight();

    // =========================================================
    // 1. LÓGICA Y MOVIMIENTO DE JUGADOR Y ZOMBIES
    // =========================================================
    if (!band->pausa)
    {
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
                return 0;
            }
            // toma el frame recortado
            DrawTexturePro(zombie[j].zom, zombie[j].anim.frameRec, destinoRec, origen, 0.0f, WHITE);
        }
    }

    // Salidas:
    // indice 0 -> Salida al refugio desde el norte a sur
    // indice 1 -> Salida al refugio desde el sur a norte
    // indice 2 -> Salida a la izquierda
    // indice 3 -> Salida a la derecha
    if (CheckCollisionRecs(destRec, map.salidas[0]))
    {
        band->nivel += 1;
        band->refugio = 1;
        jugador->pos.y = h * 0.80f; // Aparece en la parte de abajo del refugio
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
                    // Pendiente cambio de nivel
                    jugador->pos.x = w * 0.06f;
                }
            }
        }
    }

    DrawText("[ ARMA ACTIVA ]", w * 0.85, 60, 30, WHITE);
    DrawText("MENU: [TAB]", w * 0.9, 100, 30, WHITE);
    DrawText(TextFormat("NIVEL %d", band->nivel), w * 0.89, 10, 50, WHITE);
    DrawText("MISION: ENCONTRAR PRIMER ARMA", 30, h * 0.95, 30, WHITE);

    // --- MODO DEPURACIÓN: Borra este bloque cuando ya estén calibradas ---
    for (int i = 0; i < 4; i++)
    {
        DrawRectangleLinesEx(map.paredes[i], 3.0f, RED);
    }
    for (int i = 0; i < 4; i++)
    {
        DrawRectangleLinesEx(map.salidas[i], 3.0f, GREEN);
    }
    return 0;
}