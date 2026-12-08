/* britemap.h */

#ifndef BRITEMAP_H
#define BRITEMAP_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include <math.h>

typedef unsigned char byte;

typedef struct {
    byte *image_path;
    int width, height;
    int channels;
} ImageDescriptor;


#define ARR_LEN(x) (sizeof(x) / sizeof(x[0]))

/* FUNCTION DECLARATIONS */

//
void print_exit_message(); /* to be defined in the .c files that use it */
static inline byte luminance(byte r, byte g, byte b);
static inline int get_chance(byte brightness);
void brightness_stipple(ImageDescriptor *in_desc, ImageDescriptor *out_desc, int sharp);

/* FUNCTION DEFINITIONS */

static inline byte luminance(byte r, byte g, byte b) {
    return (byte)((54*r + 183*g + 18*b) >> 8);
}

#define PI_F 3.1415927F
static inline int get_chance(byte brightness) {
    float b_norm = brightness / 255.0F;
    float b = 0.5F * (1.0F - cosf(PI_F * b_norm));

    return (int)(256.0F * b);
}

static inline int best_of_one(int chance) {
    return (rand() % 256) < chance;
}

static inline int best_of_three(int chance) {
    return 
        ((rand() % 256) < chance) +
        ((rand() % 256) < chance) +
        ((rand() % 256) < chance) >= 2;
}

#define LIGHT (byte[]){128, 255, 0, 255}
#define DARK (byte[]){48, 48, 48, 255}
void brightness_stipple(ImageDescriptor *in_desc, ImageDescriptor *out_desc, int sharp) {
    int (*bright_pixel)(int) = sharp ? best_of_three : best_of_one;

    byte brightness;
    int chance;

    uint64_t in_img_size = (uint64_t)in_desc->width * (uint64_t)in_desc->height * (uint64_t)in_desc->channels;
    byte *img = in_desc->image_path;

    // allocate space for result image
    byte *res_img = (byte *)malloc(
        sizeof(byte) * in_desc->width * in_desc->height * in_desc->channels
    );

    // null check
    if (res_img == NULL) {
        printf("Unable to allocate memory for the output image.\n");
        exit(1);
    }

    for (
        byte *p = img, *pg = res_img;
        p != img + in_img_size;
        p += in_desc->channels, pg += in_desc->channels
    ) {
        // calculates the brightness of the specific pixel
        brightness = luminance(*p, *(p + 1), *(p + 2));

        // calculates the chance the corresponding pixel in result image is light
        chance = get_chance(brightness);
        
        if (bright_pixel(chance)) {
            *pg = LIGHT[0];
            *(pg + 1) = LIGHT[1];
            *(pg + 2) = LIGHT[2];
            
            if (in_desc->channels == 4) {
                *(pg + 3) = *(p + 3);
            }
        }
        else {
            *pg = DARK[0];
            *(pg + 1) = DARK[1];
            *(pg + 2) = DARK[2];
            
            if (in_desc->channels == 4) {
                *(pg + 3) = DARK[3];
            }
        }
    }

    out_desc->image_path = res_img;
    out_desc->width = in_desc->width;
    out_desc->height = in_desc->height;
    out_desc->channels = in_desc->channels;

    return;
}

#endif