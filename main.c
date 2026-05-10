#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Charge_s {
    float x;
    float y;
    float q;
    float vx;
    float vy;
} Charge;

void update_position (Charge * tableau_charge, int taille,int width, int height) {
    for (int i = 0; i < taille; i++) {
        float fx_total = 0.0f;
        float fy_total = 0.0f;
        for (int j = 0; j < taille; j++) {
            if (i != j) {
                float dx = (float)(tableau_charge[i].x - tableau_charge[j].x);
                float dy = (float)(tableau_charge[i].y - tableau_charge[j].y);

                float r2 = (dx * dx) + (dy * dy) + 0.1f;
                float r = sqrtf(r2);
                float r3 = r2 * r;
                float produit_charges = tableau_charge[i].q * tableau_charge[j].q;

                fx_total += (produit_charges * dx) / r3;
                fy_total += (produit_charges * dy) / r3;
            }
        }
        tableau_charge[i].vx += fx_total*0.01f;
        tableau_charge[i].x += tableau_charge[i].vx;
        tableau_charge[i].vy += fy_total*0.01f;
        tableau_charge[i].y += tableau_charge[i].vy;
        if (tableau_charge[i].x > width) {
            tableau_charge[i].x = width;
            tableau_charge[i].vx = - tableau_charge[i].vx;
        }
        if (tableau_charge[i].x < 0) {
            tableau_charge[i].x = 0;
            tableau_charge[i].vx = - tableau_charge[i].vx;
        }
        if (tableau_charge[i].y > height) {
            tableau_charge[i].y = height;
            tableau_charge[i].vy = - tableau_charge[i].vy;
        }
        if (tableau_charge[i].y < 0) {
            tableau_charge[i].y = 0;
            tableau_charge[i].vy = - tableau_charge[i].vy;
        }
    }
}

float calcul_potentiel (Charge * tableau_charge,int x ,int y, int taille)  {
    float val = 0;
    for (int i = 0; i <taille; i ++) {
        int xi = tableau_charge[i].x;
        int yi = tableau_charge[i].y;
        val += (tableau_charge[i].q) / (sqrtf((x - xi)*(x-xi) + (y-yi)*(y-yi) + 0.1f) );
    }
    return val;
}

int main(void) {
    srand(time(NULL));
    int width = 1920, height = 1080;
    int taille = 100;
    Charge * tableau_charge = (Charge *) malloc(taille * sizeof(Charge));
    for (int i = 0; i < taille; i ++) {
        Charge vi = {rand() % width, rand() % height, (rand() % 201) - 100 , 0.f, 0.f};
        tableau_charge[i] = vi;
    }
    char filename[256];
    for (int image = 0; image < 520; image ++) {

        snprintf(filename, sizeof(filename), "Nebula_Electrostatica_%d.ppm", image);
        FILE *f = fopen(filename, "w");
        fprintf(f, "P3\n%d %d\n255\n", width, height);

        for (int y = 0;  y < height; y++) {
            for (int x = 0; x < width; x ++) {
                float V = calcul_potentiel(tableau_charge, x, y, taille);
                float v_norm = atanf(V * 0.1f) * (2.0f / 3.14159265f);
                float ondes = (sinf(V * 8.0f) + 1.0f) * 0.5f;

                float r_f = 0.0f, g_f = 0.0f, b_f = 0.0f;

                if (v_norm > 0.0f) {
                    r_f = v_norm + ondes * 0.5f;
                    g_f = v_norm * 0.2f + ondes * 0.1f;
                    b_f = v_norm * 0.5f;
                } else {
                    float v_abs = -v_norm;
                    r_f = v_abs * 0.05f;
                    g_f = v_abs * 0.6f + ondes * 0.15f;
                    b_f = v_abs + ondes * 0.2f;
                }

                float halo = powf(fabsf(v_norm), 8.0f);
                r_f += halo;
                g_f += halo;
                b_f += halo;

                int r = (int)(fminf(1.0f, fmaxf(0.0f, r_f)) * 255);
                int g = (int)(fminf(1.0f, fmaxf(0.0f, g_f)) * 255);
                int b = (int)(fminf(1.0f, fmaxf(0.0f, b_f)) * 255);
                fprintf(f, "%d %d %d ", r, g, b);

            }
            fprintf(f, "\n");
        }
        fclose(f);
        update_position(tableau_charge,taille,width,height);
    }
        free(tableau_charge);

    int resultat = system("ffmpeg -y -framerate 24 -start_number 8 -i Nebula_Electrostatica_%d.ppm -c:v libx264 -pix_fmt yuv420p video_finale.mp4");
    return 0;
}
