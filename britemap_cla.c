/* 
britemap_cla.c  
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
#include <string.h>
#include <time.h>

#define STB_IMAGE_IMPLEMENTATION
#include "headers/stb_img/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "headers/stb_img/stb_image_write.h"

#include "headers/britemap.h"


void print_exit_message() {
    printf("Press ENTER to close the program.");
    getchar();
}


int convert_to_bool(char *str) {
    #define STR_EQ(a, b) (strcmp(a, b) == 0)
    if (STR_EQ(str, "True") || STR_EQ(str, "true") || STR_EQ(str, "TRUE") || STR_EQ(str, "1")) {
        return 1;
    }
    if (STR_EQ(str, "False") || STR_EQ(str, "false") || STR_EQ(str, "FALSE") || STR_EQ(str, "0")) {
        return 0;
    }

    printf("Error! Unknown parameter '%s' failed to conform to true/false dichotomy.\n", str);
    exit(1);
}


int main(int argc, char *argv[]) {
    srand(time(NULL));

    int width, height, channels;
    byte *img = NULL;

    ImageDescriptor stipImgDesc, imgDesc;

    char *image_path;
    char *output_path;
    
    if (argc != 3 && argc != 4) {
        printf("Insufficient argument count.\n");
        printf("Please type following arguments in either of the following forms (with file extensions):\n");

        printf(">>> 'britemap.exe {input_file} {output_file}'\n");
        printf(">>> 'britemap.exe {input_file} {output_file} {grain reduction on? (true/false)}'\n\n");
        
        exit(1);
    }

    image_path = argv[1];
    output_path = argv[2];
        
    img = stbi_load(image_path, &width, &height, &channels, 0);
    if (img == NULL) {
        printf("Error in loading the image '%s'.\n", image_path);
        exit(1);
    }
    
    imgDesc = (ImageDescriptor) {
        img, width, height, channels
    };

    if (argc == 4) {
        brightness_stipple(
            &imgDesc, 
            &stipImgDesc, 
            convert_to_bool(argv[3])
        );
    }
    else {
        brightness_stipple(&imgDesc, &stipImgDesc, 0);
    }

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