#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <Python.h>
#define uchar unsigned char

void help_message(void) {
    printf("[fckstr] Image Editor\n"
       "--------------------\n"
       "\n"
       "ABOUT:\n"
       "  Fckstr is a lightweight tool for editing images\n"
       "  directly from your terminal.\n"
       "\n"
       "USAGE:\n"
       "  fckstr <IMAGE_PATH> <OPTION>\n"
       "\n"
       "OPTIONS:\n"
       "  -gray        Convert image to grayscale\n"
       "  -invert      Invert image colors\n"
       "  -threshold   Convert image to black and white\n"
       "  -negative    applies negative effect onto the image\n"
       "  -saturation  Saturates the image\n" 
       "  -ascii       turn image into ascii art\n"       
       "  --version    Display version information\n"
       "  --help       Display this help message\n"
       "\n"
       "EXAMPLES:\n"
       "  fckstr test.png -gray\n"
       "  fckstr test.png -invert\n"
       "  fckstr test.png -threshold\n"
       "  fckstr test.png -negative\n"
       "  fckstr test.png -saturation -<NUMBER_OF_CHOICE>\n"
       "  fckstr test.png -ascii\n"
       "\n"
       "------------------------------------------------\n"
       "  Fckstr - Beta 0.0.4\n"
       "  -made by k3iz3r-\n");
       exit(0);
}

void brightness_calculation(int *r, int *g, int *b, int threshold) {
    int brightness = (*r+*g+*b)/3;
        if (brightness > threshold) {
             *r = 255;
             *g = 255;
             *b = 255;
        }
        else {
            *r = 0;
            *g = 0;
            *b = 0;
        } 
}

int user_cli_args (int argc, char **argv) {
    if (argc == 2 && strcmp(argv[1],"--version")==0) {
        printf("fckstr version: 0.0.4");
        exit(1);
    }
    if (argc == 1) {
        printf("You must provide more arguements!\nuse '--help' for more information");
        exit(1);
    }
    if (argc == 2 && strcmp(argv[1],"--help")==0) {
        help_message();
    }
}

void apply_gray_scale (uchar *img, int width, int height, int channels) {
        for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int index = (y * width + x) * channels;
           int r = img[index];
           int g = img[index + 1];
           int b = img[index + 2];
            int gray = (r + g + b) / 3;
            img[index] = gray;
            img[index+1] = gray;
            img[index+2] = gray;
        }
    }

}

void apply_invert(uchar *img, int width, int height, int channels) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int index = ( y * width + x) * channels;
            int r = img[index];
            int g = img[index+1];
            int b = img[index+2];
            int r_invert = 255 - r;
            int g_invert = 255 - g;
            int b_invert = 255 - b;
            img[index] = r_invert;
            img[index+1] = g_invert;
            img[index+2] = b_invert;
        }
        
     }
}

void apply_threshold(uchar *img, int width, int height, int channels,int threshold) {
        for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int index = (y * width + x) *channels;
            int r = img[index];
            int g = img[index+1];
            int b = img[index+2];
            brightness_calculation(&r,&g,&b,threshold);
            img[index] = r;
            img[index+1] = g;
            img[index+2] = b;
        }
     }
}

void apply_negative (uchar *img, int width, int height, int channels) {
    for (int y = 0; y < height; y++){
        for (int x = 0; x < width; x++){
            int index = ( y * width + x) *channels;
            int r = img[index];
            int g = img[index+1];
            int b = img[index+2];
            int gray = (r+g+b)/3;
            int new_r = 255 - gray;
            int new_g = 255 - gray;
            int new_b = 255 - gray;
            img[index] = new_r;
            img[index+1] = new_g;
            img[index+2] = new_b;
        }
    }
}

void apply_saturation (uchar *img, int width, int height, int channels,char **argv, int argc) {
    double factor = atof(argv[3]);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int index = (y * width + x) * channels;
            int r = img[index];
            int g = img[index+1];
            int b = img[index+2];
            int gray = (r + g + b )/3;
            double new_r = gray + (r - gray) *factor;
            double new_g = gray + (g - gray) *factor;
            double new_b = gray + (b - gray) *factor;
            if (new_r < 0) {
                new_r = 0;
            }
            else if (new_r > 255) {
                new_r = 255;
            }
            if (new_g < 0) {
                new_g = 0;
            }
            else if (new_g > 255) {
                new_g = 255;
            }
            if (new_b < 0) {
                new_b = 0;
            }
            else if (new_b > 255) {
                new_b = 255;
            }
            img [index] = new_r;
            img [index+1] = new_g;
            img [index+2] = new_b;
             
        }
    }
}

void run_ascii_py_lib_colored (char **argv) {
    PyConfig config;
    PyConfig_InitPythonConfig(&config);

    config.module_search_paths_set = 1;
    PyWideStringList_Append(&config.module_search_paths, L"src/PyEmbed/python314.zip");
    PyWideStringList_Append(&config.module_search_paths, L"src/PyEmbed");
    PyWideStringList_Append(&config.module_search_paths, L"src/PyEmbed/site-packages");

    config.home = Py_DecodeLocale("src/PyEmbed", NULL);

    Py_InitializeFromConfig(&config);
    
    PyConfig_Clear(&config);
    PyObject *str_obj = PyUnicode_FromString(argv[1]);
    PyObject *main_module = PyImport_AddModule("__main__");
    PyObject_SetAttrString(main_module, "input_img_name", str_obj);

    PyRun_SimpleString(
        "from ascii_magic import AsciiArt\n"
        "my_art = AsciiArt.from_image(input_img_name)\n"
        "my_art.to_image_file('fckstr_ASCII_art.png',columns=120, full_color=True)\n"
    );
    Py_DECREF(str_obj);
    Py_FinalizeEx();
}

void effect_engine(uchar *img, int width, int height,int channels,int threshold,char **argv, int argc){
    if (argc == 3 && strcmp (argv [2], "-gray")==0) {
    apply_gray_scale(img, width, height, channels);  
    stbi_write_png("fckstr_gray.png", width, height, channels, img, (width*channels));
    }


    else if (argc == 3 && strcmp (argv[2], "-invert")==0) 
    {
     apply_invert(img,width,height,channels);
     stbi_write_png("fckstr_invert.png", width, height, channels, img, (width*channels));
    }

    else if (argc == 3 && strcmp (argv[2], "-threshold")==0) {
    apply_threshold(img,width,height,channels,threshold);
    stbi_write_png("fckstr_threshold.png", width, height, channels, img, (width*channels));
    }
    else if (argc == 3 && strcmp (argv[2],"-negative")==0){
        apply_negative(img,width,height,channels);
        stbi_write_png("fckstr_negative.png", width, height, channels, img, (width*channels));
    }
    else if (argc == 4 && strcmp(argv[2],"-saturation")==0){
        apply_saturation(img,width,height,channels,argv,argc);
        stbi_write_png("fckstr_saturated.png", width, height, channels, img, (width*channels));
    }
    else if (argc == 3 && strcmp(argv[2],"-ascii")==0) {
        run_ascii_py_lib_colored(argv);
    }
    
}

int main (int argc, char **argv) {
    user_cli_args(argc,argv);

    int height, width, channels;
    int threshold = 128;

    uchar *img = stbi_load(argv[1],&width,&height,&channels,0);

    if (img == NULL) {
        printf("failed to load the image: %s\n",stbi_failure_reason());
        return 1;
    }

    effect_engine(img,width,height,channels,threshold,argv,argc);


    return 0;
}
