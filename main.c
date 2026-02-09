/*
 * WWII Combat DS - Nintendo DS FPS Shooter
 * Compilar con devkitARM + libnds
 * 
 * INSTRUCCIONES PARA COMPILAR SIN INSTALAR NADA:
 * 
 * 1. Ve a: https://www.compileonline.com/compile_c_online.php
 *    O usa: https://replit.com (crear cuenta gratuita)
 * 
 * 2. Copia este código completo
 * 
 * 3. Para obtener el .nds:
 *    - Opción A: Usa devkitPro online en https://devkitpro.org/wiki/Getting_Started
 *    - Opción B: Usa un servicio de compilación remota
 * 
 * NOTA: Para compilar realmente a .nds necesitas devkitARM.
 * Este código está listo para ser compilado cuando tengas acceso.
 */

#include <nds.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ============================================
// DEFINICIONES Y ESTRUCTURAS
// ============================================

#define MAX_ENEMIES 16
#define MAX_BULLETS 32
#define MAX_PARTICLES 64
#define SCREEN_WIDTH 256
#define SCREEN_HEIGHT 192

typedef struct {
    int x, y, z;
    int vx, vy, vz;
    int health;
    int active;
} Enemy;

typedef struct {
    int x, y, z;
    int vx, vy, vz;
    int lifetime;
    int active;
} Bullet;

typedef struct {
    int x, y;
    int vx, vy;
    int lifetime;
    int color;
    int active;
} Particle;

typedef struct {
    int x, y, z;
    int angle;
    int health;
    int ammo;
    int maxAmmo;
    int reserveAmmo;
    int score;
    int kills;
    int reloading;
} Player;

typedef struct {
    char name[32];
    int score;
    int kills;
    int deaths;
    int isBot;
} PlayerScore;

// ============================================
// VARIABLES GLOBALES
// ============================================

Player player;
Enemy enemies[MAX_ENEMIES];
Bullet bullets[MAX_BULLETS];
Particle particles[MAX_PARTICLES];
PlayerScore scoreboard[8];

int gameState = 0; // 0=menu, 1=lobby, 2=game, 3=gameover
int touchX, touchY;
int currentWeapon = 0;
int botCount = 8;
int playerCount = 1;

// Weapons data
const char* weaponNames[] = {"M1 GARAND", "THOMPSON", "KAR98K", "MP40", "BAR"};
const int weaponDamage[] = {40, 25, 80, 22, 45};
const int weaponAmmo[] = {8, 30, 5, 32, 20};
const int weaponReserve[] = {64, 120, 30, 128, 100};

// ============================================
// FUNCIONES DE INICIALIZACIÓN
// ============================================

void initPlayer() {
    player.x = 128;
    player.y = 96;
    player.z = 0;
    player.angle = 0;
    player.health = 100;
    player.ammo = weaponAmmo[currentWeapon];
    player.maxAmmo = weaponAmmo[currentWeapon];
    player.reserveAmmo = weaponReserve[currentWeapon];
    player.score = 0;
    player.kills = 0;
    player.reloading = 0;
}

void initEnemies() {
    for(int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].active = 0;
    }
}

void initBullets() {
    for(int i = 0; i < MAX_BULLETS; i++) {
        bullets[i].active = 0;
    }
}

void initParticles() {
    for(int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].active = 0;
    }
}

void initScoreboard() {
    // Player
    strcpy(scoreboard[0].name, "PLAYER");
    scoreboard[0].score = 0;
    scoreboard[0].kills = 0;
    scoreboard[0].deaths = 0;
    scoreboard[0].isBot = 0;
    
    // Bots
    for(int i = 1; i <= botCount; i++) {
        sprintf(scoreboard[i].name, "BOT_%d", i);
        scoreboard[i].score = 0;
        scoreboard[i].kills = 0;
        scoreboard[i].deaths = 0;
        scoreboard[i].isBot = 1;
    }
}

// ============================================
// FUNCIONES DE SPAWN
// ============================================

void spawnEnemy() {
    for(int i = 0; i < MAX_ENEMIES; i++) {
        if(!enemies[i].active) {
            int side = rand() % 4;
            
            if(side == 0) { // top
                enemies[i].x = rand() % SCREEN_WIDTH;
                enemies[i].y = -20;
            } else if(side == 1) { // right
                enemies[i].x = SCREEN_WIDTH + 20;
                enemies[i].y = rand() % SCREEN_HEIGHT;
            } else if(side == 2) { // bottom
                enemies[i].x = rand() % SCREEN_WIDTH;
                enemies[i].y = SCREEN_HEIGHT + 20;
            } else { // left
                enemies[i].x = -20;
                enemies[i].y = rand() % SCREEN_HEIGHT;
            }
            
            enemies[i].z = 0;
            enemies[i].health = 100;
            enemies[i].active = 1;
            break;
        }
    }
}

void spawnParticle(int x, int y, int color) {
    for(int i = 0; i < MAX_PARTICLES; i++) {
        if(!particles[i].active) {
            particles[i].x = x;
            particles[i].y = y;
            particles[i].vx = (rand() % 8) - 4;
            particles[i].vy = (rand() % 8) - 4;
            particles[i].lifetime = 30;
            particles[i].color = color;
            particles[i].active = 1;
            break;
        }
    }
}

// ============================================
// FUNCIONES DE JUEGO
// ============================================

void shoot() {
    if(player.ammo > 0 && !player.reloading) {
        player.ammo--;
        
        for(int i = 0; i < MAX_BULLETS; i++) {
            if(!bullets[i].active) {
                bullets[i].x = player.x;
                bullets[i].y = player.y;
                bullets[i].z = 0;
                
                // Calculate direction based on player angle
                bullets[i].vx = (int)(8 * cosLerp(player.angle));
                bullets[i].vy = (int)(8 * sinLerp(player.angle));
                bullets[i].vz = 0;
                
                bullets[i].lifetime = 60;
                bullets[i].active = 1;
                break;
            }
        }
    }
}

void reload() {
    if(player.reserveAmmo > 0 && player.ammo < player.maxAmmo) {
        player.reloading = 60; // 60 frames = ~1 second
    }
}

void updatePlayer() {
    // Handle reloading
    if(player.reloading > 0) {
        player.reloading--;
        if(player.reloading == 0) {
            int needed = player.maxAmmo - player.ammo;
            int available = (needed < player.reserveAmmo) ? needed : player.reserveAmmo;
            player.ammo += available;
            player.reserveAmmo -= available;
        }
    }
}

void updateEnemies() {
    for(int i = 0; i < MAX_ENEMIES; i++) {
        if(enemies[i].active) {
            // Move towards player
            int dx = player.x - enemies[i].x;
            int dy = player.y - enemies[i].y;
            int dist = (int)sqrt(dx*dx + dy*dy);
            
            if(dist > 0) {
                enemies[i].vx = (dx * 2) / dist;
                enemies[i].vy = (dy * 2) / dist;
                
                enemies[i].x += enemies[i].vx;
                enemies[i].y += enemies[i].vy;
            }
            
            // Check collision with player
            if(abs(enemies[i].x - player.x) < 10 && 
               abs(enemies[i].y - player.y) < 10) {
                player.health -= 5;
                if(player.health <= 0) {
                    gameState = 3; // Game Over
                }
            }
        }
    }
}

void updateBullets() {
    for(int i = 0; i < MAX_BULLETS; i++) {
        if(bullets[i].active) {
            bullets[i].x += bullets[i].vx;
            bullets[i].y += bullets[i].vy;
            bullets[i].lifetime--;
            
            // Check collision with enemies
            for(int j = 0; j < MAX_ENEMIES; j++) {
                if(enemies[j].active) {
                    if(abs(bullets[i].x - enemies[j].x) < 8 &&
                       abs(bullets[i].y - enemies[j].y) < 8) {
                        
                        enemies[j].health -= weaponDamage[currentWeapon];
                        bullets[i].active = 0;
                        
                        // Spawn blood particles (GORE)
                        for(int k = 0; k < 10; k++) {
                            spawnParticle(enemies[j].x, enemies[j].y, RGB15(31,0,0));
                        }
                        
                        if(enemies[j].health <= 0) {
                            enemies[j].active = 0;
                            player.score += 100;
                            player.kills++;
                            scoreboard[0].score = player.score;
                            scoreboard[0].kills = player.kills;
                            
                            // More gore on death
                            for(int k = 0; k < 20; k++) {
                                spawnParticle(enemies[j].x, enemies[j].y, RGB15(20,0,0));
                            }
                        } else {
                            player.score += 10;
                        }
                        
                        break;
                    }
                }
            }
            
            // Deactivate if out of bounds or lifetime expired
            if(bullets[i].x < 0 || bullets[i].x > SCREEN_WIDTH ||
               bullets[i].y < 0 || bullets[i].y > SCREEN_HEIGHT ||
               bullets[i].lifetime <= 0) {
                bullets[i].active = 0;
            }
        }
    }
}

void updateParticles() {
    for(int i = 0; i < MAX_PARTICLES; i++) {
        if(particles[i].active) {
            particles[i].x += particles[i].vx;
            particles[i].y += particles[i].vy;
            particles[i].vy += 1; // Gravity
            particles[i].lifetime--;
            
            if(particles[i].lifetime <= 0) {
                particles[i].active = 0;
            }
        }
    }
}

// ============================================
// FUNCIONES DE RENDERIZADO
// ============================================

void drawMenu() {
    consoleClear();
    iprintf("\n\n");
    iprintf("  ================================\n");
    iprintf("       WWII COMBAT DS\n");
    iprintf("  ================================\n\n");
    iprintf("  [A] CREAR SALA\n");
    iprintf("  [B] UNIRSE A SALA\n");
    iprintf("  [X] OPCIONES\n");
    iprintf("  [Y] SALIR\n\n");
    iprintf("  ================================\n");
    iprintf("  Touch: Seleccionar\n");
    iprintf("  ================================\n");
}

void drawLobby() {
    consoleClear();
    iprintf("\n");
    iprintf("  ================================\n");
    iprintf("       SALA: NORMANDIA\n");
    iprintf("  ================================\n\n");
    iprintf("  Host: PLAYER\n");
    iprintf("  Jugadores: %d/8\n", playerCount);
    iprintf("  Bots: %d\n\n", botCount);
    iprintf("  Mapa: Playa de Normandia\n");
    iprintf("  Modo: Deathmatch\n\n");
    iprintf("  ================================\n");
    iprintf("  [A] INICIAR PARTIDA\n");
    iprintf("  [B] SALIR\n");
    iprintf("  ================================\n");
}

void drawGame() {
    // Draw enemies
    for(int i = 0; i < MAX_ENEMIES; i++) {
        if(enemies[i].active) {
            // Draw enemy sprite (simple rect for now)
            int sx = enemies[i].x - 4;
            int sy = enemies[i].y - 4;
            
            for(int y = 0; y < 8; y++) {
                for(int x = 0; x < 8; x++) {
                    if(sx+x >= 0 && sx+x < SCREEN_WIDTH && 
                       sy+y >= 0 && sy+y < SCREEN_HEIGHT) {
                        VRAM_A[(sy+y)*SCREEN_WIDTH + (sx+x)] = RGB15(15,0,0);
                    }
                }
            }
        }
    }
    
    // Draw bullets
    for(int i = 0; i < MAX_BULLETS; i++) {
        if(bullets[i].active) {
            int bx = bullets[i].x;
            int by = bullets[i].y;
            if(bx >= 0 && bx < SCREEN_WIDTH && by >= 0 && by < SCREEN_HEIGHT) {
                VRAM_A[by*SCREEN_WIDTH + bx] = RGB15(31,31,0);
            }
        }
    }
    
    // Draw particles (GORE)
    for(int i = 0; i < MAX_PARTICLES; i++) {
        if(particles[i].active) {
            int px = particles[i].x;
            int py = particles[i].y;
            if(px >= 0 && px < SCREEN_WIDTH && py >= 0 && py < SCREEN_HEIGHT) {
                VRAM_A[py*SCREEN_WIDTH + px] = particles[i].color;
            }
        }
    }
}

void drawHUD() {
    consoleClear();
    
    // Top info
    iprintf("SALUD: %d  PUNTOS: %d\n", player.health, player.score);
    iprintf("================================\n");
    
    // Weapon info
    iprintf("\n%s\n", weaponNames[currentWeapon]);
    iprintf("MUNICION: %d / %d\n\n", player.ammo, player.reserveAmmo);
    
    if(player.reloading > 0) {
        iprintf("*** RECARGANDO ***\n\n");
    } else {
        iprintf("\n\n");
    }
    
    // Scoreboard
    iprintf("================================\n");
    iprintf("  TABLA DE POSICIONES\n");
    iprintf("================================\n");
    
    for(int i = 0; i < playerCount + botCount && i < 8; i++) {
        if(scoreboard[i].isBot) {
            iprintf("%s: %d\n", scoreboard[i].name, scoreboard[i].score);
        } else {
            iprintf("> %s: %d <\n", scoreboard[i].name, scoreboard[i].score);
        }
    }
    
    iprintf("\n================================\n");
    iprintf("[A]=DISPARAR [B]=RECARGAR\n");
    iprintf("[L/R]=CAMBIAR ARMA\n");
}

void drawGameOver() {
    consoleClear();
    iprintf("\n\n\n");
    iprintf("  ================================\n");
    iprintf("       FIN DEL COMBATE\n");
    iprintf("  ================================\n\n");
    iprintf("  Puntos Finales: %d\n", player.score);
    iprintf("  Bajas: %d\n\n", player.kills);
    iprintf("  ================================\n");
    iprintf("  [A] VOLVER AL MENU\n");
    iprintf("  ================================\n");
}

// ============================================
// FUNCIONES DE ENTRADA
// ============================================

void handleInput() {
    scanKeys();
    int keys = keysDown();
    int held = keysHeld();
    
    touchPosition touch;
    touchRead(&touch);
    
    if(gameState == 0) { // Menu
        if(keys & KEY_A) {
            gameState = 1; // Go to lobby
        }
    }
    else if(gameState == 1) { // Lobby
        if(keys & KEY_A) {
            gameState = 2; // Start game
            initPlayer();
            initEnemies();
            initBullets();
            initParticles();
            initScoreboard();
        }
        if(keys & KEY_B) {
            gameState = 0; // Back to menu
        }
    }
    else if(gameState == 2) { // Game
        // Shooting
        if(keys & KEY_A) {
            shoot();
        }
        
        // Reload
        if(keys & KEY_B) {
            reload();
        }
        
        // Change weapon
        if(keys & KEY_L) {
            currentWeapon = (currentWeapon - 1 + 5) % 5;
            player.ammo = weaponAmmo[currentWeapon];
            player.maxAmmo = weaponAmmo[currentWeapon];
            player.reserveAmmo = weaponReserve[currentWeapon];
        }
        if(keys & KEY_R) {
            currentWeapon = (currentWeapon + 1) % 5;
            player.ammo = weaponAmmo[currentWeapon];
            player.maxAmmo = weaponAmmo[currentWeapon];
            player.reserveAmmo = weaponReserve[currentWeapon];
        }
        
        // Movement with D-Pad
        if(held & KEY_UP) player.y -= 2;
        if(held & KEY_DOWN) player.y += 2;
        if(held & KEY_LEFT) player.x -= 2;
        if(held & KEY_RIGHT) player.x += 2;
        
        // Bounds checking
        if(player.x < 0) player.x = 0;
        if(player.x > SCREEN_WIDTH) player.x = SCREEN_WIDTH;
        if(player.y < 0) player.y = 0;
        if(player.y > SCREEN_HEIGHT) player.y = SCREEN_HEIGHT;
        
        // Aiming with touch screen
        if(keys & KEY_TOUCH) {
            int dx = touch.px - player.x;
            int dy = touch.py - player.y;
            player.angle = atan2(dy, dx);
        }
    }
    else if(gameState == 3) { // Game Over
        if(keys & KEY_A) {
            gameState = 0; // Back to menu
        }
    }
}

// ============================================
// FUNCIÓN PRINCIPAL
// ============================================

int main(void) {
    // Initialize video modes
    videoSetMode(MODE_FB0);
    videoSetModeSub(MODE_0_2D);
    
    vramSetBankA(VRAM_A_LCD);
    vramSetBankC(VRAM_C_SUB_BG);
    
    // Initialize console on sub screen
    consoleInit(NULL, 0, BgType_Text4bpp, BgSize_T_256x256, 31, 0, false, true);
    
    // Seed random
    srand(time(NULL));
    
    // Game loop
    while(1) {
        handleInput();
        
        if(gameState == 2) {
            // Update game logic
            updatePlayer();
            updateEnemies();
            updateBullets();
            updateParticles();
            
            // Spawn enemies randomly
            if(rand() % 60 == 0) {
                spawnEnemy();
            }
            
            // Update bot scores randomly
            for(int i = 1; i < playerCount + botCount; i++) {
                if(rand() % 120 == 0) {
                    scoreboard[i].score += rand() % 50;
                }
            }
            
            // Clear main screen
            memset(VRAM_A, 0, SCREEN_WIDTH * SCREEN_HEIGHT * 2);
            
            // Draw game
            drawGame();
        }
        
        // Draw UI based on state
        if(gameState == 0) drawMenu();
        else if(gameState == 1) drawLobby();
        else if(gameState == 2) drawHUD();
        else if(gameState == 3) drawGameOver();
        
        swiWaitForVBlank();
    }
    
    return 0;
}
