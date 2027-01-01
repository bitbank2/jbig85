//
// jbg_to_png
// A command line tool to convert 1-bit JBIG images to PNG
//
// SPDX-FileCopyrightText: 2027 BitBank Software, Inc.
// SPDX-License-Identifier: GPL-2.0
//
// This tool makes use of my PNGenc library (https://github.com/bitbank2/PNGenc)
//

#include <PNGenc.h>
#include <jbig85.h>
PNGENC png; // static instance of class
uint8_t *pOutput;
int bpl, iOutSize;

//
// Save an uncompressed 1-bit per pixel image as a PNG file
//
void SavePNG(FILE *fout, uint8_t *pBitmap, int cx, int cy)
{
uint8_t *s, *pOut;
int iSize, rc, y, iDataSize;

    iSize = bpl * cy;
    pOut = (uint8_t *)malloc(iSize); // worst case output size
    rc = png.open(pOut, iSize);
    if (rc == PNG_SUCCESS) {
        rc = png.encodeBegin(cx, cy, PNG_PIXEL_GRAYSCALE, 1, NULL, 9);
        if (rc == PNG_SUCCESS) {
            for (y=0; y<cy && rc == PNG_SUCCESS; y++) {
                s = pOutput + (y * bpl);
                png.addLine(s);
            }
            if (rc == PNG_SUCCESS) {
                iDataSize = png.close();
                fwrite(pOut, iDataSize, 1, fout);
            }
        }
    }
    free(pOut);
} /* SavePNG() */

int jbg_callback(const struct jbg85_dec_state *s, unsigned char *start, size_t len, unsigned long y, void *file)
{
uint8_t *d;

    d = pOutput + (y * bpl);
    // invert the image since PNG B/W is inverted from JBIG
    for (int i=0; i<bpl; i++) {
        *d++ = ~start[i];
    }
    return 0;
} /* jbg_callback() */

int main(int argc, const char * argv[]) {
    int rc;
    uint8_t *pData, *linebuf;
    int iInSize;
    FILE *f;
    uint32_t *pu32;
    int width, height;
    struct jbg85_dec_state ds;

    if (argc != 3) {
       printf("Usage: jbg_to_png <infile.jbg> <outfile.png>\n");
       return 0;
    }
    f = fopen(argv[1],"rb"); // open input file
    if (f == NULL)
    {
        fprintf(stderr, "Unable to open file: %s\n", argv[1]);
        return -1; // bad filename passed
    }
    fseek(f, 0L, SEEK_END); // get the file size
    iInSize = (int)ftell(f);
    fseek(f, 0, SEEK_SET);
    pData = (uint8_t *)malloc(iInSize);
    fread(pData, 1, iInSize, f);
    fclose(f);

    pu32 = (uint32_t *)pData;
    width = __builtin_bswap32(pu32[1]);
    height = __builtin_bswap32(pu32[2]);
    if (width < 1 || width > 16383 || height < 1 || height > 16383) {
        fprintf(stderr, "Something went wrong with the input file; exiting...\n");
        return -1;
    }
    //printf("JBIG file: %d x %d\n", width, height);
    bpl = (width+7)/8; // bytes per line
    linebuf = (uint8_t *)malloc(bpl*3);
    pOutput = (uint8_t *)malloc(bpl * height);

    // Try to decode it as a JBIG image
    jbg85_dec_init(&ds, linebuf, bpl*3, jbg_callback, NULL);
    rc = jbg85_dec_in(&ds, pData, iInSize, NULL);
    if (rc != JBG_EOK) {
        fprintf(stderr, "jbg85_dec_in() returned %d\n", rc);
        return 0;
    }
    //printf("JBIG decode successful!\n");

    f = fopen(argv[2], "wb");
    if (!f) {
        fprintf(stderr, "Error opening output file %s\n", argv[2]);
        return -1;
    }
    SavePNG(f, pOutput, width, height);
    free(pOutput);
    free(linebuf);
    fflush(f);
    fclose(f);
    return 0;
} /* main() */
