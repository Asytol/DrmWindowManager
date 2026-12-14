#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include "DrmManager.h"

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

struct dumb_framebuffer MainBuffer;

struct png {
    FILE* fptr;

    uint width;
    uint height;
    uint8_t bit_depth;
    uint8_t color_type;
    uint8_t compression_method;
    uint8_t filter_method;
    uint8_t interlace_method;

    uint8_t crc[4];
};

const static uint8_t png_start[8] = {137,80,78,71,13,10,26,10}; 

//Compression


void CompressHaufman(char* text){
    uint32_t UsedCharacters[255] = { 0 };
    char* ptr = text;

    while(*ptr != '\0'){
        UsedCharacters[*ptr] += 1;
    }

    
}

uint8_t ReadFixedbits(uint16_t byte){
	8bit_byte = (byte & 65280);
	7bit_byte = (byte & 65024);
	9bit_byte = (byte & 65408);

	if (8bit_byte >= 48 && 8bit_byte <= 191){
		return 8bit_byte - 48;
	}
	else if (7bit_byte >= 0 && 7bit_byte <= 23){
		return 7bit_byte + 256;
	}
	else if (8bit_byte >= 192 && 8bit_byte <= 199){
		return 8bit_byte + 88;
	}
	else if (9bit_byte >= 400 && 9bit_byte <= 511){
		return 9bit_byte - 256;
	}

	return byte;
}

void Interpret_FixedHauffmanCodes(){
	
}

void DecompressHaufman(){

}



void DeflateUncompress(uint8_t* compressed_array, uint array_len){
    uint8_t* ptr = compressed_array;

    while(true){
        uint8_t BlockInfo = *ptr;
        ptr++;

        uint8_t BTYPE = (BlockInfo & 192); //Blockinfo & 01100000
	printf("BTYE = %d\n",BTYPE);
	if (BTYPE == 0){ //uncompressed
            uint8_t LEN = (BlockInfo & 24) >> 1; //Blockinfo & 00011000
            uint8_t NLEN = (BlockInfo & 6) >> 1; //Blockinfo & 00000110

            uint8_t TotalLength = LEN + NLEN;
        }
        else{
            printf("error in decoding, BTYPE is 11\n");
	    exit(EXIT_FAILURE);
        }

        if ((BlockInfo & 0xff) != 0){
            printf("final block inside compressed array\n");
            break;
        }
    }
}

int readint(FILE* fptr){
    uint8_t array[4];

    fread(&array,sizeof(uint8_t),4,fptr);

    int result = array[0];
    result <<= 8;
    result += array[1];
    result <<= 8;
    result += array[2];
    result <<= 8;
    result += array[3];

    return result;
}

uint8_t check_png(FILE* fptr){
    fseek(fptr,0,SEEK_SET);
    
    uint8_t buffer[8];

    fread(&buffer,sizeof(uint8_t),8,fptr);

    for (uint8_t pixel = 0; pixel < 8;pixel++){
        if (buffer[pixel] != png_start[pixel]){
            fseek(fptr, 0, SEEK_SET);
            return false;
        }
    }

    fseek(fptr, 0, SEEK_SET);
    return true;
}

// Ancillary Bit // if (bit 5, byte 1) is 0 then it's critical for file integrity
// Private Bit // if (bit 5, byte 2) is 0 then it's public
// Reserved Bit // (bit 5, byte 3) reserved for possible future expantions
// safe bit to copy // if (bit 5, byte 4) is 0 then it's safe for editors to copy, if it's 1 it's unsafe and critical.



void RenderIDATChunk(struct png* png,uint8_t* byte_array, size_t array_len){

    memset(MainBuffer.data, 0xff, MainBuffer.size);

    /*
    for(int i = 0; i < MainBuffer.height; i++){
	printf("setting data to mainbuffer...\n");
	memcpy(MainBuffer.data + (i*MainBuffer.width), byte_array, png -> width);
    }*/

    for (int i = 0; i < array_len; i += 4){
	//memset(MainBuffer.data + i, byte_array[i], 1);
	memset(MainBuffer.data + i, 0xff, 1);
	memset(MainBuffer.data + i + 1, 0x00, 1);
	memset(MainBuffer.data + i + 2, 0x00, 1);
	memset(MainBuffer.data + i + 3, 0x00, 1);
    }
}

void ReadPngLine(struct png* png){
    uint byte_amount;

    FILE* fptr = png -> fptr;
    byte_amount = readint(fptr);
    printf("byte amount: %d\n",byte_amount);

    uint8_t byte_type[5];
    fread(&byte_type,sizeof(uint8_t),4,fptr);
    byte_type[4] = '\0';

    printf("byte type: %s\n",byte_type);

    if (strcmp("IDAT", byte_type) == 0){
	uint8_t byte_array[byte_amount];
	fread(&byte_array, sizeof(uint8_t), byte_amount,fptr);

	RenderIDATChunk(png, byte_array, byte_amount);

	uint crc;
	crc = readint(fptr);
	printf("crc: %d\n",crc);
    }

}

void InitialisePng(struct png* png){
    FILE* fptr = png -> fptr;
    uint length;

    length = readint(fptr);
    if (length != 13){printf("Invalid length  of IHDR"); exit(EXIT_FAILURE);}


    uint8_t type[5];
    fread(&type,sizeof(uint8_t),4,fptr);
    type[4] = '\0';

    printf("Type: %s\n",type);

    if (strcmp(type, "IHDR") != 0){
        printf("Starting chunk is not IHDR");
        exit(EXIT_FAILURE);
    }



    png->width = readint(fptr);
    png->height = readint(fptr);
    printf("height: %d width: %d\n",png->height,png->width);
    uint8_t info_array[5];

    fread(&info_array,sizeof(uint8_t),5,fptr);

    png -> bit_depth = info_array[0];
    png -> color_type =  info_array[1];
    png -> compression_method = info_array[2];
    png -> filter_method = info_array[3];
    png -> interlace_method = info_array[4];

    fread(&(png -> crc),sizeof(uint8_t),4,fptr);
}



int main(int argc, char** argv){

    FILE* fptr = fopen("image.png","r");

    OpenFrameBuffer(argc, argv,&MainBuffer);
    //Test(2);

    uint8_t buffer[20];

    if (check_png(fptr) == true){
        fseek(fptr,8,SEEK_SET);

        struct png png;
        png.fptr = fptr;

        InitialisePng(&png);

        ReadPngLine(&png);
        //ReadPngLine(&png);

	while(true){}
    }
    else{
	printf("format not recognized");
        exit(EXIT_FAILURE);
    }

    return 0;
}
