/* 
britemap_interactive.c 
author: AntimonyXD
creation date: nov. 7th 2026
modified date: dec. 8th 2026
version: -
*/

/*
DESC.:
Britemapping, or the "photocopier effect",
is achieved through taking every pixel in an image, 
and then using that pixel's brightness
to calculate the chance that 
the corresponding pixel in the output image 
is on (green) or off (black).
*/

/*
WARNING: 
The files 'britemap_cla.c' and 'britemap_interactive.c' are not to be compiled together, 
they are separate implementations of the same project.

britemap_cla.c : Takes in arguments through the command line.
britemap_interactive.c : Takes in arguments one at a time through reading in responses to input prompts.
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define STB_IMAGE_IMPLEMENTATION
#include "headers/stb_img/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "headers/stb_img/stb_image_write.h"

#include "headers/britemap.h"


void get_image_path(const char *path, int max_path_size) {
    char input_specifier[32] = "%";

    char num_str[16];
    snprintf(num_str, sizeof(num_str), "%d", max_path_size);

    strcat(input_specifier, num_str);
    strcat(input_specifier, "s");
    
    printf("Insert image path (max %d chars): ", max_path_size);
    scanf(input_specifier, path);
}


void print_exit_message() {
    printf("Press ENTER to close the program.");
    getchar();
    getchar();
}


int ask_for_grain_reduction() {
    char grain[8];
    while (1) {
        printf("Grain Reduction (y/n)?: ");

        scanf("%8s", grain);
        if (grain[0] == 'y' || grain[0] == 'Y') {
            return 1;
        }
        else if (grain[0] == 'n' || grain[0] == 'N'){
            return 0;
        }
        
        printf("Invalid answer. Type either 'y' or 'n'.\n\n");
        getchar();
    }
}


int main() {
    srand(time(NULL));

    int width, height, channels;
    byte *img = NULL;

    ImageDescriptor stipImgDesc;
    ImageDescriptor imgDesc;
    
    char image_path[256];
    char output_path[256];
    
    printf("** BRITEMAP.EXE (Photocopier Effect) **\n\n");

    printf("[INPUT] ");
    get_image_path(image_path, ARR_LEN(image_path));
    
    img = stbi_load(image_path, &width, &height, &channels, 0);
    if (img == NULL) {
        printf("Error in loading the image '%s'.\n\n", image_path);
        print_exit_message();
        exit(1);
    }
    
    imgDesc = (ImageDescriptor) {
        img, width, height, channels
    };
    
    printf("[OUTPUT] ");
    get_image_path(output_path, ARR_LEN(output_path));

    brightness_stipple(
        &imgDesc, 
        &stipImgDesc, 
        ask_for_grain_reduction()
    );

    stbi_write_png(
        output_path,
        stipImgDesc.width,
        stipImgDesc.height,
        stipImgDesc.channels,
        stipImgDesc.image_path,
        stipImgDesc.width * stipImgDesc.channels
    );
    
    printf("\nCOMPLETE!\n");
    print_exit_message();

    free(img);
    free(stipImgDesc.image_path);

    return 0;
}