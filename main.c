#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <allegro5/allegro_image.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

// --- DIMENSÕES LÓGICAS ---
const int LOGICA_W = 800;
const int LOGICA_H = 600;
const int FPS = 60;

// Cores
#define COR_BG        al_map_rgb(10, 10, 18)
#define COR_P1        al_map_rgb(0, 255, 255)     
#define COR_P2        al_map_rgb(255, 0, 110)     
#define COR_BOLA      al_map_rgb(255, 255, 200)
#define COR_TEXTO     al_map_rgb(220, 220, 255)
#define COR_LORE      al_map_rgb(50, 255, 50)
#define COR_GRID      al_map_rgba(40, 0, 80, 50)
#define COR_PARTICULA al_map_rgb(255, 150, 50)
#define COR_OBSTACULO al_map_rgb(100, 100, 255) 
#define COR_VORTICE_NUCLEO al_map_rgb(80, 0, 120)
#define COR_NEON_CIANO    al_map_rgb(0, 255, 255)
#define COR_NEON_ROXO     al_map_rgb(180, 0, 255)
#define COR_NEON_BRANCO   al_map_rgb(200, 200, 255)
#define COR_MENU_BOX  al_map_rgba(0, 0, 0, 220)
#define COR_SELECAO   al_map_rgb(255, 255, 0)
#define COR_HP_BAR    al_map_rgb(0, 200, 0)
#define COR_HP_DMG    al_map_rgb(200, 0, 0)
#define COR_GLITCH_RED al_map_rgba(255, 0, 0, 100)
#define COR_PAUSE_OVERLAY al_map_rgba(0, 0, 0, 180)

// PowerUps Colors
#define COR_PU_INVERT    al_map_rgb(100, 100, 255)
#define COR_PU_BIG       al_map_rgb(50, 255, 50)
#define COR_PU_SPEED     al_map_rgb(255, 50, 50)
#define COR_PU_VERTIGO   al_map_rgb(255, 215, 0)
#define COR_PU_SHRINK    al_map_rgb(100, 100, 100)
#define COR_PU_BLIND     al_map_rgb(50, 50, 100)
#define COR_PU_HEAL      al_map_rgb(255, 105, 180) 
#define COR_PU_VIRUS     al_map_rgb(148, 0, 211)   
#define COR_PU_OVERCLOCK al_map_rgb(255, 69, 0)    
#define COR_PU_FORK      al_map_rgb(0, 255, 127)   
#define COR_PU_LAG       al_map_rgb(0, 191, 255)   
#define COR_PU_SHIELD    al_map_rgb(255, 20, 147)  
#define COR_PU_MAGNET    al_map_rgb(200, 200, 200) 
#define COR_PU_FIRE      al_map_rgb(255, 140, 0)   

enum PowerUpType { 
    PU_NENHUM, PU_INVERT, PU_BIG, PU_SPEED, PU_VERTIGO, 
    PU_SHRINK, PU_BLIND, PU_HEAL, PU_VIRUS, PU_OVERCLOCK,
    PU_FORK, PU_LAG, PU_SHIELD, PU_MAGNET, PU_FIRE
};

const int LARGURA_RAQUETE = 50; 
const int ALTURA_RAQUETE_NORMAL = 90;
const int ALTURA_RAQUETE_BIG = 140;
const int ALTURA_RAQUETE_SMALL = 50;
const int TAMANHO_BOLA = 12;

const float VEL_NORMAL = 9.0; 
const float VEL_DASH = 22.0;
const int STAMINA_MAX = 120;
const int CUSTO_DASH = 4;       
const int RECUPERACAO_DASH = 1; 

const int MAX_HP_PLAYER = 100;
const int MAX_HP_BOSS = 200;
const int DANO_BASE = 25;
const int CURA_AMOUNT = 20;

// --- ESTADOS ATUALIZADOS ---
enum Estado { 
    MENU_PRINCIPAL,      
    MENU_MODOS_JOGO,     
    MENU_DIFICULDADE_SINGLE, 
    MENU_SELECAO_BOSS, 
    MENU_OPCOES,         
    MENU_TUTORIAL,       
    HISTORIA_INTRO, 
    JOGANDO, 
    PAUSE,              
    GAME_OVER, 
    VITORIA_FINAL 
};

typedef struct { float x, y, vx, vy; int vida, vida_max; ALLEGRO_COLOR cor; bool ativa; } Particula;
#define MAX_PARTICULAS 250
Particula particulas[MAX_PARTICULAS];

typedef struct { float x, y; float raio; float velocidade; ALLEGRO_COLOR cor; bool ativa; } Shockwave;
#define MAX_SHOCKWAVES 5
Shockwave shockwaves[MAX_SHOCKWAVES];

typedef struct { 
    float x, y; float angle; float dist; float speed; float size; ALLEGRO_COLOR cor; bool ativa; 
} ParticulaVortice;
#define MAX_PARTICULAS_VORTICE 150
ParticulaVortice p_vortice[MAX_PARTICULAS_VORTICE];

typedef struct { float x, y; } Ponto;

#define MAX_BOLAS 3 
typedef struct {
    float x, y, vx, vy;
    bool ativa;
    bool invisivel; bool was_invisible; 
    bool fireball; 
    int orbit_timer; 
    Ponto rastro[10];
} Bola;
Bola bolas[MAX_BOLAS];

typedef struct { float x, y, w, h, vy; bool ativo; } Obstaculo;
Obstaculo blocos[3];

#define MAX_ACTIVE_PU 5
typedef struct { 
    float x, y, base_y; 
    int tipo; 
    bool ativo; 
    float float_offset; 
    float rotation; 
} PowerUp;
PowerUp powerups[MAX_ACTIVE_PU];

// Globais
float shake_timer=0, shake_force=0, glitch_timer=0, rotacao_tela=0;
int timer_vertigo=0;
float escala_x = 1.0, escala_y = 1.0;
float tempo_global = 0;
int multiplicador_dano = 1; 
int rally_counter = 0; 
bool boss5_input_invertido = false; 
float boss5_time_scale = 1.0; 
bool survival_mode = false; 
float survival_time = 0;

// --- GLOBAIS DE OPÇÕES ---
bool som_ativo = true;
int dificuldade_padrao = 1; // 0: Facil, 1: Medio, 2: Dificil
bool efeitos_visuais = true; 

// IMAGENS
ALLEGRO_BITMAP *img_bgs[6];    
ALLEGRO_BITMAP *img_bosses[6]; 
ALLEGRO_BITMAP *img_player = NULL;   
ALLEGRO_BITMAP *img_barreira = NULL; 
ALLEGRO_BITMAP *img_blackhole = NULL;
ALLEGRO_BITMAP *img_p_spark = NULL; 
ALLEGRO_BITMAP *img_p_dust = NULL;  
ALLEGRO_BITMAP *img_menu_bg = NULL; 

// AUDIO
ALLEGRO_AUDIO_STREAM *musica_pvp = NULL;
ALLEGRO_AUDIO_STREAM *musica_fase = NULL;
ALLEGRO_AUDIO_STREAM *musica_boss = NULL;

void gerenciar_musica(int tipo) {
    if(musica_pvp) al_set_audio_stream_playing(musica_pvp, false);
    if(musica_fase) al_set_audio_stream_playing(musica_fase, false);
    if(musica_boss) al_set_audio_stream_playing(musica_boss, false);
    
    if(!som_ativo) return;

    if (tipo == 1 && musica_pvp) { if (!al_get_audio_stream_playing(musica_pvp)) { al_rewind_audio_stream(musica_pvp); al_set_audio_stream_playing(musica_pvp, true); } }
    else if (tipo == 2 && musica_fase) { if (!al_get_audio_stream_playing(musica_fase)) { al_rewind_audio_stream(musica_fase); al_set_audio_stream_playing(musica_fase, true); } }
    else if (tipo == 3 && musica_boss) { if (!al_get_audio_stream_playing(musica_boss)) { al_rewind_audio_stream(musica_boss); al_set_audio_stream_playing(musica_boss, true); } }
}

void init_particulas() { 
    for(int i=0; i<MAX_PARTICULAS; i++) particulas[i].ativa = false; 
    for(int i=0; i<MAX_PARTICULAS_VORTICE; i++) p_vortice[i].ativa = false;
    for(int i=0; i<MAX_ACTIVE_PU; i++) powerups[i].ativo = false; 
    for(int i=0; i<MAX_SHOCKWAVES; i++) shockwaves[i].ativa = false; 
}

void spawn_explosao(float x, float y, int qtd, ALLEGRO_COLOR cor, float forca) {
    if(!efeitos_visuais && qtd > 5) qtd = 5; 
    int criadas=0;
    for(int i=0; i<MAX_PARTICULAS; i++) {
        if(!particulas[i].ativa){
            particulas[i].x=x; particulas[i].y=y;
            float ang=(rand()%360)*3.14159/180; float v=((rand()%50)/10.0+2.0)*forca;
            particulas[i].vx=cos(ang)*v; particulas[i].vy=sin(ang)*v;
            particulas[i].vida_max=20+rand()%20; particulas[i].vida=particulas[i].vida_max;
            particulas[i].cor=cor; particulas[i].ativa=true;
            criadas++; if(criadas>=qtd) break;
        }
    }
}

void spawn_shockwave(float x, float y, ALLEGRO_COLOR cor) {
    if(!efeitos_visuais) return;
    for(int i=0; i<MAX_SHOCKWAVES; i++) {
        if(!shockwaves[i].ativa) {
            shockwaves[i].x = x; shockwaves[i].y = y;
            shockwaves[i].raio = 10.0; shockwaves[i].velocidade = 15.0;
            shockwaves[i].cor = cor; shockwaves[i].ativa = true;
            break;
        }
    }
}

void update_draw_particulas() {
    for(int i=0; i<MAX_PARTICULAS; i++) {
        if(particulas[i].ativa) {
            particulas[i].x+=particulas[i].vx; particulas[i].y+=particulas[i].vy;
            particulas[i].vida--; if(particulas[i].vida<=0) particulas[i].ativa=false;
            else {
                float a=(float)particulas[i].vida/particulas[i].vida_max;
                ALLEGRO_COLOR c=al_map_rgba_f(particulas[i].cor.r*a, particulas[i].cor.g*a, particulas[i].cor.b*a, a);
                if (img_p_spark) al_draw_tinted_scaled_bitmap(img_p_spark, c, 0, 0, al_get_bitmap_width(img_p_spark), al_get_bitmap_height(img_p_spark), particulas[i].x - 6, particulas[i].y - 6, 12, 12, 0);
                else al_draw_filled_rectangle(particulas[i].x, particulas[i].y, particulas[i].x+3, particulas[i].y+3, c);
            }
        }
    }
    if(efeitos_visuais) {
        for(int i=0; i<MAX_SHOCKWAVES; i++) {
            if(shockwaves[i].ativa) {
                shockwaves[i].raio += shockwaves[i].velocidade;
                float alpha = 1.0 - (shockwaves[i].raio / 500.0); 
                if(alpha <= 0) shockwaves[i].ativa = false;
                else {
                    ALLEGRO_COLOR c = al_map_rgba_f(shockwaves[i].cor.r*alpha, shockwaves[i].cor.g*alpha, shockwaves[i].cor.b*alpha, alpha);
                    al_draw_circle(shockwaves[i].x, shockwaves[i].y, shockwaves[i].raio, c, 8.0); 
                }
            }
        }
    }
}

void update_vortice() {
    if(!efeitos_visuais) return;
    if (rand()%3 == 0) { 
        for(int i=0; i<MAX_PARTICULAS_VORTICE; i++) {
            if(!p_vortice[i].ativa) {
                p_vortice[i].angle = (rand()%360) * 3.14159 / 180.0;
                p_vortice[i].dist = 400 + rand()%100;
                p_vortice[i].speed = 2.0 + (rand()%20)/10.0;
                p_vortice[i].size = 6.0 + (rand()%40)/10.0; 
                int r = rand()%3;
                if(r==0) p_vortice[i].cor = COR_NEON_CIANO; else if(r==1) p_vortice[i].cor = COR_NEON_ROXO; else p_vortice[i].cor = COR_NEON_BRANCO;
                p_vortice[i].ativa = true; 
                break;
            }
        }
    }
    for(int i=0; i<MAX_PARTICULAS_VORTICE; i++) {
        if(p_vortice[i].ativa) {
            p_vortice[i].dist -= p_vortice[i].speed; 
            float velocidade_angular = 0.02 + (150.0 / (p_vortice[i].dist + 10.0)) * 0.05;
            p_vortice[i].angle += velocidade_angular;
            p_vortice[i].speed += 0.05;
            p_vortice[i].x = LOGICA_W/2 + cos(p_vortice[i].angle) * p_vortice[i].dist;
            p_vortice[i].y = LOGICA_H/2 + sin(p_vortice[i].angle) * p_vortice[i].dist;
            if(p_vortice[i].dist < 100) p_vortice[i].size *= 0.98;
            if (p_vortice[i].dist < 10) p_vortice[i].ativa = false;
        }
    }
}

void draw_vortice() {
    if (img_blackhole) {
        float cx = al_get_bitmap_width(img_blackhole) / 2; float cy = al_get_bitmap_height(img_blackhole) / 2;
        float escala = 1.0 + sin(tempo_global * 2) * 0.08; 
        al_draw_scaled_rotated_bitmap(img_blackhole, cx, cy, LOGICA_W/2, LOGICA_H/2, escala, escala, 0, 0);
    } else al_draw_filled_circle(LOGICA_W/2, LOGICA_H/2, 40, al_map_rgb(80, 0, 120));
    
    if(!efeitos_visuais) return;

    al_set_blender(ALLEGRO_ADD, ALLEGRO_ONE, ALLEGRO_ONE); 
    for(int i=0; i<MAX_PARTICULAS_VORTICE; i++) {
        if(p_vortice[i].ativa) {
            if (img_p_dust) {
                 float tamanho_sprite = p_vortice[i].size * 4.0; 
                 al_draw_tinted_scaled_bitmap(img_p_dust, p_vortice[i].cor, 0, 0, al_get_bitmap_width(img_p_dust), al_get_bitmap_height(img_p_dust), p_vortice[i].x - tamanho_sprite/2, p_vortice[i].y - tamanho_sprite/2, tamanho_sprite, tamanho_sprite, 0);
            } else al_draw_filled_circle(p_vortice[i].x, p_vortice[i].y, p_vortice[i].size, p_vortice[i].cor);
        }
    }
    al_set_blender(ALLEGRO_ADD, ALLEGRO_ONE, ALLEGRO_INVERSE_ALPHA);
}

void aplicar_camera(bool aplicar_efeitos_visuais_fase) {
    ALLEGRO_TRANSFORM t; 
    al_identity_transform(&t);
    al_translate_transform(&t, -LOGICA_W/2, -LOGICA_H/2);

    if (aplicar_efeitos_visuais_fase && efeitos_visuais) {
        float dx = 0, dy = 0;
        if(shake_timer>0) { 
            dx=(rand()%10-5)*shake_force*0.1; 
            dy=(rand()%10-5)*shake_force*0.1; 
            shake_timer--; 
        }
        float alvo=(timer_vertigo>0)?3.14159:0;
        rotacao_tela = rotacao_tela * 0.92 + alvo * 0.08;
        al_rotate_transform(&t, rotacao_tela);
        al_translate_transform(&t, dx, dy);
        if(glitch_timer>0) glitch_timer--;
    } else {
        rotacao_tela = 0; 
    }

    al_scale_transform(&t, escala_x, escala_y);
    al_translate_transform(&t, LOGICA_W/2 * escala_x, LOGICA_H/2 * escala_y);
    al_use_transform(&t);
}

void desenhar_background(bool cegueira, bool nivel_gravidade, int nivel, bool historia) {
    if (cegueira) { al_clear_to_color(al_map_rgb(0,0,0)); return; }
    if (historia && nivel >= 1 && nivel <= 5 && img_bgs[nivel]) {
        al_draw_scaled_bitmap(img_bgs[nivel], 0, 0, al_get_bitmap_width(img_bgs[nivel]), al_get_bitmap_height(img_bgs[nivel]), 0, 0, LOGICA_W, LOGICA_H, 0);
    } else { al_clear_to_color(COR_BG); }
    if (!cegueira) {
        if (nivel_gravidade) draw_vortice();
        if (!historia) { for(int x=0; x<=LOGICA_W; x+=80) al_draw_line(x, 0, x, LOGICA_H, COR_GRID, 1); for(int y=0; y<=LOGICA_H; y+=80) al_draw_line(0, y, LOGICA_W, y, COR_GRID, 1); }
    }
}

void spawn_powerup(bool force) {
    for(int i=0; i<MAX_ACTIVE_PU; i++) {
        if(!powerups[i].ativo) {
            powerups[i].ativo = true;
            powerups[i].tipo = (rand()%14)+1; 
            powerups[i].x = 150 + rand() % (LOGICA_W - 300);
            powerups[i].base_y = 100 + rand() % (LOGICA_H - 200);
            powerups[i].y = powerups[i].base_y;
            powerups[i].float_offset = rand()%100;
            powerups[i].rotation = 0;
            spawn_explosao(powerups[i].x, powerups[i].y, 10, al_map_rgb(255,255,255), 0.5);
            break; 
        }
    }
}

int nivel_atual = 1;
char* nomes_niveis[] = { "", "BOSS 1: FIREWALL", "BOSS 2: GHOST VPN", "BOSS 3: SINGULARITY", "BOSS 4: RAID BACKUP", "BOSS 5: KERNEL PANIC" };
char* lore_niveis[] = { "", "ACESSO NEGADO PELO FIREWALL.\nBlocos de seguranca moveis ativos.\nEncontre a brecha na defesa!", "PROTOCOLO FANTASMA ATIVADO.\nO inimigo tem camuflagem optica.\nPreveja o movimento invisivel!", "ALERTA: ANOMALIA GRAVITACIONAL.\nGravidade Vorticial Detectada.\nCuidado com a zona de evento!", "SISTEMA DE BACKUP ACIONADO.\nA CPU ativou o modo overclock.\nEla reagira instantaneamente a multiplas ameacas.", "ERRO CRITICO: NUCLEO INSTAVEL.\nFALHA TEMPORAL DETECTADA.\nINPUT LAG SEVERO. SISTEMA CAINDO..." };
float historia_cpu[] = { 0, 5.0, 6.0, 7.0, 8.5, 10.0 };

void setup_nivel(int nivel) {
    for(int i=0; i<3; i++) blocos[i].ativo = false;
    if (nivel == 1 || nivel == 5) { 
        blocos[0] = (Obstaculo){LOGICA_W/2 - 25, 100, 50, 100, 2.0, true};
        blocos[1] = (Obstaculo){LOGICA_W/2 - 25, 400, 50, 100, -2.0, true};
    }
}

int main() {
    srand(time(NULL));
    
    if(!al_init()) return -1;

    // --- FORÇA O JOGO A BUSCAR ASSETS NA PASTA DO EXECUTÁVEL ---
    ALLEGRO_PATH *path = al_get_standard_path(ALLEGRO_RESOURCES_PATH);
    if(path) {
        al_change_directory(al_path_cstr(path, ALLEGRO_NATIVE_PATH_SEP));
        al_destroy_path(path);
    }
    // -------------------------------------------------------------

    if(!al_init_image_addon()) return -1;
    al_init_primitives_addon(); 
    al_install_keyboard(); 
    al_init_font_addon(); 
    al_init_ttf_addon(); 
    al_install_audio(); 
    al_init_acodec_addon(); 
    al_reserve_samples(4);

    ALLEGRO_MONITOR_INFO info; al_get_monitor_info(0, &info);
    int w = info.x2 - info.x1; int h = info.y2 - info.y1;
    al_set_new_display_option(ALLEGRO_VSYNC, 1, ALLEGRO_SUGGEST);
    al_set_new_display_flags(ALLEGRO_FULLSCREEN_WINDOW);
    ALLEGRO_DISPLAY* display = al_create_display(w, h);
    if(!display) { al_set_new_display_flags(ALLEGRO_WINDOWED); display = al_create_display(800, 600); w=800; h=600; }
    escala_x = (float)w / LOGICA_W; escala_y = (float)h / LOGICA_H;

    ALLEGRO_TIMER* timer = al_create_timer(1.0/FPS);
    ALLEGRO_EVENT_QUEUE* fila = al_create_event_queue();

    // Prefixo de caminho vazio para usar o diretório local definido acima
    const char* path_prefix = "";

    ALLEGRO_BITMAP* load_img(const char* filename) { char full_path[512]; sprintf(full_path, "%s%s", path_prefix, filename); ALLEGRO_BITMAP* bmp = al_load_bitmap(full_path); if(!bmp) printf("AVISO: %s nao carregou\n", filename); return bmp; }
    ALLEGRO_FONT* load_fnt(const char* filename, int size) { char full_path[512]; sprintf(full_path, "%s%s", path_prefix, filename); return al_load_font(full_path, size, 0); }
    ALLEGRO_AUDIO_STREAM* load_aud(const char* filename) { char full_path[512]; sprintf(full_path, "%s%s", path_prefix, filename); return al_load_audio_stream(full_path, 4, 2048); }

    ALLEGRO_FONT* fonte_g = load_fnt("assets/fonte.ttf", 40);
    ALLEGRO_FONT* fonte_p = load_fnt("assets/fonte.ttf", 16);
    ALLEGRO_FONT* fonte_m = load_fnt("assets/fonte.ttf", 24); 
    if(!fonte_g) { fonte_g=al_create_builtin_font(); fonte_p=al_create_builtin_font(); fonte_m=al_create_builtin_font(); }

    img_bgs[1] = load_img("assets/bg_firewall.png"); img_bgs[2] = load_img("assets/bg_ghost.png"); img_bgs[3] = load_img("assets/bg_boss3.png"); img_bgs[4] = load_img("assets/bg_boladupla.png"); img_bgs[5] = load_img("assets/bg_coreoverload.png");
    img_bosses[1] = load_img("assets/boss1.png"); img_bosses[2] = load_img("assets/boss2.png"); img_bosses[3] = load_img("assets/boss3.png"); img_bosses[4] = load_img("assets/boss4.png"); img_bosses[5] = load_img("assets/boss5.png");
    img_player = load_img("assets/player.png"); img_barreira = load_img("assets/barreira.png"); img_blackhole = load_img("assets/blackhole.png"); img_p_spark = load_img("assets/p_spark.png"); img_p_dust = load_img("assets/p_dust.png");
    img_menu_bg = load_img("assets/menu_bg.png"); if(!img_menu_bg) img_menu_bg = load_img("assets/menu_bg.jpg");

    musica_pvp = load_aud("assets/tema_pvp.ogg"); musica_fase = load_aud("assets/tema_fase.ogg"); musica_boss = load_aud("assets/tema_boss.ogg");
    if(musica_pvp) { al_set_audio_stream_playmode(musica_pvp, ALLEGRO_PLAYMODE_LOOP); al_attach_audio_stream_to_mixer(musica_pvp, al_get_default_mixer()); al_set_audio_stream_playing(musica_pvp, false); }
    if(musica_fase) { al_set_audio_stream_playmode(musica_fase, ALLEGRO_PLAYMODE_LOOP); al_attach_audio_stream_to_mixer(musica_fase, al_get_default_mixer()); al_set_audio_stream_playing(musica_fase, false); }
    if(musica_boss) { al_set_audio_stream_playmode(musica_boss, ALLEGRO_PLAYMODE_LOOP); al_attach_audio_stream_to_mixer(musica_boss, al_get_default_mixer()); al_set_audio_stream_playing(musica_boss, false); }

    al_register_event_source(fila, al_get_display_event_source(display)); al_register_event_source(fila, al_get_timer_event_source(timer)); al_register_event_source(fila, al_get_keyboard_event_source());

    init_particulas();

    int estado=MENU_PRINCIPAL, opcao=0;
    bool historia=false, single=false;
    float vel_cpu=0;
    float r1_y=LOGICA_H/2-45, r2_y=LOGICA_H/2-45;
    float alt_r1=ALTURA_RAQUETE_NORMAL, alt_r2=ALTURA_RAQUETE_NORMAL;
    for(int i=0; i<MAX_BOLAS; i++) { bolas[i].ativa = false; bolas[i].was_invisible = false; bolas[i].fireball=false; }
    bolas[0].ativa = true; bolas[0].x = LOGICA_W/2; bolas[0].y = LOGICA_H/2; bolas[0].vx = 7.0; bolas[0].vy = 3.0;
    int p1_score=0, p2_score=0, p1_stam=STAMINA_MAX, p2_stam=STAMINA_MAX, p1_rcd=0, p2_rcd=0, hitstop=0;
    int p1_hp = MAX_HP_PLAYER; int p2_hp = MAX_HP_BOSS;
    int t_inv_p1=0, t_inv_p2=0, t_big_p1=0, t_big_p2=0, t_shr_p1=0, t_shr_p2=0, t_blind=0, t_freeze_p1=0, t_freeze_p2=0, t_magnet_p1=0, t_magnet_p2=0;
    bool shield_p1=false, shield_p2=false;
    bool key[6]={0}; bool rodando=true;
    int pause_opcao = 0; 
    gerenciar_musica(1); al_start_timer(timer);

    while(rodando) {
        ALLEGRO_EVENT ev; al_wait_for_event(fila, &ev);
        if(ev.type==ALLEGRO_EVENT_DISPLAY_CLOSE) rodando=false;
        else if(ev.type==ALLEGRO_EVENT_KEY_DOWN) {
            
            // --- MENU PRINCIPAL ---
            if(estado==MENU_PRINCIPAL) {
                if(ev.keyboard.keycode==ALLEGRO_KEY_UP && opcao > 0) opcao--; 
                if(ev.keyboard.keycode==ALLEGRO_KEY_DOWN && opcao < 3) opcao++; // 4 Opcoes
                if(ev.keyboard.keycode==ALLEGRO_KEY_ENTER) {
                    if(opcao==0) { estado=MENU_MODOS_JOGO; opcao=0; } 
                    else if(opcao==1) { estado=MENU_TUTORIAL; } 
                    else if(opcao==2) { estado=MENU_OPCOES; opcao=0; } 
                    else if(opcao==3) { rodando = false; }
                }
            } 
            // --- MENU OPÇÕES ---
            else if(estado==MENU_OPCOES) {
                 if(ev.keyboard.keycode==ALLEGRO_KEY_UP && opcao > 0) opcao--;
                 if(ev.keyboard.keycode==ALLEGRO_KEY_DOWN && opcao < 3) opcao++;
                 if(ev.keyboard.keycode==ALLEGRO_KEY_ENTER) {
                     if(opcao==0) { som_ativo = !som_ativo; if(!som_ativo) { if(musica_pvp) al_set_audio_stream_playing(musica_pvp, false); if(musica_fase) al_set_audio_stream_playing(musica_fase, false); if(musica_boss) al_set_audio_stream_playing(musica_boss, false); } else { gerenciar_musica(1); } }
                     else if(opcao==1) { efeitos_visuais = !efeitos_visuais; }
                     else if(opcao==2) { dificuldade_padrao = (dificuldade_padrao + 1) % 3; }
                     else if(opcao==3) { estado=MENU_PRINCIPAL; opcao=2; }
                 }
                 if(ev.keyboard.keycode==ALLEGRO_KEY_ESCAPE) { estado=MENU_PRINCIPAL; opcao=2; }
            }
            // --- MENU TUTORIAL ---
            else if(estado==MENU_TUTORIAL) {
                if(ev.keyboard.keycode==ALLEGRO_KEY_ESCAPE || ev.keyboard.keycode==ALLEGRO_KEY_ENTER) { 
                    estado=MENU_PRINCIPAL; opcao=1; 
                }
            }
            else if(estado==MENU_MODOS_JOGO) {
                if(ev.keyboard.keycode==ALLEGRO_KEY_UP && opcao > 0) opcao--; 
                if(ev.keyboard.keycode==ALLEGRO_KEY_DOWN && opcao < 4) opcao++; 
                if(ev.keyboard.keycode==ALLEGRO_KEY_ESCAPE) { estado=MENU_PRINCIPAL; opcao=0; }
                if(ev.keyboard.keycode==ALLEGRO_KEY_ENTER) {
                    if(opcao==0) { historia=true; single=true; survival_mode=false; nivel_atual=1; estado=HISTORIA_INTRO; gerenciar_musica(0); }
                    else if(opcao==1) { 
                        if(dificuldade_padrao==0) vel_cpu = 4.0; else if(dificuldade_padrao==1) vel_cpu = 7.5; else vel_cpu = 12.0;
                        historia=false; single=true; survival_mode=false; estado=JOGANDO; 
                        p1_score=0; p2_score=0; bolas[0].ativa=true; bolas[0].x=LOGICA_W/2; bolas[0].y=LOGICA_H/2; bolas[0].vx=7.0; bolas[0].vy=3.0;
                        bolas[1].ativa=false; bolas[2].ativa=false; for(int i=0; i<3; i++) blocos[i].ativo=false;
                        t_inv_p1=0; t_inv_p2=0; t_big_p1=0; t_big_p2=0; t_shr_p1=0; t_shr_p2=0; t_blind=0; timer_vertigo=0; multiplicador_dano=1;
                        t_freeze_p1=0; t_freeze_p2=0; shield_p1=false; shield_p2=false; t_magnet_p1=0; t_magnet_p2=0; rally_counter=0; boss5_input_invertido=false;
                        for(int i=0; i<MAX_ACTIVE_PU; i++) powerups[i].ativo=false;
                        gerenciar_musica(1);
                    } 
                    else if(opcao==2) { estado=MENU_SELECAO_BOSS; opcao=0; survival_mode=false; } 
                    else if(opcao==3) { 
                        historia=false; single=false; survival_mode=false; estado=JOGANDO; 
                        p1_score=0; p2_score=0; bolas[0].ativa=true; bolas[0].x=LOGICA_W/2; bolas[0].y=LOGICA_H/2; bolas[0].vx=7.0; bolas[0].vy=3.0;
                        bolas[1].ativa=false; bolas[2].ativa=false; for(int i=0; i<3; i++) blocos[i].ativo=false;
                        gerenciar_musica(1); 
                        t_inv_p1=0; t_inv_p2=0; t_big_p1=0; t_big_p2=0; t_shr_p1=0; t_shr_p2=0; t_blind=0; timer_vertigo=0; multiplicador_dano=1;
                        t_freeze_p1=0; t_freeze_p2=0; shield_p1=false; shield_p2=false; t_magnet_p1=0; t_magnet_p2=0; rally_counter=0; boss5_input_invertido=false; boss5_time_scale=1.0;
                        for(int i=0; i<MAX_ACTIVE_PU; i++) powerups[i].ativo=false;
                    }
                    else if(opcao==4) {
                        historia=false; single=true; survival_mode=true; estado=JOGANDO;
                        p1_score=0; survival_time=0; 
                        bolas[0].ativa=true; bolas[0].x=LOGICA_W/2; bolas[0].y=LOGICA_H/2; bolas[0].vx=6.0; bolas[0].vy=3.0; 
                        vel_cpu=15.0; 
                        gerenciar_musica(1);
                         t_inv_p1=0; t_inv_p2=0; t_big_p1=0; t_big_p2=0; t_shr_p1=0; t_shr_p2=0; t_blind=0; timer_vertigo=0; multiplicador_dano=1;
                        t_freeze_p1=0; t_freeze_p2=0; shield_p1=false; shield_p2=false; t_magnet_p1=0; t_magnet_p2=0; rally_counter=0; boss5_input_invertido=false; boss5_time_scale=1.0;
                        for(int i=0; i<MAX_ACTIVE_PU; i++) powerups[i].ativo=false;
                        blocos[0] = (Obstaculo){LOGICA_W/2 - 25, 100, 50, 100, 2.0, true};
                    }
                }
            }
            else if(estado==MENU_DIFICULDADE_SINGLE) { 
                if(ev.keyboard.keycode==ALLEGRO_KEY_UP && opcao > 0) opcao--;
                if(ev.keyboard.keycode==ALLEGRO_KEY_DOWN && opcao < 2) opcao++;
                if(ev.keyboard.keycode==ALLEGRO_KEY_ESCAPE) { estado=MENU_MODOS_JOGO; opcao=1; }
                if(ev.keyboard.keycode==ALLEGRO_KEY_ENTER) {
                    if(opcao==0) vel_cpu = 4.0; else if(opcao==1) vel_cpu = 7.5; else vel_cpu = 12.0;             
                    historia=false; single=true; survival_mode=false; estado=JOGANDO; 
                    p1_score=0; p2_score=0; bolas[0].ativa=true; bolas[0].x=LOGICA_W/2; bolas[0].y=LOGICA_H/2; bolas[0].vx=7.0; bolas[0].vy=3.0;
                    bolas[1].ativa=false; bolas[2].ativa=false; for(int i=0; i<3; i++) blocos[i].ativo=false;
                    t_inv_p1=0; t_inv_p2=0; t_big_p1=0; t_big_p2=0; t_shr_p1=0; t_shr_p2=0; t_blind=0; timer_vertigo=0; multiplicador_dano=1;
                    t_freeze_p1=0; t_freeze_p2=0; shield_p1=false; shield_p2=false; t_magnet_p1=0; t_magnet_p2=0; rally_counter=0; boss5_input_invertido=false;
                    for(int i=0; i<MAX_ACTIVE_PU; i++) powerups[i].ativo=false;
                    gerenciar_musica(1); 
                }
            }
            else if(estado==MENU_SELECAO_BOSS) {
                if(ev.keyboard.keycode==ALLEGRO_KEY_UP && opcao > 0) opcao--;
                if(ev.keyboard.keycode==ALLEGRO_KEY_DOWN && opcao < 4) opcao++;
                if(ev.keyboard.keycode==ALLEGRO_KEY_ESCAPE) { estado=MENU_MODOS_JOGO; opcao=2; }
                if(ev.keyboard.keycode==ALLEGRO_KEY_ENTER) {
                    nivel_atual = opcao + 1; historia = true; single = true; survival_mode=false;
                    estado=JOGANDO; setup_nivel(nivel_atual); 
                    p1_score=0; p2_score=0; p1_hp = MAX_HP_PLAYER; p2_hp = MAX_HP_BOSS;
                    vel_cpu=historia_cpu[nivel_atual];
                    bolas[0].ativa=true; bolas[0].x=LOGICA_W/2; bolas[0].y=LOGICA_H/2;
                    bolas[1].ativa=false; bolas[2].ativa=false;
                    if(nivel_atual==4) { bolas[1].ativa=true; bolas[1].x=LOGICA_W/2; bolas[1].y=LOGICA_H/2; bolas[1].vx=-7; bolas[1].vy=-4; } 
                    t_inv_p1=0; t_inv_p2=0; t_big_p1=0; t_big_p2=0; t_shr_p1=0; t_shr_p2=0; t_blind=0; timer_vertigo=0; multiplicador_dano=1;
                    t_freeze_p1=0; t_freeze_p2=0; shield_p1=false; shield_p2=false; t_magnet_p1=0; t_magnet_p2=0; rally_counter=0; boss5_input_invertido=false; boss5_time_scale=1.0;
                    for(int i=0; i<MAX_ACTIVE_PU; i++) powerups[i].ativo=false;
                    if (nivel_atual == 5) gerenciar_musica(3); else gerenciar_musica(2);
                }
            }
            else if(estado==HISTORIA_INTRO || estado==GAME_OVER || estado==VITORIA_FINAL) {
                if(ev.keyboard.keycode==ALLEGRO_KEY_ENTER) {
                    if(estado==GAME_OVER || estado==VITORIA_FINAL) { estado=MENU_PRINCIPAL; opcao=0; gerenciar_musica(1); rotacao_tela = 0; timer_vertigo = 0; shake_timer = 0; glitch_timer = 0; }
                    else {
                        estado=JOGANDO; setup_nivel(nivel_atual); 
                        p1_score=0; p2_score=0; p1_hp = MAX_HP_PLAYER; p2_hp = MAX_HP_BOSS;
                        vel_cpu=historia_cpu[nivel_atual];
                        bolas[0].ativa=true; bolas[0].x=LOGICA_W/2; bolas[0].y=LOGICA_H/2;
                        bolas[1].ativa=false; bolas[2].ativa=false;
                        if(nivel_atual==4) { bolas[1].ativa=true; bolas[1].x=LOGICA_W/2; bolas[1].y=LOGICA_H/2; bolas[1].vx=-7; bolas[1].vy=-4; } 
                        t_inv_p1=0; t_inv_p2=0; t_big_p1=0; t_big_p2=0; t_shr_p1=0; t_shr_p2=0; t_blind=0; timer_vertigo=0; multiplicador_dano=1;
                        t_freeze_p1=0; t_freeze_p2=0; shield_p1=false; shield_p2=false; t_magnet_p1=0; t_magnet_p2=0; rally_counter=0; boss5_input_invertido=false; boss5_time_scale=1.0;
                        for(int i=0; i<MAX_ACTIVE_PU; i++) powerups[i].ativo=false;
                        if (nivel_atual == 5) gerenciar_musica(3); else gerenciar_musica(2);
                    }
                }
            } else if(estado==JOGANDO) {
                if(ev.keyboard.keycode==ALLEGRO_KEY_W) key[0]=true; if(ev.keyboard.keycode==ALLEGRO_KEY_S) key[1]=true;
                if(ev.keyboard.keycode==ALLEGRO_KEY_UP) key[2]=true; if(ev.keyboard.keycode==ALLEGRO_KEY_DOWN) key[3]=true;
                if(ev.keyboard.keycode==ALLEGRO_KEY_SPACE) key[4]=true; if(ev.keyboard.keycode==ALLEGRO_KEY_ENTER) key[5]=true;
                if(ev.keyboard.keycode==ALLEGRO_KEY_ESCAPE) { estado=PAUSE; pause_opcao=0; }
            } else if(estado==PAUSE) {
                if(ev.keyboard.keycode==ALLEGRO_KEY_UP && pause_opcao > 0) pause_opcao--;
                if(ev.keyboard.keycode==ALLEGRO_KEY_DOWN && pause_opcao < 2) pause_opcao++;
                if(ev.keyboard.keycode==ALLEGRO_KEY_ENTER) {
                    if(pause_opcao==0) estado=JOGANDO;
                    else if(pause_opcao==1) { 
                        if(historia) { p1_hp=MAX_HP_PLAYER; p2_hp=MAX_HP_BOSS; } else { p1_score=0; p2_score=0; }
                        if(survival_mode) survival_time=0;
                        bolas[0].x=LOGICA_W/2; bolas[0].y=LOGICA_H/2; bolas[0].vx=7.0; bolas[0].vy=3.0;
                        estado=JOGANDO;
                    }
                    else if(pause_opcao==2) { estado=MENU_PRINCIPAL; opcao=0; historia=false; nivel_atual=1; rotacao_tela=0; timer_vertigo=0; shake_timer=0; glitch_timer=0; gerenciar_musica(1); }
                }
                if(ev.keyboard.keycode==ALLEGRO_KEY_ESCAPE) estado=JOGANDO;
            }
        } else if(ev.type==ALLEGRO_EVENT_KEY_UP) {
            if(estado==JOGANDO) {
                if(ev.keyboard.keycode==ALLEGRO_KEY_W) key[0]=false; if(ev.keyboard.keycode==ALLEGRO_KEY_S) key[1]=false;
                if(ev.keyboard.keycode==ALLEGRO_KEY_UP) key[2]=false; if(ev.keyboard.keycode==ALLEGRO_KEY_DOWN) key[3]=false;
                if(ev.keyboard.keycode==ALLEGRO_KEY_SPACE) key[4]=false; if(ev.keyboard.keycode==ALLEGRO_KEY_ENTER) key[5]=false;
            }
        }
        else if(ev.type==ALLEGRO_EVENT_TIMER) {
            tempo_global = al_get_time();
            if(estado==JOGANDO) {
                if(historia && nivel_atual == 3) update_vortice();
                if(historia && p1_hp < 50 && estado == JOGANDO) { if(rand()%5 == 0) { for(int i=0; i<MAX_PARTICULAS; i++) { if(!particulas[i].ativa){ particulas[i].x = 20 + rand() % LARGURA_RAQUETE; particulas[i].y = r1_y + rand() % (int)alt_r1; particulas[i].vx = (rand()%10-5)*0.1; particulas[i].vy = -1.0 - (rand()%10)*0.1; particulas[i].vida_max = 30 + rand()%20; particulas[i].vida = particulas[i].vida_max; particulas[i].cor = al_map_rgba(100,100,100,150); particulas[i].ativa = true; break; } } } if(p1_hp < 25 && rand()%10 == 0) spawn_explosao(20 + LARGURA_RAQUETE/2, r1_y + alt_r1/2, 2, al_map_rgb(255, 200, 0), 1.5); }
                
                if(historia) {
                    if(nivel_atual == 1) { blocos[0].y = 100 + sin(tempo_global * 3.0) * 90; blocos[1].y = 400 + cos(tempo_global * 2.2) * 90; }
                    if(nivel_atual == 5) { int t_mod = (int)(tempo_global * 10); if(t_mod % 70 > 50) boss5_input_invertido = true; else boss5_input_invertido = false; if(rand()%100 < 2) boss5_time_scale = (rand()%2==0) ? 0.5 : 2.0; if(rand()%50 == 0) boss5_time_scale = 1.0; } else { boss5_time_scale = 1.0; }
                }

                if(hitstop>0) hitstop--;
                else {
                    if(t_inv_p1>0) t_inv_p1--; if(t_inv_p2>0) t_inv_p2--; if(timer_vertigo>0) timer_vertigo--; if(t_blind>0) t_blind--; if(t_freeze_p1>0) t_freeze_p1--; if(t_freeze_p2>0) t_freeze_p2--; if(t_magnet_p1>0) t_magnet_p1--; if(t_magnet_p2>0) t_magnet_p2--;
                    if(t_big_p1>0) alt_r1=ALTURA_RAQUETE_BIG; else if(t_shr_p1>0) { t_shr_p1--; alt_r1=ALTURA_RAQUETE_SMALL; } else alt_r1=ALTURA_RAQUETE_NORMAL;
                    if(t_big_p2>0) alt_r2=ALTURA_RAQUETE_BIG; else if(t_shr_p2>0) { t_shr_p2--; alt_r2=ALTURA_RAQUETE_SMALL; } else alt_r2=ALTURA_RAQUETE_NORMAL;

                    for(int i=0; i<3; i++) { if(blocos[i].ativo) { if(historia && nivel_atual == 1) {} else if (survival_mode) { blocos[i].y += 3.0; if(blocos[i].y > LOGICA_H) blocos[i].y = -100; } else { blocos[i].y += blocos[i].vy * boss5_time_scale; if(blocos[i].y < 50 || blocos[i].y + blocos[i].h > LOGICA_H-50) blocos[i].vy = -blocos[i].vy; } } }
                    
                    if(!historia && !survival_mode) { if (rand()%400 == 0) spawn_powerup(false); for(int i=0; i<MAX_ACTIVE_PU; i++) { if(powerups[i].ativo) { powerups[i].float_offset += 0.1; powerups[i].y = powerups[i].base_y + sin(powerups[i].float_offset) * 10.0; powerups[i].rotation += 0.05; } } }
                    if(survival_mode) { survival_time += 1.0/FPS; if((int)survival_time % 5 == 0 && (int)survival_time > 0) { if(bolas[0].vx > 0) bolas[0].vx += 0.01; else bolas[0].vx -= 0.01; } }

                    if(p1_rcd>0) p1_rcd--; else if(p1_stam<STAMINA_MAX) p1_stam+=RECUPERACAO_DASH;
                    float v1=VEL_NORMAL * boss5_time_scale;
                    if(key[4] && p1_stam>CUSTO_DASH) { v1=VEL_DASH * boss5_time_scale; p1_stam-=CUSTO_DASH; p1_rcd=30; if(rand()%3==0) spawn_explosao(40, r1_y+rand()%(int)alt_r1, 1, al_map_rgb(100,255,255), 0.5); }
                    if(t_freeze_p1 <= 0) { bool u1=key[0], d1=key[1]; if(boss5_input_invertido && historia && nivel_atual==5) { bool t=u1; u1=d1; d1=t; } if(t_inv_p1>0){bool t=u1;u1=d1;d1=t;} if(u1 && r1_y>0) r1_y-=v1; if(d1 && r1_y<LOGICA_H-alt_r1) r1_y+=v1; }

                    if(p2_rcd>0) p2_rcd--; else if(p2_stam<STAMINA_MAX) p2_stam+=RECUPERACAO_DASH;
                    float v2=VEL_NORMAL * boss5_time_scale;
                    if(key[5] && p2_stam>CUSTO_DASH) { v2=VEL_DASH * boss5_time_scale; p2_stam-=CUSTO_DASH; p2_rcd=30; }
                    if(t_freeze_p2 <= 0) {
                        bool u2=key[2], d2=key[3]; if(t_inv_p2>0){bool t=u2;u2=d2;d2=t;} if(u2 && r2_y>0) r2_y-=v2; if(d2 && r2_y<LOGICA_H-alt_r2) r2_y+=v2;
                        if(single || survival_mode) {
                            Bola* alvo = &bolas[0]; if(bolas[1].ativa && bolas[1].x > bolas[0].x) alvo = &bolas[1]; if(bolas[2].ativa && bolas[2].x > alvo->x) alvo = &bolas[2]; 
                            float reacao = 0; if(historia) { reacao = (nivel_atual == 4 && bolas[1].ativa) ? vel_cpu * 1.4 : vel_cpu; if(nivel_atual == 5) { if(rand()%20==0) r2_y = alvo->y - alt_r2/2; reacao = vel_cpu * 1.5; } } else { reacao = vel_cpu; } reacao *= boss5_time_scale;
                            float c=r2_y+alt_r2/2;
                            if(historia && (nivel_atual==2 || nivel_atual==5) && alvo->invisivel && alvo->x > LOGICA_W/2) {} else { if(c < alvo->y-10) r2_y+=reacao; else if(c > alvo->y+10) r2_y-=reacao; }
                            if(r2_y<0) r2_y=0; if(r2_y>LOGICA_H-alt_r2) r2_y=LOGICA_H-alt_r2;
                        }
                    }

                    for(int b=0; b<MAX_BOLAS; b++) {
                        if(!bolas[b].ativa) continue;
                        for(int i=9; i>0; i--) bolas[b].rastro[i]=bolas[b].rastro[i-1];
                        bolas[b].rastro[0].x=bolas[b].x; bolas[b].rastro[0].y=bolas[b].y;

                        if(t_magnet_p1 > 0 && bolas[b].vx < 0 && bolas[b].x < 400) { float paddle_center = r1_y + alt_r1/2; if (bolas[b].y < paddle_center) bolas[b].vy += 0.5 * boss5_time_scale; else bolas[b].vy -= 0.5 * boss5_time_scale; }
                        if(t_magnet_p2 > 0 && bolas[b].vx > 0 && bolas[b].x > 400) { float paddle_center = r2_y + alt_r2/2; if (bolas[b].y < paddle_center) bolas[b].vy += 0.5 * boss5_time_scale; else bolas[b].vy -= 0.5 * boss5_time_scale; }

                        if(historia && nivel_atual==3) {
                            float dx = LOGICA_W/2 - bolas[b].x; float dy = LOGICA_H/2 - bolas[b].y; float dist = sqrt(dx*dx + dy*dy); if(dist < 5.0) dist = 5.0; 
                            if (dist < 35.0) { float angulo_eject = atan2(dy, dx) + 3.14159; bolas[b].x = LOGICA_W/2 + cos(angulo_eject) * 45; bolas[b].y = LOGICA_H/2 + sin(angulo_eject) * 45; bolas[b].vx = cos(angulo_eject) * 15.0; bolas[b].vy = sin(angulo_eject) * 15.0; spawn_explosao(LOGICA_W/2, LOGICA_H/2, 30, COR_NEON_ROXO, 3.0); } 
                            else { float forca = 700.0 / (dist + 10.0); if(forca > 12.0) forca = 12.0; float ang = atan2(dy, dx); bolas[b].vx += cos(ang) * forca * 0.05 * boss5_time_scale; bolas[b].vy += sin(ang) * forca * 0.05 * boss5_time_scale; bolas[b].vx += -sin(ang) * forca * 0.03 * boss5_time_scale; bolas[b].vy += cos(ang) * forca * 0.03 * boss5_time_scale; }
                            float vel_total = sqrt(bolas[b].vx*bolas[b].vx + bolas[b].vy*bolas[b].vy); if (vel_total > 25.0) { bolas[b].vx = (bolas[b].vx / vel_total) * 25.0; bolas[b].vy = (bolas[b].vy / vel_total) * 25.0; }
                        }

                        if(historia && (nivel_atual==2 || nivel_atual==5)) { bool zona_invisivel = (bolas[b].x > 100 && bolas[b].x < LOGICA_W - 100); int t = al_get_time() * 10; bool deve_estar_invisivel = zona_invisivel && (t % 20 > 5); if(deve_estar_invisivel && !bolas[b].was_invisible) { bolas[b].vy += ((rand()%100)/100.0 - 0.5) * 2.0; } bolas[b].invisivel = deve_estar_invisivel; bolas[b].was_invisible = bolas[b].invisivel; } else { bolas[b].invisivel = false; bolas[b].was_invisible = false; }
                        bolas[b].x += bolas[b].vx * boss5_time_scale; bolas[b].y += bolas[b].vy * boss5_time_scale;

                        for(int o=0; o<3; o++) { if(blocos[o].ativo) { if(bolas[b].x+TAMANHO_BOLA > blocos[o].x && bolas[b].x < blocos[o].x+blocos[o].w && bolas[b].y+TAMANHO_BOLA > blocos[o].y && bolas[b].y < blocos[o].y+blocos[o].h) { if(bolas[b].fireball) { blocos[o].ativo = false; spawn_explosao(blocos[o].x, blocos[o].y, 20, COR_PU_FIRE, 1.5); } else { bolas[b].vx = -bolas[b].vx; spawn_explosao(bolas[b].x, bolas[b].y, 10, COR_OBSTACULO, 0.5); } } } }
                        
                        if(!historia && !survival_mode) {
                            for(int i=0; i<MAX_ACTIVE_PU; i++) {
                                if(powerups[i].ativo && bolas[b].x + TAMANHO_BOLA > powerups[i].x && bolas[b].x < powerups[i].x + 25 && bolas[b].y + TAMANHO_BOLA > powerups[i].y && bolas[b].y < powerups[i].y + 25) {
                                    powerups[i].ativo = false; spawn_explosao(powerups[i].x, powerups[i].y, 30, al_map_rgb(255,255,255), 1.0);
                                    bool p1_pegou = (bolas[b].vx > 0); int tp = powerups[i].tipo;
                                    if(tp==PU_INVERT) { if(p1_pegou) t_inv_p2=300; else t_inv_p1=300; } else if(tp==PU_SHRINK) { if(p1_pegou) t_shr_p2=400; else t_shr_p1=400; } else if(tp==PU_BLIND) { t_blind=240; } else if(tp==PU_VERTIGO) { timer_vertigo=400; } else if(tp==PU_LAG) { if(p1_pegou) t_freeze_p2=90; else t_freeze_p1=90; } else if(tp==PU_BIG) { if(p1_pegou) t_big_p1=400; else t_big_p2=400; } else if(tp==PU_HEAL) { if(p1_pegou) p1_hp+=CURA_AMOUNT; else p2_hp+=CURA_AMOUNT; } else if(tp==PU_SHIELD) { if(p1_pegou) shield_p1=true; else shield_p2=true; } else if(tp==PU_MAGNET) { if(p1_pegou) t_magnet_p1=400; else t_magnet_p2=400; } else if(tp==PU_SPEED) bolas[b].vx *= 1.5; else if(tp==PU_VIRUS) multiplicador_dano = 2; else if(tp==PU_OVERCLOCK) { multiplicador_dano = 3; bolas[b].vx *= 1.5; } else if(tp==PU_FIRE) { bolas[b].fireball = true; } else if(tp==PU_FORK) { if(!bolas[2].ativa) { bolas[2].ativa = true; bolas[2].x = bolas[b].x; bolas[2].y = bolas[b].y; bolas[2].vx = -bolas[b].vx; bolas[2].vy = -bolas[b].vy; spawn_explosao(bolas[b].x, bolas[b].y, 20, COR_PU_FORK, 1.0); } }
                                }
                            }
                        }

                        if(bolas[b].y<=0 || bolas[b].y+TAMANHO_BOLA>=LOGICA_H) { bolas[b].vy=-bolas[b].vy; spawn_explosao(bolas[b].x, bolas[b].y, 5, COR_BOLA, 0.5); }
                        bool col=false; float imp=0;
                        if(bolas[b].x < 20+LARGURA_RAQUETE && bolas[b].y+TAMANHO_BOLA > r1_y && bolas[b].y < r1_y+alt_r1 && bolas[b].vx < 0) { col=true; imp=((bolas[b].y+TAMANHO_BOLA/2)-(r1_y+alt_r1/2))/(alt_r1/2); spawn_explosao(bolas[b].x, bolas[b].y, 15, COR_P1, 1.0); }
                        if(bolas[b].x > LOGICA_W-20-LARGURA_RAQUETE && bolas[b].y+TAMANHO_BOLA > r2_y && bolas[b].y < r2_y+alt_r2 && bolas[b].vx > 0) { col=true; imp=((bolas[b].y+TAMANHO_BOLA/2)-(r2_y+alt_r2/2))/(alt_r2/2); spawn_explosao(bolas[b].x, bolas[b].y, 15, COR_P2, 1.0); }
                        if(col) { hitstop=10; glitch_timer=6; shake_timer=5; shake_force=4; float ang=imp*(3.14159/3); float v_total = sqrt(pow(bolas[b].vx,2)+pow(bolas[b].vy,2)) + 0.5; if(bolas[b].x < LOGICA_W/2) bolas[b].vx = v_total * cos(ang); else bolas[b].vx = -v_total * cos(ang); bolas[b].vy = v_total * sin(ang); if(!historia && !survival_mode) { rally_counter++; if(rally_counter >= 3) { spawn_powerup(true); rally_counter=0; } } }
                        
                        if(shield_p1 && bolas[b].x < 10 && bolas[b].vx < 0) { shield_p1 = false; bolas[b].vx = -bolas[b].vx * 1.5; spawn_explosao(10, bolas[b].y, 40, COR_PU_SHIELD, 2.0); shake_timer = 10; }
                        if(shield_p2 && bolas[b].x > LOGICA_W-10 && bolas[b].vx > 0) { shield_p2 = false; bolas[b].vx = -bolas[b].vx * 1.5; spawn_explosao(LOGICA_W-10, bolas[b].y, 40, COR_PU_SHIELD, 2.0); }

                        if(bolas[b].x < 0 || bolas[b].x > LOGICA_W) {
                            if(survival_mode) {
                                if(bolas[b].x < 0) { estado = GAME_OVER; } else { bolas[b].vx = -bolas[b].vx; }
                            } else {
                                hitstop=10; shake_timer=20; shake_force=10; glitch_timer=15; spawn_explosao(bolas[b].x, bolas[b].y, 50, COR_PARTICULA, 2.0);
                                ALLEGRO_COLOR cor_goal = (bolas[b].x < 0) ? COR_P2 : COR_P1; spawn_shockwave(bolas[b].x, bolas[b].y, cor_goal);
                                int dano_final = DANO_BASE * multiplicador_dano;
                                if(bolas[b].x < 0) { p2_score++; if(historia) p1_hp -= DANO_BASE; } else { p1_score++; if(historia) p2_hp -= dano_final; }
                                t_inv_p1=0; t_inv_p2=0; t_big_p1=0; t_big_p2=0; t_shr_p1=0; t_shr_p2=0; t_blind=0; timer_vertigo=0; multiplicador_dano=1; t_freeze_p1=0; t_freeze_p2=0; t_magnet_p1=0; t_magnet_p2=0; rally_counter=0; alt_r1 = ALTURA_RAQUETE_NORMAL; alt_r2 = ALTURA_RAQUETE_NORMAL;
                                if(historia) { if(p2_hp <= 0) { nivel_atual++; if(nivel_atual > 5) { estado = VITORIA_FINAL; rotacao_tela = 0; timer_vertigo = 0; shake_timer = 0; glitch_timer = 0; } else { estado = HISTORIA_INTRO; } } else if(p1_hp <= 0) { estado = GAME_OVER; rotacao_tela = 0; timer_vertigo = 0; shake_timer = 0; glitch_timer = 0; } } else { if(p1_score>=5) estado=MENU_PRINCIPAL; else if(p2_score>=5) estado=MENU_PRINCIPAL; }
                                bolas[0].x = LOGICA_W/2; bolas[0].y = LOGICA_H/2; float base_v = (historia && nivel_atual == 4) ? 5.5 : (historia ? 7.0 + nivel_atual : 7.0); bolas[0].vx = (rand()%2==0? base_v : -base_v); bolas[0].vy = 3.0; bolas[0].fireball = false; bolas[1].ativa = false; bolas[2].ativa = false; shield_p1 = false; shield_p2 = false; for(int i=0; i<MAX_ACTIVE_PU; i++) powerups[i].ativo=false;
                                if(historia && nivel_atual == 4) { bolas[1].ativa = true; bolas[1].x = LOGICA_W/2; bolas[1].y = LOGICA_H/2; bolas[1].vx = -7; bolas[1].vy = -4; }
                            }
                        }
                    }
                }
            }
            update_draw_particulas();
            al_clear_to_color(COR_BG);
            
            aplicar_camera(estado == JOGANDO && historia && nivel_atual==5);

            if (estado == JOGANDO || estado == HISTORIA_INTRO || estado == PAUSE) { desenhar_background(t_blind>0, (historia && nivel_atual==3), nivel_atual, historia); }
            al_set_blender(ALLEGRO_ADD, ALLEGRO_ONE, ALLEGRO_ONE);

            if(estado==MENU_PRINCIPAL) {
                if (img_menu_bg) al_draw_scaled_bitmap(img_menu_bg, 0, 0, al_get_bitmap_width(img_menu_bg), al_get_bitmap_height(img_menu_bg), 0, 0, LOGICA_W, LOGICA_H, 0);
                else al_clear_to_color(al_map_rgb(50, 0, 50)); 
                al_draw_filled_rectangle(LOGICA_W/2 - 250, 220, LOGICA_W/2 + 250, 520, COR_MENU_BOX);
                al_draw_rounded_rectangle(LOGICA_W/2 - 240, 230, LOGICA_W/2 + 240, 510, 10, 10, COR_P1, 2);
                float pulso = (sin(al_get_time() * 2) + 1.0) * 0.1 + 1.0;
                al_draw_text(fonte_g, al_map_rgb(0,0,0), LOGICA_W/2+4, 84, ALLEGRO_ALIGN_CENTRE, "CYBER SMASH"); 
                al_draw_text(fonte_g, al_map_rgb(0, 100 + (int)(155 * (pulso-1.0)*5), 255), LOGICA_W/2, 80, ALLEGRO_ALIGN_CENTRE, "CYBER SMASH");
                char* opts[] = {"JOGAR", "TUTORIAL", "OPCOES", "SAIR"};
                for(int i=0; i<4; i++) { int y = 260 + i * 60; if(i == opcao) al_draw_textf(fonte_m, COR_SELECAO, LOGICA_W/2, y, ALLEGRO_ALIGN_CENTRE, "> %s <", opts[i]); else al_draw_text(fonte_m, COR_TEXTO, LOGICA_W/2, y, ALLEGRO_ALIGN_CENTRE, opts[i]); }
                al_draw_text(fonte_p, al_map_rgb(100,100,100), 20, LOGICA_H - 30, ALLEGRO_ALIGN_LEFT, "DEV: SARMENTO | VER: 2.1 OPT");
            }
            else if(estado==MENU_TUTORIAL) {
                if (img_menu_bg) al_draw_tinted_scaled_bitmap(img_menu_bg, al_map_rgba_f(0.2, 0.2, 0.2, 1.0), 0, 0, al_get_bitmap_width(img_menu_bg), al_get_bitmap_height(img_menu_bg), 0, 0, LOGICA_W, LOGICA_H, 0);
                al_draw_filled_rectangle(50, 50, LOGICA_W-50, LOGICA_H-50, COR_MENU_BOX);
                
                // Título menor e mais para baixo
                al_draw_text(fonte_m, COR_SELECAO, LOGICA_W/2, 70, ALLEGRO_ALIGN_CENTRE, "GUIA DE SOBREVIVENCIA");

                int y_base = 130;
                int spacing = 30;

                // SECAO CONTROLES
                al_draw_text(fonte_m, COR_P1, LOGICA_W/2, y_base, ALLEGRO_ALIGN_CENTRE, "--- CONTROLES ---");
                al_draw_text(fonte_p, COR_TEXTO, LOGICA_W/2, y_base + spacing*1.5, ALLEGRO_ALIGN_CENTRE, "P1 (Esq): W/S = Mover | ESPACO = Dash");
                al_draw_text(fonte_p, COR_TEXTO, LOGICA_W/2, y_base + spacing*2.5, ALLEGRO_ALIGN_CENTRE, "P2 (Dir): Setas = Mover | ENTER = Dash");

                y_base += 140;

                // SECAO CORES
                al_draw_text(fonte_m, COR_P2, LOGICA_W/2, y_base, ALLEGRO_ALIGN_CENTRE, "--- CODIGO DE CORES ---");
                // Usando offsets X para alinhar as cores lado a lado
                al_draw_text(fonte_p, COR_PU_BIG, LOGICA_W/2 - 120, y_base + spacing*1.5, ALLEGRO_ALIGN_CENTRE, "[VERDE] = BUFF/CURA");
                al_draw_text(fonte_p, COR_PU_SPEED, LOGICA_W/2 + 120, y_base + spacing*1.5, ALLEGRO_ALIGN_CENTRE, "[VERMELHO] = ATAQUE");

                y_base += 100;

                // SECAO LISTA DE POWERUPS (Organizada em duas colunas virtuais para caber melhor)
                // Coluna 1
                al_draw_text(fonte_p, COR_TEXTO, LOGICA_W/2 - 150, y_base, ALLEGRO_ALIGN_CENTRE, "(!) INVERTE");
                al_draw_text(fonte_p, COR_TEXTO, LOGICA_W/2 - 150, y_base + 25, ALLEGRO_ALIGN_CENTRE, "(-) ENCOLHE");
                al_draw_text(fonte_p, COR_TEXTO, LOGICA_W/2 - 150, y_base + 50, ALLEGRO_ALIGN_CENTRE, "(X) CEGUEIRA");
                al_draw_text(fonte_p, COR_TEXTO, LOGICA_W/2 - 150, y_base + 75, ALLEGRO_ALIGN_CENTRE, "(@) VERTIGO");
                 al_draw_text(fonte_p, COR_TEXTO, LOGICA_W/2 - 150, y_base + 100, ALLEGRO_ALIGN_CENTRE, "(||) LAG");

                // Coluna 2
                al_draw_text(fonte_p, COR_TEXTO, LOGICA_W/2 + 150, y_base, ALLEGRO_ALIGN_CENTRE, "(+) AUMENTA/CURA");
                al_draw_text(fonte_p, COR_TEXTO, LOGICA_W/2 + 150, y_base + 25, ALLEGRO_ALIGN_CENTRE, "(U) MAGNETO");
                al_draw_text(fonte_p, COR_TEXTO, LOGICA_W/2 + 150, y_base + 50, ALLEGRO_ALIGN_CENTRE, "([]) ESCUDO");
                al_draw_text(fonte_p, COR_TEXTO, LOGICA_W/2 + 150, y_base + 75, ALLEGRO_ALIGN_CENTRE, "(>>) SPEED | (*) FIRE");
                al_draw_text(fonte_p, COR_TEXTO, LOGICA_W/2 + 150, y_base + 100, ALLEGRO_ALIGN_CENTRE, "(M) MULTI | (x2/x3) DANO");

                al_draw_text(fonte_p, al_map_rgb(255,255,0), LOGICA_W/2, 540, ALLEGRO_ALIGN_CENTRE, "PRESSIONE [ENTER] OU [ESC] PARA VOLTAR");
            }
            // ... (RESTO DOS MENUS MANTIDOS) ...
            else if(estado==MENU_OPCOES) {
                if (img_menu_bg) al_draw_tinted_scaled_bitmap(img_menu_bg, al_map_rgba_f(0.3, 0.3, 0.3, 1.0), 0, 0, al_get_bitmap_width(img_menu_bg), al_get_bitmap_height(img_menu_bg), 0, 0, LOGICA_W, LOGICA_H, 0);
                al_draw_filled_rectangle(LOGICA_W/2 - 250, 180, LOGICA_W/2 + 250, 500, COR_MENU_BOX);
                al_draw_text(fonte_g, COR_TEXTO, LOGICA_W/2, 120, ALLEGRO_ALIGN_CENTRE, "OPCOES DO SISTEMA");
                char som_txt[30]; sprintf(som_txt, "SOM: %s", som_ativo ? "LIGADO" : "DESLIGADO"); char fx_txt[30]; sprintf(fx_txt, "EFEITOS VISUAIS: %s", efeitos_visuais ? "ON" : "OFF"); char diff_txt[40]; char* diff_nome = (dificuldade_padrao==0)?"FACIL":(dificuldade_padrao==1?"MEDIO":"DIFICIL"); sprintf(diff_txt, "DIFICULDADE PADRAO: %s", diff_nome);
                char* op_texts[] = {som_txt, fx_txt, diff_txt, "VOLTAR"};
                for(int i=0; i<4; i++) { int y = 240 + i * 60; if(i==opcao) al_draw_text(fonte_m, COR_SELECAO, LOGICA_W/2, y, ALLEGRO_ALIGN_CENTRE, op_texts[i]); else al_draw_text(fonte_m, COR_TEXTO, LOGICA_W/2, y, ALLEGRO_ALIGN_CENTRE, op_texts[i]); }
                al_draw_text(fonte_p, COR_PU_VIRUS, LOGICA_W/2, 460, ALLEGRO_ALIGN_CENTRE, "Dificuldade Padrão afeta o modo Single Player Rápido.");
            }
            else if(estado==MENU_MODOS_JOGO) {
                if (img_menu_bg) al_draw_tinted_scaled_bitmap(img_menu_bg, al_map_rgba_f(0.3, 0.3, 0.3, 1.0), 0, 0, al_get_bitmap_width(img_menu_bg), al_get_bitmap_height(img_menu_bg), 0, 0, LOGICA_W, LOGICA_H, 0);
                else al_clear_to_color(COR_BG);
                al_draw_filled_rectangle(LOGICA_W/2 - 250, 150, LOGICA_W/2 + 250, 500, COR_MENU_BOX);
                al_draw_text(fonte_g, COR_TEXTO, LOGICA_W/2, 100, ALLEGRO_ALIGN_CENTRE, "SELECIONE O MODO");
                char* modes[] = {"MODO HISTORIA", "SINGLE PLAYER (PADRAO)", "TREINO BOSS", "PVP LOCAL", "CYBER SURVIVAL"};
                for(int i=0; i<5; i++) { int y = 220 + i * 50; if(i == opcao) al_draw_textf(fonte_m, COR_SELECAO, LOGICA_W/2, y, ALLEGRO_ALIGN_CENTRE, "> %s <", modes[i]); else al_draw_text(fonte_m, COR_TEXTO, LOGICA_W/2, y, ALLEGRO_ALIGN_CENTRE, modes[i]); }
                al_draw_text(fonte_p, al_map_rgb(150,150,150), LOGICA_W/2, 550, ALLEGRO_ALIGN_CENTRE, "[ESC] VOLTAR");
            }
            else if(estado==MENU_DIFICULDADE_SINGLE) { 
                if (img_menu_bg) al_draw_tinted_scaled_bitmap(img_menu_bg, al_map_rgba_f(0.3, 0.3, 0.3, 1.0), 0, 0, al_get_bitmap_width(img_menu_bg), al_get_bitmap_height(img_menu_bg), 0, 0, LOGICA_W, LOGICA_H, 0);
                else al_clear_to_color(COR_BG);
                al_draw_text(fonte_g, COR_TEXTO, LOGICA_W/2, 100, ALLEGRO_ALIGN_CENTRE, "DIFICULDADE");
                char* diffs[] = {"FACIL", "MEDIO", "DIFICIL"};
                for(int i=0; i<3; i++) { int y = 250 + i * 50; if(i == opcao) al_draw_textf(fonte_m, COR_SELECAO, LOGICA_W/2, y, ALLEGRO_ALIGN_CENTRE, "> %s <", diffs[i]); else al_draw_text(fonte_m, COR_TEXTO, LOGICA_W/2, y, ALLEGRO_ALIGN_CENTRE, diffs[i]); }
                al_draw_text(fonte_p, al_map_rgb(150,150,150), LOGICA_W/2, 550, ALLEGRO_ALIGN_CENTRE, "[ESC] VOLTAR");
            }
            else if(estado==MENU_SELECAO_BOSS) {
                if (img_menu_bg) al_draw_tinted_scaled_bitmap(img_menu_bg, al_map_rgba_f(0.3, 0.3, 0.3, 1.0), 0, 0, al_get_bitmap_width(img_menu_bg), al_get_bitmap_height(img_menu_bg), 0, 0, LOGICA_W, LOGICA_H, 0);
                al_draw_text(fonte_g, COR_TEXTO, LOGICA_W/2, 100, ALLEGRO_ALIGN_CENTRE, "SELECIONE O BOSS");
                char* bosses[] = {"1. FIREWALL", "2. GHOST VPN", "3. SINGULARITY", "4. RAID BACKUP", "5. KERNEL PANIC"};
                for(int i=0; i<5; i++) { int y = 220 + i * 50; if(i == opcao) al_draw_textf(fonte_m, COR_SELECAO, LOGICA_W/2, y, ALLEGRO_ALIGN_CENTRE, "> %s <", bosses[i]); else al_draw_text(fonte_m, COR_TEXTO, LOGICA_W/2, y, ALLEGRO_ALIGN_CENTRE, bosses[i]); }
                al_draw_text(fonte_p, al_map_rgb(150,150,150), LOGICA_W/2, 550, ALLEGRO_ALIGN_CENTRE, "[ESC] VOLTAR");
            }
            else if(estado==HISTORIA_INTRO) {
                if(img_bgs[nivel_atual]) al_draw_tinted_scaled_bitmap(img_bgs[nivel_atual], al_map_rgba_f(0.4, 0.4, 0.4, 1.0), 0, 0, al_get_bitmap_width(img_bgs[nivel_atual]), al_get_bitmap_height(img_bgs[nivel_atual]), 0, 0, LOGICA_W, LOGICA_H, 0);
                al_draw_text(fonte_g, COR_PU_VERTIGO, LOGICA_W/2, 200, ALLEGRO_ALIGN_CENTRE, nomes_niveis[nivel_atual]);
                al_draw_multiline_text(fonte_m, COR_LORE, LOGICA_W/2, 280, LOGICA_W - 100, 30, ALLEGRO_ALIGN_CENTRE, lore_niveis[nivel_atual]);
                al_draw_textf(fonte_p, COR_TEXTO, LOGICA_W/2, 450, ALLEGRO_ALIGN_CENTRE, "BOSS HP: %d", MAX_HP_BOSS);
                al_draw_text(fonte_p, COR_TEXTO, LOGICA_W/2, 500, ALLEGRO_ALIGN_CENTRE, "[ENTER] PARA INICIAR");
            }
            else if(estado==JOGANDO || estado==PAUSE) {
                if(historia) {
                    float hp1_pct = (float)p1_hp / MAX_HP_PLAYER; al_draw_filled_rectangle(20, 20, 220, 40, al_map_rgb(50,0,0)); al_draw_filled_rectangle(20, 20, 20 + (200 * hp1_pct), 40, COR_HP_BAR); al_draw_rectangle(20, 20, 220, 40, COR_TEXTO, 2); al_draw_textf(fonte_p, COR_TEXTO, 20, 45, 0, "HP: %d", p1_hp);
                    float hp2_pct = (float)p2_hp / MAX_HP_BOSS; al_draw_filled_rectangle(LOGICA_W - 220, 20, LOGICA_W - 20, 40, al_map_rgb(50,0,0)); al_draw_filled_rectangle(LOGICA_W - 20 - (200 * hp2_pct), 20, LOGICA_W - 20, 40, COR_HP_DMG); al_draw_rectangle(LOGICA_W - 220, 20, LOGICA_W - 20, 40, COR_TEXTO, 2); al_draw_textf(fonte_p, COR_TEXTO, LOGICA_W - 20, 45, ALLEGRO_ALIGN_RIGHT, "BOSS: %d", p2_hp);
                } else if(survival_mode) {
                    al_draw_textf(fonte_g, COR_NEON_CIANO, LOGICA_W/2, 40, ALLEGRO_ALIGN_CENTRE, "TEMPO: %.1fs", survival_time);
                } else { 
                    al_draw_textf(fonte_g, COR_P1, LOGICA_W/2-100, 40, ALLEGRO_ALIGN_CENTRE, "%d", p1_score); al_draw_textf(fonte_g, COR_P2, LOGICA_W/2+100, 40, ALLEGRO_ALIGN_CENTRE, "%d", p2_score); 
                }
                
                if(!historia && !survival_mode) {
                    for(int i=0; i<MAX_ACTIVE_PU; i++) {
                        if(powerups[i].ativo) {
                            ALLEGRO_COLOR c=COR_TEXTO; char* s="?";
                            if(powerups[i].tipo==PU_INVERT) { c=COR_PU_INVERT; s="!"; } else if(powerups[i].tipo==PU_BIG) { c=COR_PU_BIG; s="+"; } else if(powerups[i].tipo==PU_SPEED) { c=COR_PU_SPEED; s=">>"; } else if(powerups[i].tipo==PU_VERTIGO) { c=COR_PU_VERTIGO; s="@"; } else if(powerups[i].tipo==PU_SHRINK) { c=COR_PU_SHRINK; s="-"; } else if(powerups[i].tipo==PU_BLIND) { c=COR_PU_BLIND; s="X"; } else if(powerups[i].tipo==PU_HEAL) { c=COR_PU_HEAL; s="+"; } else if(powerups[i].tipo==PU_VIRUS) { c=COR_PU_VIRUS; s="x2"; } else if(powerups[i].tipo==PU_OVERCLOCK) { c=COR_PU_OVERCLOCK; s="x3"; }
                            else if(powerups[i].tipo==PU_FORK) { c=COR_PU_FORK; s="M"; } else if(powerups[i].tipo==PU_LAG) { c=COR_PU_LAG; s="||"; } else if(powerups[i].tipo==PU_SHIELD) { c=COR_PU_SHIELD; s="[]"; } else if(powerups[i].tipo==PU_MAGNET) { c=COR_PU_MAGNET; s="U"; } else if(powerups[i].tipo==PU_FIRE) { c=COR_PU_FIRE; s="*"; }
                            al_draw_filled_circle(powerups[i].x+12, powerups[i].y+12, 18 + sin(powerups[i].float_offset)*3, al_map_rgba_f(c.r*0.3, c.g*0.3, c.b*0.3, 0.5)); 
                            al_draw_filled_circle(powerups[i].x+12, powerups[i].y+15, 15, c);
                            al_draw_text(fonte_p, al_map_rgb(255,255,255), powerups[i].x+12, powerups[i].y+4, ALLEGRO_ALIGN_CENTRE, s);
                        }
                    }
                }

                if(multiplicador_dano > 1) al_draw_textf(fonte_p, COR_PU_OVERCLOCK, LOGICA_W/2, 80, ALLEGRO_ALIGN_CENTRE, "DAMAGE x%d", multiplicador_dano);
                if (historia) {
                    al_draw_text(fonte_p, COR_PU_VERTIGO, LOGICA_W/2, 10, ALLEGRO_ALIGN_CENTRE, nomes_niveis[nivel_atual]);
                    if(boss5_input_invertido && nivel_atual == 5) al_draw_text(fonte_m, al_map_rgb(255, 0, 0), LOGICA_W/2, 100, ALLEGRO_ALIGN_CENTRE, "!!! INPUT ERROR !!!");
                }

                for(int b=0; b<MAX_BOLAS; b++) {
                    if(!bolas[b].ativa) continue;
                    if(bolas[b].invisivel) { al_draw_rectangle(bolas[b].x, bolas[b].y, bolas[b].x+TAMANHO_BOLA, bolas[b].y+TAMANHO_BOLA, al_map_rgba(255,255,255,50), 1); } 
                    else {
                        ALLEGRO_COLOR cor_bola_atual = bolas[b].fireball ? COR_PU_FIRE : COR_BOLA; 
                        if(multiplicador_dano == 2) cor_bola_atual = COR_PU_VIRUS; if(multiplicador_dano == 3) cor_bola_atual = COR_PU_OVERCLOCK;
                        if(glitch_timer>0) { al_draw_filled_rectangle(bolas[b].x-5, bolas[b].y, bolas[b].x+10, bolas[b].y+15, al_map_rgba(255,0,0,100)); al_draw_filled_rectangle(bolas[b].x+5, bolas[b].y, bolas[b].x+20, bolas[b].y+15, al_map_rgba(0,255,255,100)); }
                        for(int i=0; i<10; i++) { float a=1.0-i/10.0; al_draw_filled_rectangle(bolas[b].rastro[i].x, bolas[b].rastro[i].y, bolas[b].rastro[i].x+TAMANHO_BOLA, bolas[b].rastro[i].y+TAMANHO_BOLA, al_map_rgba_f(0.5*a, 0.5*a, 0.2*a, a*0.5)); }
                        al_draw_filled_rectangle(bolas[b].x, bolas[b].y, bolas[b].x+TAMANHO_BOLA, bolas[b].y+TAMANHO_BOLA, cor_bola_atual);
                    }
                }
                for(int i=0; i<3; i++) { if(blocos[i].ativo) { if (img_barreira) { al_draw_scaled_bitmap(img_barreira, 0, 0, al_get_bitmap_width(img_barreira), al_get_bitmap_height(img_barreira), blocos[i].x, blocos[i].y, blocos[i].w, blocos[i].h, 0); } else { al_draw_filled_rectangle(blocos[i].x, blocos[i].y, blocos[i].x+blocos[i].w, blocos[i].y+blocos[i].h, COR_OBSTACULO); } } }

                if (img_player) { 
                    ALLEGRO_COLOR c_freeze = (t_freeze_p1>0) ? COR_PU_LAG : ((t_inv_p1>0)?COR_PU_INVERT:COR_P1);
                    al_draw_tinted_scaled_bitmap(img_player, c_freeze, 0, 0, al_get_bitmap_width(img_player), al_get_bitmap_height(img_player), 20, r1_y, LARGURA_RAQUETE, alt_r1, 0); 
                } else { ALLEGRO_COLOR c1=(t_inv_p1>0)?COR_PU_INVERT:COR_P1; al_draw_filled_rectangle(20, r1_y, 20+LARGURA_RAQUETE, r1_y+alt_r1, c1); }
                
                if(shield_p1) { al_draw_filled_rectangle(5, 0, 15, LOGICA_H, al_map_rgba(255, 20, 147, 100)); al_draw_rectangle(5, 0, 15, LOGICA_H, COR_PU_SHIELD, 2); }
                if(shield_p2) { al_draw_filled_rectangle(LOGICA_W-15, 0, LOGICA_W-5, LOGICA_H, al_map_rgba(255, 20, 147, 100)); al_draw_rectangle(LOGICA_W-15, 0, LOGICA_W-5, LOGICA_H, COR_PU_SHIELD, 2); }

                if (historia && nivel_atual >= 1 && nivel_atual <= 5 && img_bosses[nivel_atual]) {
                    ALLEGRO_BITMAP *boss_sprite = img_bosses[nivel_atual];
                    ALLEGRO_COLOR c_boss = al_map_rgb(255,255,255);
                    if(nivel_atual == 2) { 
                        float alpha = (sin(tempo_global * 5.0) + 1.0) * 0.5 * 0.7 + 0.1; 
                        c_boss = al_map_rgba_f(alpha, alpha, alpha, alpha);
                    }
                    if(t_freeze_p2 > 0) c_boss = COR_PU_LAG;
                    float draw_x = LOGICA_W - 20 - (al_get_bitmap_width(boss_sprite)/2) - (LARGURA_RAQUETE/2);
                    float draw_y = r2_y + (alt_r2/2) - (al_get_bitmap_height(boss_sprite)/2);
                    
                    if(nivel_atual == 5 && boss5_input_invertido) {
                        if(rand()%5==0) { draw_x += (rand()%20-10); draw_y += (rand()%20-10); } 
                    }
                    al_draw_tinted_bitmap(boss_sprite, c_boss, draw_x, draw_y, 0);
                } else {
                    if (img_player) {
                        ALLEGRO_COLOR c2 = (t_inv_p2>0) ? COR_PU_INVERT : ((t_freeze_p2>0)?COR_PU_LAG:COR_P2);
                        al_draw_tinted_scaled_rotated_bitmap(img_player, c2, al_get_bitmap_width(img_player)/2, al_get_bitmap_height(img_player)/2, LOGICA_W - 20 - LARGURA_RAQUETE/2, r2_y + alt_r2/2, (float)LARGURA_RAQUETE / al_get_bitmap_width(img_player), (float)alt_r2 / al_get_bitmap_height(img_player), 0, ALLEGRO_FLIP_HORIZONTAL);
                    } else { ALLEGRO_COLOR c2=(t_inv_p2>0)?COR_PU_INVERT:COR_P2; al_draw_filled_rectangle(LOGICA_W-20-LARGURA_RAQUETE, r2_y, LOGICA_W-20, r2_y+alt_r2, c2); }
                }
                
                if(historia && nivel_atual == 5 && boss5_input_invertido) {
                    if(rand()%10==0) {
                        float gx = rand()%LOGICA_W; float gy = rand()%LOGICA_H;
                        al_draw_filled_rectangle(gx, gy, gx + rand()%100, gy + rand()%20, COR_GLITCH_RED);
                    }
                }

                float st1=(float)p1_stam/STAMINA_MAX*100.0; al_draw_filled_rectangle(20, LOGICA_H-20, 20+st1, LOGICA_H-10, p1_stam>CUSTO_DASH?COR_P1:al_map_rgb(255,0,0));
                float st2=(float)p2_stam/STAMINA_MAX*100.0; al_draw_filled_rectangle(LOGICA_W-120, LOGICA_H-20, LOGICA_W-120+st2, LOGICA_H-10, p2_stam>CUSTO_DASH?COR_P2:al_map_rgb(255,0,0));
            }
            
            // --- DESENHO DO MENU DE PAUSE ---
            if(estado==PAUSE) {
                al_draw_filled_rectangle(0, 0, LOGICA_W, LOGICA_H, COR_PAUSE_OVERLAY);
                al_draw_text(fonte_g, COR_TEXTO, LOGICA_W/2, 200, ALLEGRO_ALIGN_CENTRE, "PAUSA");
                char* popts[] = {"CONTINUAR", "REINICIAR", "SAIR"};
                for(int i=0; i<3; i++) {
                    int y = 300 + i * 50;
                    if(i==pause_opcao) al_draw_textf(fonte_m, COR_SELECAO, LOGICA_W/2, y, ALLEGRO_ALIGN_CENTRE, "> %s <", popts[i]);
                    else al_draw_text(fonte_m, COR_TEXTO, LOGICA_W/2, y, ALLEGRO_ALIGN_CENTRE, popts[i]);
                }
            }

            else if(estado==GAME_OVER) {
                 al_clear_to_color(al_map_rgb(20, 0, 0));
                 al_draw_text(fonte_g, al_map_rgb(255,0,0), LOGICA_W/2, 250, ALLEGRO_ALIGN_CENTRE, "GAME OVER");
                 if(survival_mode) al_draw_textf(fonte_m, COR_TEXTO, LOGICA_W/2, 320, ALLEGRO_ALIGN_CENTRE, "SOBREVIVEU: %.1fs", survival_time);
                 al_draw_text(fonte_p, COR_TEXTO, LOGICA_W/2, 380, ALLEGRO_ALIGN_CENTRE, "PRESSIONE ENTER PARA REINICIAR");
            }
            else if(estado==VITORIA_FINAL) {
                 al_clear_to_color(al_map_rgb(0, 20, 40));
                 al_draw_text(fonte_g, COR_NEON_CIANO, LOGICA_W/2, 200, ALLEGRO_ALIGN_CENTRE, "SISTEMA RESTAURADO");
                 al_draw_text(fonte_m, COR_TEXTO, LOGICA_W/2, 300, ALLEGRO_ALIGN_CENTRE, "O Kernel foi estabilizado.");
                 al_draw_text(fonte_p, COR_TEXTO, LOGICA_W/2, 450, ALLEGRO_ALIGN_CENTRE, "PRESSIONE ENTER PARA O MENU");
            }

            al_set_blender(ALLEGRO_ADD, ALLEGRO_ONE, ALLEGRO_INVERSE_ALPHA);
            ALLEGRO_TRANSFORM id; al_identity_transform(&id); al_use_transform(&id);
            al_flip_display();
        }
    }
    
    // Cleanup
    for(int i=1; i<=5; i++) { if(img_bgs[i]) al_destroy_bitmap(img_bgs[i]); if(img_bosses[i]) al_destroy_bitmap(img_bosses[i]); }
    if(img_player) al_destroy_bitmap(img_player); if(img_barreira) al_destroy_bitmap(img_barreira); if(img_blackhole) al_destroy_bitmap(img_blackhole); if(img_p_spark) al_destroy_bitmap(img_p_spark); if(img_p_dust) al_destroy_bitmap(img_p_dust); if(img_menu_bg) al_destroy_bitmap(img_menu_bg);
    if (musica_pvp) al_destroy_audio_stream(musica_pvp); if (musica_fase) al_destroy_audio_stream(musica_fase); if (musica_boss) al_destroy_audio_stream(musica_boss);
    
    al_destroy_display(display); al_destroy_timer(timer); al_destroy_event_queue(fila);
    return 0;
}
